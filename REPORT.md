# Ingeniería inversa del motor de canvas/pincel — aplicación de referencia 1.5

> Proyecto educativo. Análisis estático sobre el binario macOS arm64, guiado por el MCP de IDA Pro (`ida-pro-mcp` v1.0.0, `zeromcp` 1.3.0) corriendo en `127.0.0.1:13337`.

## 1. Entorno y binario

| Dato | Valor |
|---|---|
| Aplicación | de referencia (comercial, macOS arm64); prefijos internos eliminados |
| Binario | `/Applications/CanvasTurboMotor 1.5/App/CanvasTurboMotor.app/Contents/MacOS/CanvasTurboMotor` |
| Base de datos IDA | `CanvasTurboMotor.i64` |
| Arquitectura | **arm64** (Apple Silicon), little-endian, Itanium ABI (C++) |
| Image base | `0x100000000` |
| Image size | `0x4d99d88` (~81 MB) |
| Funciones totales | **368 380** |
| Funciones con nombre | 40 417 (mayormente plantillas `boost`/`std` + RTTI/vtables) |
| Funciones sin nombre | 327 963 (`sub_XXXXXXXX`) |
| Cadenas | 54 745 |
| Segmentos | 38 |
| MD5 | `ec9c2f9c37bd261d7d8751bb1d55d12b` |

El binario está **stripped**: la lógica propia (el motor de pintura) queda en funciones `sub_*`, pero conserva **RTTI y vtables** (`_ZTI`/`_ZTV`/`_ZTS`) con nombres de clases/métodos mangling Itanium, lo que permite reconstruir la arquitectura. Hay 16 912 símbolos RTTI, 11 260 vtables y 20 080 símbolos de función nombrados.

## 2. Arquitectura general (capas y namespaces)

| Namespace | Rol |
|---|---|
| `Motor` (espacio de nombre) | **Motor** (modelo, render, herramientas, capas, filtros). |
| `Motor::Interfaz` (prefijo `UR*`) | **UI** (controllers, vistas, sliders, popups). |
| `Motor::Serializacion` (prefijo `OD*`) | **Persistencia/serialización** (formato `.ctm` = C). |
| `TresDCore` (antes `C3D*`) | Motor **3D** (mallas, materiales, texturas). |
| `boost` / `std` | Infraestructura (shared_ptr, function, threads, contenedores). |

Patrones de diseño observados:
- **MVC**: `Model` → `Controller` → `View` (y sus subclases `UndoModel`, `WorkController`).
- **Element-tree**: casi todo objeto persistente del documento deriva de **`Element`**.
- **Command (undo/redo)**: `DoCommand` / `DoMultiCommand`.
- **Factory**: `ToolFactory` y subclases (`BrushToolFactory`, `FillToolFactory`, …).
- **Polimorfismo + vtables**: el dispatch de dibujo/eventos se hace por vtable.

## 3. Modelo de objetos base

- **`Element`** — base de la mayoría de objetos del documento. De él derivan:
  - `BrushStyle`, `BrushStyleManager`, `BrushPatternImage`, `BrushPatternStyle`, `BrushFixedSpray`, `BrushEffectorGraphData` (efectos/estilos de pincel),
  - `Canvas`, `CanvasPreview`, `CanvasNode`, `CanvasItem*` (elementos del canvas),
  - `VectorDraw` → `BrushDraw` (dibujo),
  - etc.
- **`View`** — base de vistas. Derivadas: `CanvasView`, `CanvasOpenGLView`, `CanvasRotateCtrl`, `CanvasZoomCtrl`, `CanvasSelectionView`, `CanvasGuideObjectView`, `CanvasObjectHandleView`, `ViewToolFactory`.
- **`Model` / `UndoModel`** — modelos (con undo). `CanvasModel` → `UndoModel` → `Model`.
- **`Controller` / `WorkController`** — controladores. `CanvasController` → `WorkController` → `Controller`.
- **`ToolOperation`** — base de **todas las herramientas** (máquina de estados de herramienta).
- **`VectorDraw`** — base de las operaciones de **dibujo vectorial** (raíz de `BrushDraw`).

## 4. El motor de pincel (canvas + pincel + trazo)

### 4.1 Jerarquía del dibujo

```
VectorDraw                      (base del dibujo; 14 vfuncs)
 └── BrushDraw                  (dibujo de pincel; 14 vfuncs, sobrescribe ~10)
 └── Liquify                    (licuar, también basado en vector)
 └── RubberBandDraw             (selección elástica)
```

`VectorDraw` es la interfaz abstracta de "dibujar un trazo"; `BrushDraw` es su implementación para pincel. Es un hallazgo central: **el pincel se construye sobre el subsistema vectorial**.

### 4.2 Componentes del pincel (clases `Brush*`)

| Clase | Rol inferido | vfuncs | Base |
|---|---|---|---|
| `BrushDraw` | Renderiza la "estampa" (dab) del pincel | 14 | `VectorDraw` |
| `BrushDrawUnit` | **Unidad de trabajo** de dibujo (procesada en paralelo por un hilo) | 2 | — |
| `BrushPlot` | Distribuye/coloca las estampas a lo largo del trazo | 2 | — |
| `BrushComposite` | **Composición/mezcla** de la estampa sobre el lienzo | 2 | — |
| `BrushOffscreenSet` | Conjunto de **buffers offscreen** (máscara/color/textura) | 2 | — |
| `BrushStyle` | Definición del pincel (forma, tamaño, dureza, textura…) | 10 | `Element` |
| `BrushStyleManager` | Gestor de estilos de pincel | 10 | `Element` |
| `BrushToolStroke` | Un **trazo** producido por la herramienta de pincel | 2 | — |
| `BrushTrackingTool` | Herramienta que **captura el trazo** (seguimiento) | 83 | `BrushTool` |
| `BrushTrackingCollect` | Acumulador de puntos del trazo | 2 | — |
| `BrushVelocityMeasure` | Medición de **velocidad** del lápiz | 2 | — |
| `BrushHardnessEffect` | Efecto de **dureza** | 2 | — |
| `BrushSizeChange` | Cambio de **tamaño** (es una herramienta) | 79 | `ToolOperation` |
| `BrushBlur` / `BrushBlurMask` (+Circle/Ellipse/RotatedRect) | Desenfoque del pincel (máscaras circular/elíptica/rectángulo rotado) | 2 | — |
| `BrushWaterEdge` / `BrushSmoothWaterEdge` | Borde de **acuarela** (y suavizado) | 2 | — |
| `BrushColorAverage` | Promediado de color | 2 | — |
| `BrushFixedSpray` | Rociado (spray) fijo | 10 | `Element` |
| `BrushPatternImage/MaterialArray/Style` | Pinceles de **patrón/imagen/material** | — | `Element` |
| `BrushParameterEffector` / `BrushEffectorGraphData/Settings` | **Dinámica** del pincel (parámetros según presión/velocidad) | — | — |
| `BrushModalMode` | Modo modal del pincel | — | — |

### 4.3 `BrushDraw` descompilado — qué hace cada método virtual

Los métodos virtuales de `BrushDraw` (direcciones en `__text`) revelan el pipeline de una estampa:

| vfunc | dirección | Interpretación (por el extracto) |
|---|---|---|
| 0 | `0x1024a0684` | thunk → destructor |
| 1 | `0x1024a0688` | thunk → destructor con `delete` |
| 2 | `0x1024a06b4` | Configura estado + `BrushOffscreenSet` (prepara buffers) + dibuja |
| 3 | `0x1024a2b24` | Lee parámetros de la **punta** desde `BrushStyle` |
| 4 | `0x1024a2c08` | Calcula **modulación de opacidad/presión** (ratio) |
| 5 | `0x1024a2cd0` | **Dispatch principal de dibujo**: según flag `0x20` (modo borde/acuarela) llama a `sub_1024A2DE4` o `sub_1024A31A4` |
| 6 | `0x1024a3628` | Calcula **distancia/velocidad** entre dos puntos (`sqrt(dx²+dy²)`) |
| 7 | `0x1024a36ec` | **Genera el contorno elíptico de la punta** (polígono de 4–80 segmentos; `360/n` por paso) |
| 8,9 | `0x10007aa60` | `__cxa_pure_virtual` (heredado abstracto de `VectorDraw`) |
| 10 | `0x1024a3884` | Test de **recorte** (intersección de rectángulo con la estampa) |
| 11 | `0x1024a39a4` | Inicializa desde un trazo, configura offscreen y dispara el **callback de dibujo del canvas** |
| 12 | `0x1024a3dc0` | Itera el **array de puntos** (stride 16 = `{x,y}` dobles) y reconstruye la ruta/polilínea |
| 13 | `0x1024a3e68` | Configuración completa + ejecución del dibujo (devuelve bool) |

Observaciones estructurales en `BrushDraw` (offsets observados):
- `+72/+80` → `shared_ptr<BrushStyle>` (la punta/definición del pincel).
- `+104` → `double` (radio/tamaño del pincel).
- `+232` → `shared_ptr<BrushOffscreenSet>` (buffers offscreen de la estampa).
- `+8` → rectángulo de caja (bounds); `+24/+28` → origen (int).
- `+48` y `+592` → acumuladores de puntos (vectores).
- `+376` → objeto usado en el test de recorte.
- `+192`, `+208`, `+256`, `+616` → flags de modo.

### 4.4 Efectos y dinámica (lo que hace "potente" al pincel)

La familia de efectos apunta a un motor de estampa con:
- **Forma de punta** elíptica con dureza variable (`BrushHardnessEffect`), desenfoque (`BrushBlur` + máscaras `Circle/Ellipse/RotatedRect`).
- **Bordes de agua/acuarela** (`BrushWaterEdge`, `BrushSmoothWaterEdge`).
- **Rociado** (`BrushFixedSpray`), **promediado de color** (`BrushColorAverage`).
- **Patrones/imagen/material** (`BrushPattern*`).
- **Dinámica por parámetro** (`BrushParameterEffector`, `BrushEffectorSettings/GraphData`): tamaño/opacidad/dureza modulados por **presión, inclinación y velocidad** (`BrushVelocityMeasure`).

### 4.5 El trazo (pipeline entrada → píxel)

```
BrushTrackingTool  (83 vfuncs, extiende BrushTool → ToolOperation)
   │  registra callback miembro  BrushTrackingTool::sub_1028EF608
   │  lee parámetros del pincel (IDs de ajuste 9501, 9520 …)
   ▼
BrushTrackingCollect + BrushVelocityMeasure   (acumulan puntos + velocidad)
   ▼
BrushToolStroke / BrushPlot                   (modelo de trazo + colocación de estampas)
   ▼
BrushDrawUnit  (unidades de dibujo) ──► HILO PARALELO (boost::thread)
   ▼
BrushDraw (estampa) ──► BrushComposite (mezcla) ──► BrushOffscreenSet
   ▼
Canvas / CanvasModel / CanvasOpenGLView
```

**Renderizado en paralelo.** El RTTI revela la existencia de un hilo de trabajo:
```
boost::detail::thread_data<
  boost::_bi::bind_t<void,
    void (*)(boost::shared_ptr<Motor::BrushDrawUnit>, unsigned int),
    boost::_bi::list<boost::_bi::value<shared_ptr<BrushDrawUnit>>, boost::_bi::value<unsigned int>>
  >>
```
Es decir, las estampas del trazo se empaquetan en `BrushDrawUnit` y se rasterizan **en paralelo** (un hilo por unidad, con un índice `unsigned` de banda/franja).

## 5. El canvas

```
CanvasModel    → UndoModel → Model          (modelo del lienzo)
CanvasController → WorkController → Controller (controlador)
CanvasView     → View                          (vista genérica; 122 vfuncs)
 └── CanvasOpenGLView → CanvasView → View     (vista OpenGL; 122 vfuncs)
Canvas         → Element                        (elemento de documento "canvas")
CanvasNode     → Element
CanvasItemBase → Element                        (base de items dentro del canvas)
 └── CanvasItemImage/Movie/Audio/3DCharacter/3DRoom/3DSmallObject/CanvasProject/Pose/...
```

- El canvas es **OpenGL** (`CanvasOpenGLView`, `3DCOpenGLRenderer`, `3DCOpenGLShaderManager`, …).
- Los **items del canvas** (`CanvasItem*`) son una jerarquía polimórfica bajo `CanvasItemBase`.
- Controles de navegación: `CanvasRotateCtrl`, `CanvasZoomCtrl`, `CanvasSelectionView`, `CanvasGuideObjectView`, `CanvasObjectHandleView`.
- El modelo usa **undo** vía `UndoModel` y comandos `Canvas*DoCommand` (`CanvasPropertyDoCommand`, `CanvasSizeDoCommand`, `ChangeRasterVolume`).

## 6. Herramientas (ecosistema `ToolOperation`)

Todas derivan de `ToolOperation` (79–83 vfuncs, máquina de estados de herramienta). Inventario relevante al dibujo:

- Pincel: `BrushTool`, `BrushTrackingTool`, `BrushTool3DHelper`.
- Relleno: `FillTool`, `CloseFillTool`, `ContourFillTool`.
- Trazos: `LineTool`, `PolylineTool`, `StreamLineTool`, `ConcentrateLineTool`.
- Puntos/spray: `DotTool`, `DustTool`, `CopyStampTool`.
- Selección: `LassoTool`, `SelectAreaTool`, `SelectLayerTool`, `RubberBandDraw`.
- Deformación: `LiquifyTool` (+ `BrushToolStroke`-like `LiquifyToolStroke`, `LiquifyingPlot`).
- Otros: `GradationTool`, `TextTool`, `Vector*Tool`, `PerspectiveRulerTool`, `SymmetryRulerTool`, etc.

Fábricas: `ToolFactory` → `BrushToolFactory`, `FillToolFactory`, `VectorToolFactory`, `ShapeToolFactory`, `ComicToolFactory`, `ViewToolFactory`, …

## 7. Hallazgos clave (resumen)

1. **Espacios de nombre**: `Motor` (motor), `Interfaz` (UI), `Serializacion` (serialización `.ctm`), `TresD` (3D). Los prefijos cortos se eliminaron; los espacios agrupan sin estorbar.
2. **El pincel es vectorial**: `BrushDraw` hereda de `VectorDraw`.
3. **Estampa + composición**: `BrushDraw` (dab) → `BrushComposite` (blend) → `BrushOffscreenSet` (buffers) → canvas.
4. **Multihilo**: `BrushDrawUnit` se rasteriza en un `boost::thread` paralelo.
5. **Dinámica rica**: dureza, desenfoque con máscaras geométricas, borde de agua, spray, patrón/material, y efectores por presión/inclinación/velocidad.
6. **Arquitectura MVC + Command + Element-tree**, con persistencia C.

## 8. Cómo seguir (si quieres profundizar)

- Renombrar (`rename`) y tipar (`set_type`, `make_data`) las estructuras observadas para que Hex-Rays genere extractos legibles.
- Seguir los `xrefs` de las cadenas de configuración (IDs de ajuste 9501/9520…) para mapear cada parámetro del pincel a su lógica.
- Decompilar `sub_1024A2DE4`/`sub_1024A31A4` (los dos caminos de dibujo de `BrushDraw::vfunc5`) y `sub_1024A0874` (el dibujo real).
- Localizar el hilo de `BrushDrawUnit` buscando el `bind_t` (función libre `void(shared_ptr<BrushDrawUnit>, unsigned)`).

## 9. Archivos generados en esta carpeta

| Archivo | Contenido |
|---|---|
| `REPORT.md` | Este informe |
| `herramientas.json` | Las 66 herramientas MCP de IDA |
| `nombres.tsv` / `nombres_legibles.tsv` | 128 341 símbolos (crudos y legibles) |
| `cadenas.txt` | 54 745 cadenas |
| `clases.txt` | 2 084 clases de `Motor` |
| `funciones_virtuales.tsv` | tabla clase→vtable (2 543 clases) |
| `tipos.tsv` | jerarquía RTTI + vfuncs por clase |
| `extractos_crudos/*.c` | extractos crudos (motor de pincel) |
| `puente.py`, `extraer_lote.py`, `volcar_nombres.py`, `analizar_clases.py` | scripts de extracción |
| `sondeo.json` | overview del binario |

---

## 10. Extracto legible (tipado y renombrado de `BrushDraw`)

Aplicando `declare_type` + `set_type` + `rename` (vía el MCP) reconstruí la clase y tipé el puntero `this`, con lo que Hex-Rays pasó de offsets crudos a campos con nombre.

### Antes / después

**Antes** (`*(_QWORD *)(a1 + 72)` ininteligible):
```c
v4 = sub_1024C4BBC(a1: *(_QWORD *)(a1 + 72), a2: *(double *)(a1 + 104));
v6 = *(_DWORD *)(*((_QWORD *)this + 9) + 128LL);
```

**Después** (`this->m_brushStyle`, `this->m_size`):
```c
v4 = sub_1024C4BBC(a1: this->m_brushStyle, a2: this->m_size);
v6 = *((_DWORD *)this->m_brushStyle + 32);   // flag dentro de BrushStyle
```

### Estructura reconstruida

`struct BrushDraw` (declarada en [`BrushDraw.h`](<BrushDraw.h>)), **624 bytes (0x270)**, base `VectorDraw` (72 bytes):

| Offset | Campo | Tipo / significado |
|---|---|---|
| 0x00 | `vptr` | vtable (`_ZTV` + 0x10) |
| 0x18/0x1C | `origin_x`/`origin_y` | origen del dibujo |
| 0x48 | `m_brushStyle` | `shared_ptr<BrushStyle>` |
| 0x68 | `m_size` | radio/tamaño del pincel (double) |
| 0xC0 | `m_flag192` | flag (modo borde/acuarela) |
| 0xD0 | `m_flag208` | flag |
| 0xE0 | `m_default224` | default = 33 |
| 0xE8 | `m_offscreenSet` | `shared_ptr<BrushOffscreenSet>` (472 B) |
| 0x100 | `m_flag256` | flag |
| 0x108/0x110 | `m_scale_x`/`m_scale_y` | default 1.0 |
| 0x118/0x11C | `m_dim_w`/`m_dim_h` | default 1×1 |
| 0x130/0x140 | `m_f304`/`m_f320`/`m_f336` | buffers de render (120 B / 760 B / 760 B) |
| 0x178 | `m_clipObj` | objeto de recorte |
| 0x250 | `m_points` | acumulador de puntos del trazo |
| 0x268 | `m_flag616` | flag |

### Métodos renombrados (17 funciones en `extractos/`)

| Dirección | Nombre | Qué hace (ya legible) |
|---|---|---|
| `0x1024a045c` | `BrushDraw__ctor` | inicializa todos los campos |
| `0x1024a05d8` | `BrushDraw__dtor` | libera campos |
| `0x1024a06b4` | `BrushDraw__SetupAndDraw` | configura offscreen y dibuja |
| `0x1024a2b24` | `BrushDraw__GetTipParams` | lee forma de la punta |
| `0x1024a2c08` | `BrushDraw__ComputeOpacity` | modulación de opacidad |
| `0x1024a2cd0` | `BrushDraw__Draw` | **dispatch**: flag `0x20` → `DrawWaterEdge` / `DrawNormal` |
| `0x1024a3628` | `BrushDraw__MeasureDistance` | velocidad (√(dx²+dy²)) |
| `0x1024a36ec` | `BrushDraw__PlotEllipse` | genera el contorno elíptico (4–80 segmentos) |
| `0x1024a3884` | `BrushDraw__ClipTest` | test de recorte |
| `0x1024a39a4` | `BrushDraw__InitFromStroke` | init desde un trazo |
| `0x1024a3dc0` | `BrushDraw__BuildPath` | reconstruye la ruta de puntos |
| `0x1024a3e68` | `BrushDraw__DrawStroke` | dibuja el trazo completo |
| `0x1024a07a0` | `BrushDraw__Setup` | asigna perezosamente los buffers de render |
| `0x1024a0874` | `BrushDraw__DrawCore` | núcleo del dibujo |
| `0x1024a13d4` | `BrushDraw__ExecuteDraw` | ejecuta el dibujo |
| `0x1024a2de4` | `BrushDraw__DrawWaterEdge` | camino con borde de agua |
| `0x1024a31a4` | `BrushDraw__DrawNormal` | camino normal |

### Hallazgos adicionales del tipado

- **`BrushOffscreenSet` = 472 bytes (0x1D8)** (asignado en `Setup`).
- El pincel asigna **dos buffers de 760 B (0x2F8)** para raster (`m_f320`, `m_f336`) y uno de **120 B (0x78)** (`m_f304`).
- La punta del pincel es una `BrushStyle` con un **campo de flags en +0x80** (bit `0x20` = modo borde/agua; bit `0x40` = aspect/roundness).
- `Draw` decide el algoritmo por ese flag: `m_brushStyle.flags & 0x20`.

## 11. Siguiente iteración sugerida

Para seguir mejorando la legibilidad (en orden de impacto):
1. Definir `BrushStyle` (la punta), `BrushOffscreenSet`, `VectorDraw` y aplicar `this` a sus métodos.
2. Tipar `BrushTool`/`BrushTrackingTool` y `BrushToolStroke` (el pipeline de captura).
3. Tipar `CanvasModel`/`CanvasOpenGLView`.
4. Tipar `BrushStyleManager` y los efectores (`BrushHardnessEffect`, `BrushWaterEdge`, `BrushBlurMask*`).
5. Renombrar los helpers internos restantes (`sub_1024C4*` = consultas de `BrushStyle`).

Los cambios quedan persistidos en el IDB abierto (IDA los recuerda en la sesión). Guarda la base (`Ctrl+W` / `idb_save`) para no perderlos.

---

## 12. Segunda iteración: punta (`BrushStyle`), offscreen y base vectorial

Tipé y renombré 9 funciones más (26 en total en `extractos/`), cubriendo las clases que `BrushDraw` referencia. Ahora el `Draw` se lee casi como fuente:

```c
if ( (m_brushStyle->flags & 0x20) != 0 )
    BrushDraw__DrawWaterEdge(this, ...);
else
    BrushDraw__DrawNormal(this, ...);
```

### Estructuras nuevas (en [`brush_types.h`](<brush_types.h>))

| Struct | Tamaño | Notas |
|---|---|---|
| `VectorDraw` | 72 B (0x48) | base del dibujo; `origin_x/y`, acumulador de puntos en `f30` |
| `BrushStyle` | **1856 B (0x740)** | la punta; **flags DWORD en +0x80** (default `0x1C600`) + ~15 sub-objetos de dinámica |
| `BrushOffscreenSet` | **472 B (0x1D8)** | ~50 slots de 16 B (buffers offscreen) + `scale_x/scale_y` (1.0) |
| `BrushDraw` | 624 B (0x270) | ahora con `BrushStyle *m_brushStyle` y `BrushOffscreenSet *m_offscreenSet` |

### Métodos añadidos

- `BrushStyle__ctor/dtor/clone` — `clone` hace `operator new(0x740)` (confirma el tamaño de la punta).
- `BrushOffscreenSet__ctor/SetA/SetRect/Commit`.
- `VectorDraw__ctor/dtor`.

### Interpretación consolidada del motor de pincel

1. **Punta = `BrushStyle` (1856 B)**: un objeto grande con flags de modo (bit `0x20` = borde de agua, `0x40` = roundness) y ~15 sub-objetos que modelan **dureza, tamaño, opacidad, densidad, textura, mezcla**… (inicializados por `sub_1024AF400`, uno por parámetro).
2. **Estampa = `BrushDraw` (624 B)**: usa `BrushStyle` (punta) + `BrushOffscreenSet` (buffers) + dos buffers de raster de 760 B.
3. **Composición = `BrushOffscreenSet` (472 B)**: mantiene los buffers de color/máscara/textura y los factores de escala; `Commit` los vuelca al canvas.
4. **Base = `VectorDraw` (72 B)**: origen + acumulador de puntos, compartido con `Liquify` y `RubberBandDraw`.

## 13. Siguiente iteración sugerida

Ahora el `BrushDraw` ya es legible. El siguiente objetivo de mayor impacto es el **pipeline de captura del trazo**:
- `BrushToolStroke` (contiene el `BrushDraw` que renderiza),
- `BrushTool` / `BrushTrackingTool` (máquina de estados + captura de eventos),
- `BrushTrackingCollect` + `BrushVelocityMeasure` (puntos y velocidad del lápiz).

Y en paralelo, renombrar los helpers `sub_1024C4*` (consultas de `BrushStyle`: `sub_1024C4BBC` = tamaño, `sub_1024C4C78` = aspect/roundness, `sub_1024C4CC8` = densidad, `sub_1024C465C` = forma de punta, `sub_1024C4720`/`sub_1024C4D64` = modulación).

---

## 14. Tercera iteración: pipeline de captura del trazo

Tipé y renombré 11 funciones más (37 en total en `extractos/`), cubriendo el flujo **entrada → trazo → render**.

### Estructuras nuevas (en [`brush_pipeline.h`](<brush_pipeline.h>))

| Struct | Tamaño | Rol |
|---|---|---|
| `BrushToolStroke` | 352 B (0x160) | el **trazo**: contiene `m_draw` = `BrushDraw` (el renderizador, 624 B) |
| `BrushVelocityMeasure` | 144 B (0x90) | mide la **velocidad** del lápiz (`m_maxVelocity`, default 1.0) |
| `BrushTrackingCollect` | 48 B (0x30) | acumula los **puntos** del trazo (más un buffer heap de 0xE8) |
| `BrushTool` | ~856 B | herramienta base (hereda `ToolOperation`, 79 vfuncs) |
| `BrushTrackingTool` | 1088 B (0x440) | captura del trazo (hereda `BrushTool`) |

### Campos clave de `BrushTrackingTool`

| Offset | Campo | Significado |
|---|---|---|
| 0x3D0 (+976) | `m_dispatcher` | despachador de eventos (registra callbacks `boost::function`) |
| 0x3F0 (+1008) | `m_tracking` | estado de seguimiento (`BrushTrackingCollect`) |
| 0x434 (+1076) | `m_state434` | estado de la pluma (down/up) |
| 0x438 (+1080) | `m_state438` | modo del pincel (0..4) |

El constructor además registra un **puntero global** (`qword_104CB31C8` = la herramienta activa), confirmando el patrón "herramienta actual" (singleton de la herramienta en uso).

### El flujo ya es legible

```c
// BrushToolStroke__ctor: el trazo crea su renderizador
v3 = (BrushDraw *)operator new(0x270u);   // BrushDraw = 624 B
j_BrushDraw__ctor(v3);
sub_1028EBA30(&this->m_draw, v3);            // m_draw = shared_ptr<BrushDraw>

// BrushTrackingTool__OnStroke: máquina de estados de captura
v16 = sub_1021B0540(&this->m_dispatcher, ...);
this->m_state438 = sub_102E2A5F8(...) == 0;
...
sub_1028EE370(&this->m_tracking, &v28);      // actualiza el acumulador
sub_1028EE37C(&this->m_tracking, &v25);
```

### Pipeline consolidado (entrada → píxel)

```
BrushTrackingTool (1088 B)  ── m_dispatcher / m_tracking / m_state4xx
   │  OnStroke*: lee eventos de pluma (presión/posición), decide modo (0..4)
   ▼
BrushToolStroke (352 B)  ── m_draw: BrushDraw (624 B)
   │  crea el renderizador al iniciar el trazo
   ▼
BrushDraw  ── BrushStyle (punta, 1856 B) + BrushOffscreenSet (buffers, 472 B)
   │  PlotEllipse → DrawNormal/DrawWaterEdge → ExecuteDraw → Commit
   ▼
Canvas / CanvasOpenGLView
```

## 15. Estado actual y siguiente paso

**Logrado**: 37 funciones tipadas y renombradas; el núcleo del pincel (`BrushDraw` + punta + offscreen) y el pipeline de captura (`BrushTrackingTool` + `BrushToolStroke`) ya producen pseudocódigo legible en `extractos/`.

**Siguiente (opcional)**: tipar `ToolOperation` (base común de 79 vfuncs), los helpers `sub_1024C4*` (consultas de la punta), o `CanvasModel`/`CanvasOpenGLView` (el lienzo). Los cambios persisten en el IDB; guarda con `Ctrl+W`.

---

## 16. El motor del canvas (documento + vista + render OpenGL)

Reconecté al MCP (nueva instancia, pid 3092) y verifiqué que **los tipos/renombres previos persistieron** en el IDB. Luego tipé y renombré 18 funciones más (55 en total en `extractos/`), cubriendo el lienzo y su pipeline de render.

### Jerarquía (MVC + árbol de elementos)

```
CanvasModel (1184 B)  → UndoModel → Model          (MODELO: estado del documento/capas, undo)
CanvasController (640 B) → WorkController → Controller  (CONTROLADOR)
CanvasView (864 B)    → View                          (VISTA base)
 └── CanvasOpenGLView (952 B) → CanvasView            (VISTA OpenGL)
Canvas (400 B)        → Element                       (elemento "canvas" del documento)
CanvasNode (296 B)    → Element                       (nodo del árbol del canvas)
CanvasItemBase (576 B)→ Element                       (base de los items dentro del canvas)
 └── CanvasItemImage / Movie / Audio / 3DCharacter / 3DRoom / 3DSmallObject / CanvasProject / Pose / ...
```

### Pipeline de render (GPU)

```
CanvasOpenGLView (952 B)          [campo m_glFlag en +860]
   │  CanvasOpenGLView__Draw: renderiza 2 buffers (+904, +920)
   ▼
3DCOpenGLRenderingManager (40 B)   [m_bufferManager + m_renderer]
   ▼
3DCOpenGLRenderer (48 B)           [BATCHER de llamadas GL]
   ├─ m_glCtx     : sub-objeto GL de 840 B (0x348)
   ├─ m_renderer  : shared_ptr a un renderer
   └─ m_drawCount : contador de draws → glFlush() cada 2001
   ▼
3DCOpenGLBufferManager (8 B)       [gestión de buffers]
```

El lienzo se dibuja como **mallas GPU**: el renderer recibe `3DDMeshDataT<shared_ptr<3DIVertexBuffer>>` (datos de malla + vertex buffers) y hace *batching* de llamadas de dibujo (`glFinish` para sincronizar, `glFlush` cada ~2000 draws).

### Métodos del renderer (legibles)

```c
// 3DCOpenGLRenderer__DrawMesh
sub_102012CE0(this, meshData);
DrawElemArray = 3DDMeshDataT<...>::GetDrawElemArray(meshData);
this->m_drawCount -= 1171354717 * (nDrawElems >> 6);   // acumula draw-elems (hash)
if ( this->m_drawCount >= 2001 ) {
    glFlush();
    this->m_drawCount = 0;
}
```

### Detalles notables

- `Canvas` tiene **dimensión/resolución por defecto 72.0** (doble en +0x100) y otro **30.0** (en +0x120) — parámetros de impresión/resolución del lienzo.
- El modelo `CanvasModel` (1184 B) guarda el estado de capas con soporte de **undo** (`UndoModel`) y varios sub-objetos de estado (transformaciones, selección).
- `CanvasItem*` forma una **jerarquía polimórfica de items** bajo `CanvasItemBase` (imagen, película, audio, 3D, clip, pose…), persistida vía `Element`.

## 17. Estado final del análisis del motor

Resumen de lo reconstruido (todo en `extractos/`, 55 funciones tipadas):

1. **Pincel**: `BrushDraw` + `BrushStyle` (punta) + `BrushOffscreenSet` + efectos/dinámica.
2. **Captura**: `BrushTrackingTool` + `BrushToolStroke` + `BrushVelocityMeasure` + `BrushTrackingCollect`.
3. **Canvas**: `CanvasModel`/`CanvasView`/`CanvasOpenGLView`/`CanvasController` + árbol `CanvasNode`/`CanvasItem*`.
4. **Render GL**: `3DCOpenGLRenderer`/`3DCOpenGLRenderingManager`/`3DCOpenGLBufferManager`.

Los cambios persisten en el IDB (guardar con `Ctrl+W` para consolidar). Estructuras en [`brush_types.h`](<brush_types.h>), [`brush_pipeline.h`](<brush_pipeline.h>) y [`canvas_types.h`](<canvas_types.h>).

---

## 18. Escarbado profundo por las 6 áreas del motor de lienzo

Segunda pasada con el MCP de IDA, tipando 32 funciones más (87 en total en `extractos/`) y reconstruyendo los subsistemas restantes.

### Área 1 — Modelo de datos y árbol de capas

| Clase | Tamaño | Rol |
|---|---|---|
| `Element` | 88 B | **base de todo**: nodo de árbol con `kind` (+8), `id` (+12, default -1), 2 pares nombre/ref (+24/+32, +40/+48) y **lista intrusiva de hijos** (+56/+64, head=tail=self) |
| `Model` | ~96 B | base MVC: shared_ptr de contexto + lista de observadores |
| `UndoModel` | ~224 B | modelo con **undo** (límite **200 pasos** en +200) + dispatcher (+168) |
| `Controller` | ~96 B | base controlador (mismo patrón que Model) |
| `View` | ~800 B | base vista (119 vfuncs), también con lista de hijos |
| `DoCommand` | ~80 B | **Command pattern** (undo/redo): typeId + datos |

Patrón clave: **`ControllerT<T, BaseController>`** — los controladores son plantillas sobre su modelo (`ControllerT<CanvasModel, WorkController>`).

### Área 2 — Núcleo del pincel (objetos de datos)

| Clase | Tamaño | Rol |
|---|---|---|
| `BrushComposite` | ~488 B | **composición/mezcla**: modo de mezcla, color, matrices (2 constantes xmmword) |
| `BrushPlot` | ~676 B | **colocación de estampas**: espaciado (1.0), 5 sub-objetos, límite 255 |
| `BrushDrawUnit` | ~752 B | **unidad de trabajo paralelo**: 13 OWORDs de parámetros + 2 sub-objetos |

### Área 3 — Captura + dinámica

- **`BrushParameterEffector` (~88 B)**: la **dinámica por parámetro** (mapea presión/velocidad → valor mediante una curva). Hallazgo clave: `BrushStyle` contiene **~15 de estos** (uno por parámetro: tamaño, opacidad, dureza, densidad, textura…).
- **`BrushEffectorGraphData` (~376 B, → Element)**: la **curva editable** de dinámica.
- **`BrushVelocityMeasure` (144 B)**: velocidad del lápiz.

### Área 4 — Efectos de la punta

| Clase | Tamaño | Detalle |
|---|---|---|
| `BrushHardnessEffect` | ~92 B | **dureza**: bitmask `1 << índice`, valor default `-1.0` |
| `BrushWaterEdge` | ~376 B | **acuarela**: objeto grande (estado de simulación de agua) |
| `BrushBlur` | ~208 B | desenfoque + máscara (sub-objeto con radio 7) |
| `BrushFixedSpray` | ~132 B (→ Element) | rociado |
| `BrushPatternImage/Style` | → Element | pinceles de patrón/imagen |

### Área 5 — Render y rendimiento

- **`3DCOpenGLRenderer` (48 B)**: *batching* de llamadas GL (`glFlush` cada 2001 draw-elems, `glFinish` para sincronizar), dibuja mallas `3DDMeshDataT<shared_ptr<3DIVertexBuffer>>`.
- **`BrushDrawUnit`** se procesa en **hilos paralelos** (`boost::thread`, worker `void(shared_ptr<BrushDrawUnit>, unsigned)` — confirmado por RTTI).

### Área 6 — Ecosistema de herramientas

- **`ToolOperation` (~100 B, 79 vfuncs)**: máquina de estados de herramienta; `+96 = 1000` (límite de puntos/throttle).
- **`ToolFactory`**: **docenas de subclases** (una por herramienta) — patrón Factory.
- **`ToolManager` (18 vfuncs) → `ToolManagerBase`**: gestión de herramientas.

## 19. Inventario final

**87 funciones tipadas y renombradas**, 30+ estructuras definidas. Cobertura del motor de lienzo:

```
Documento (Element → árbol)
  ├── Modelo (Model/UndoModel) + Controlador (Controller) + Vista (View)
  ├── Canvas (CanvasModel/CanvasOpenGLView/CanvasController) + items (CanvasItem*)
  └── Capas (raster/vector/link) + comandos (DoCommand)
Pincel (BrushDraw + BrushStyle/punta + BrushOffscreenSet + BrushComposite/BrushPlot)
  ├── Dinámica (BrushParameterEffector ×15 + BrushVelocityMeasure + graph)
  └── Efectos (dureza/acuarela/desenfoque/spray/patrón)
Captura (BrushTrackingTool/BrushToolStroke/BrushTrackingCollect)
Render (3DCOpenGLRenderer/RenderingManager/BufferManager + BrushDrawUnit paralelo)
Herramientas (ToolOperation/ToolFactory/ToolManager)
```

---

## 20. Acuarela, composición por capas y serialización

Tercera pasada (28 funciones más, **99 en total** en `extractos/`), cubriendo los tres subsistemas.

### 20.1 Simulación de acuarela (borde de agua)

- **`BrushWaterEdge` (~376 B)**: estado de la simulación de agua; **`BrushSmoothWaterEdge`** suaviza el borde.
- El dispatch está en `BrushDraw::Draw`: `m_brushStyle->flags & 0x20` → `DrawWaterEdge` (vs `DrawNormal`).
- **Algoritmo = simulación de doble buffer** (flag `+352 == 2`), usando dos buffers (`+320` y `+336`) y composición vía `BrushComposite`. Cuatro pasos (ya tipados):

| Método | Rol |
|---|---|
| `BrushDraw__WaterEdgeSetup` | prepara/elige buffer(es) y aplica el modo de agua (valor 33 default) |
| `BrushDraw__WaterEdgeSample` | muestrea el borde en una posición redondeada (px) |
| `BrushDraw__WaterEdgeSimulate` | bucle por-pixel de la simulación (el más grande, 6.8 KB) |
| `BrushDraw__WaterEdgeRender` | compone el resultado (umbral por tamaño + composición) |

Interpretación: el "wet edge"/acuarela se modela como **acumulación de pigmento en dos buffers** (agua + pigmento) que se re-componen cada estampa, en vez de un simple borde.

### 20.2 Composición por capas (importante)

| Clase | Tamaño | Rol |
|---|---|---|
| `Layer` | ~584 B (→ Element) | **la capa**: contenido (+88), lista de sub-capas/efectos (+112 y +312 auto-referenciadas), opacidad (default 1.0, +400), tamaño 256 (+448) |
| `LayerComp` | ~216 B (→ Element) | **composición de capa**: parámetros de mezcla |
| `LayerRender` | ~280 B | **renderizador**: opacidad 128 (+60), transformación, 2 sub-objetos de render |
| `CompositeGray` | ~120 B | **modo de mezcla "escala de grises/luminosidad"** con matrices de color (2 constantes xmmword) |
| `RasterFilterPass` / `RasterFilterPassHandler` / `RasterFilterRunInfo/RunResult` | — | pipeline de filtros raster por pasadas |

- `LayerRender::Render` (16.7 KB) es el **bucle principal de composición**: itera el contenido de la capa, obtiene mezcla/opacidad/transformación vía métodos de `Layer` (`sub_10257xxxx`) y compone con funciones raster de bajo nivel (`sub_1036xxxx`).
- Los **modos de mezcla** son clases `Composite*` con matrices de color (el de grises convierte a luminosidad). El motor separa "composición" (qué se mezcla) de "filtro" (procesado raster por pasadas).

### 20.3 Serialización (formato `.ctm` / Serializacion)

| Clase | Tamaño | Rol |
|---|---|---|
| `DataStream` | ~72 B (10 vfuncs) | **stream de bytes buffered** (buffer de **64 KB = 0x10000**); primitivas read/write/seek |
| `ExportStream` / `ImportStream` | ~32 B | envoltorios de export/import; lanzan `Exception` si el stream falla |
| `DocumentOpenDB` | ~16 B | abre la **base de datos `.ctm`** |
| `Serializacion::serialize::CImporterT<T>` / `CChunkCellImporterT<T>` / `CChunkCellIgnoreT<T>` | — | importación **por chunks/celdas** (plantillas) |

- El formato `.ctm` es **chunk/cell + traits**: cada objeto define `serialize_traits<T>` con **etiquetas** por campo (vimos `kSerializeLabelOpacity`), de modo que la serialización es un mapa clave→valor de chunks, tolerante a versiones (los `CChunkCellIgnoreT` ignoran celdas desconocidas).
- El stream base maneja un buffer de 64 KB, y las capas/documento se guardan como chunks etiquetados.

## 21. Resumen de la sesión (estado final)

**99 funciones tipadas y renombradas**, ~35 estructuras, y cobertura arquitectónica completa:

```
Documento .ctm (Serializacion C chunks) ⇄ DataStream/DocumentOpenDB
  └── árbol de elementos (Element) → capas (Layer/LayerComp) + canvas (Canvas/items)
        └── LayerRender (composición por capas, modos de mezcla Composite*)
Pincel (BrushDraw + punta BrushStyle + dinámica BrushParameterEffector ×15
        + efectos: dureza/desenfoque/spray/patrón/acuarela BrushWaterEdge)
Captura (BrushTrackingTool/BrushToolStroke/BrushTrackingCollect/BrushVelocityMeasure)
Render (3DCOpenGLRenderer/RenderingManager/BufferManager + BrushDrawUnit en hilos)
Herramientas (ToolOperation/ToolFactory/ToolManager)
```
