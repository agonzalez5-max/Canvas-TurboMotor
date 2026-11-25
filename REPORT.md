# Ingeniería inversa del motor de canvas/pincel — CLIP STUDIO PAINT 1.5

> Proyecto educativo. Análisis estático sobre el binario macOS arm64, guiado por el MCP de IDA Pro (`ida-pro-mcp` v1.0.0, `zeromcp` 1.3.0) corriendo en `127.0.0.1:13337`.

## 1. Entorno y binario

| Dato | Valor |
|---|---|
| Aplicación | CLIP STUDIO PAINT (nombre en clave interno: **Planeswalker**) |
| Binario | `/Applications/CLIP STUDIO 1.5/App/CLIP STUDIO PAINT.app/Contents/MacOS/CLIP STUDIO PAINT` |
| Base de datos IDA | `CLIP STUDIO PAINT.i64` |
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
| `Planeswalker` (prefijo `PW*`) | **Motor** (modelo, render, herramientas, capas, filtros). |
| `Planeswalker::Urza` (prefijo `UR*`) | **UI** (controllers, vistas, sliders, popups). |
| `Planeswalker::Odyssey` (prefijo `OD*`) | **Persistencia/serialización** (formato `.clip` = ODC). |
| `C3DCore` (prefijo `C3D*`) | Motor **3D** (mallas, materiales, texturas). |
| `boost` / `std` | Infraestructura (shared_ptr, function, threads, contenedores). |

Patrones de diseño observados:
- **MVC**: `PWModel` → `PWController` → `PWView` (y sus subclases `PWUndoModel`, `PWWorkController`).
- **Element-tree**: casi todo objeto persistente del documento deriva de **`PWElement`**.
- **Command (undo/redo)**: `PWDoCommand` / `PWDoMultiCommand`.
- **Factory**: `PWToolFactory` y subclases (`PWBrushToolFactory`, `PWFillToolFactory`, …).
- **Polimorfismo + vtables**: el dispatch de dibujo/eventos se hace por vtable.

## 3. Modelo de objetos base

- **`PWElement`** — base de la mayoría de objetos del documento. De él derivan:
  - `PWBrushStyle`, `PWBrushStyleManager`, `PWBrushPatternImage`, `PWBrushPatternStyle`, `PWBrushFixedSpray`, `PWBrushEffectorGraphData` (efectos/estilos de pincel),
  - `PWCanvas`, `PWCanvasPreview`, `PWCanvasNode`, `PWCanvasItem*` (elementos del canvas),
  - `PWVectorDraw` → `PWBrushDraw` (dibujo),
  - etc.
- **`PWView`** — base de vistas. Derivadas: `PWCanvasView`, `PWCanvasOpenGLView`, `PWCanvasRotateCtrl`, `PWCanvasZoomCtrl`, `PWCanvasSelectionView`, `PWCanvasGuideObjectView`, `PWCanvasObjectHandleView`, `PWViewToolFactory`.
- **`PWModel` / `PWUndoModel`** — modelos (con undo). `PWCanvasModel` → `PWUndoModel` → `PWModel`.
- **`PWController` / `PWWorkController`** — controladores. `PWCanvasController` → `PWWorkController` → `PWController`.
- **`PWToolOperation`** — base de **todas las herramientas** (máquina de estados de herramienta).
- **`PWVectorDraw`** — base de las operaciones de **dibujo vectorial** (raíz de `PWBrushDraw`).

## 4. El motor de pincel (canvas + pincel + trazo)

### 4.1 Jerarquía del dibujo

```
PWVectorDraw                      (base del dibujo; 14 vfuncs)
 └── PWBrushDraw                  (dibujo de pincel; 14 vfuncs, sobrescribe ~10)
 └── PWLiquify                    (licuar, también basado en vector)
 └── PWRubberBandDraw             (selección elástica)
```

`PWVectorDraw` es la interfaz abstracta de "dibujar un trazo"; `PWBrushDraw` es su implementación para pincel. Es un hallazgo central: **el pincel de CLIP STUDIO se construye sobre el subsistema vectorial**.

### 4.2 Componentes del pincel (clases `PWBrush*`)

| Clase | Rol inferido | vfuncs | Base |
|---|---|---|---|
| `PWBrushDraw` | Renderiza la "estampa" (dab) del pincel | 14 | `PWVectorDraw` |
| `PWBrushDrawUnit` | **Unidad de trabajo** de dibujo (procesada en paralelo por un hilo) | 2 | — |
| `PWBrushPlot` | Distribuye/coloca las estampas a lo largo del trazo | 2 | — |
| `PWBrushComposite` | **Composición/mezcla** de la estampa sobre el lienzo | 2 | — |
| `PWBrushOffscreenSet` | Conjunto de **buffers offscreen** (máscara/color/textura) | 2 | — |
| `PWBrushStyle` | Definición del pincel (forma, tamaño, dureza, textura…) | 10 | `PWElement` |
| `PWBrushStyleManager` | Gestor de estilos de pincel | 10 | `PWElement` |
| `PWBrushToolStroke` | Un **trazo** producido por la herramienta de pincel | 2 | — |
| `PWBrushTrackingTool` | Herramienta que **captura el trazo** (seguimiento) | 83 | `PWBrushTool` |
| `PWBrushTrackingCollect` | Acumulador de puntos del trazo | 2 | — |
| `PWBrushVelocityMeasure` | Medición de **velocidad** del lápiz | 2 | — |
| `PWBrushHardnessEffect` | Efecto de **dureza** | 2 | — |
| `PWBrushSizeChange` | Cambio de **tamaño** (es una herramienta) | 79 | `PWToolOperation` |
| `PWBrushBlur` / `PWBrushBlurMask` (+Circle/Ellipse/RotatedRect) | Desenfoque del pincel (máscaras circular/elíptica/rectángulo rotado) | 2 | — |
| `PWBrushWaterEdge` / `PWBrushSmoothWaterEdge` | Borde de **acuarela** (y suavizado) | 2 | — |
| `PWBrushColorAverage` | Promediado de color | 2 | — |
| `PWBrushFixedSpray` | Rociado (spray) fijo | 10 | `PWElement` |
| `PWBrushPatternImage/MaterialArray/Style` | Pinceles de **patrón/imagen/material** | — | `PWElement` |
| `PWBrushParameterEffector` / `PWBrushEffectorGraphData/Settings` | **Dinámica** del pincel (parámetros según presión/velocidad) | — | — |
| `PWBrushModalMode` | Modo modal del pincel | — | — |

### 4.3 `PWBrushDraw` descompilado — qué hace cada método virtual

Los métodos virtuales de `PWBrushDraw` (direcciones en `__text`) revelan el pipeline de una estampa:

| vfunc | dirección | Interpretación (por el pseudocódigo) |
|---|---|---|
| 0 | `0x1024a0684` | thunk → destructor |
| 1 | `0x1024a0688` | thunk → destructor con `delete` |
| 2 | `0x1024a06b4` | Configura estado + `PWBrushOffscreenSet` (prepara buffers) + dibuja |
| 3 | `0x1024a2b24` | Lee parámetros de la **punta** desde `PWBrushStyle` |
| 4 | `0x1024a2c08` | Calcula **modulación de opacidad/presión** (ratio) |
| 5 | `0x1024a2cd0` | **Dispatch principal de dibujo**: según flag `0x20` (modo borde/acuarela) llama a `sub_1024A2DE4` o `sub_1024A31A4` |
| 6 | `0x1024a3628` | Calcula **distancia/velocidad** entre dos puntos (`sqrt(dx²+dy²)`) |
| 7 | `0x1024a36ec` | **Genera el contorno elíptico de la punta** (polígono de 4–80 segmentos; `360/n` por paso) |
| 8,9 | `0x10007aa60` | `__cxa_pure_virtual` (heredado abstracto de `PWVectorDraw`) |
| 10 | `0x1024a3884` | Test de **recorte** (intersección de rectángulo con la estampa) |
| 11 | `0x1024a39a4` | Inicializa desde un trazo, configura offscreen y dispara el **callback de dibujo del canvas** |
| 12 | `0x1024a3dc0` | Itera el **array de puntos** (stride 16 = `{x,y}` dobles) y reconstruye la ruta/polilínea |
| 13 | `0x1024a3e68` | Configuración completa + ejecución del dibujo (devuelve bool) |

Observaciones estructurales en `PWBrushDraw` (offsets observados):
- `+72/+80` → `shared_ptr<PWBrushStyle>` (la punta/definición del pincel).
- `+104` → `double` (radio/tamaño del pincel).
- `+232` → `shared_ptr<PWBrushOffscreenSet>` (buffers offscreen de la estampa).
- `+8` → rectángulo de caja (bounds); `+24/+28` → origen (int).
- `+48` y `+592` → acumuladores de puntos (vectores).
- `+376` → objeto usado en el test de recorte.
- `+192`, `+208`, `+256`, `+616` → flags de modo.

### 4.4 Efectos y dinámica (lo que hace "potente" al pincel)

La familia de efectos apunta a un motor de estampa con:
- **Forma de punta** elíptica con dureza variable (`PWBrushHardnessEffect`), desenfoque (`PWBrushBlur` + máscaras `Circle/Ellipse/RotatedRect`).
- **Bordes de agua/acuarela** (`PWBrushWaterEdge`, `PWBrushSmoothWaterEdge`).
- **Rociado** (`PWBrushFixedSpray`), **promediado de color** (`PWBrushColorAverage`).
- **Patrones/imagen/material** (`PWBrushPattern*`).
- **Dinámica por parámetro** (`PWBrushParameterEffector`, `PWBrushEffectorSettings/GraphData`): tamaño/opacidad/dureza modulados por **presión, inclinación y velocidad** (`PWBrushVelocityMeasure`).

### 4.5 El trazo (pipeline entrada → píxel)

```
PWBrushTrackingTool  (83 vfuncs, extiende PWBrushTool → PWToolOperation)
   │  registra callback miembro  PWBrushTrackingTool::sub_1028EF608
   │  lee parámetros del pincel (IDs de ajuste 9501, 9520 …)
   ▼
PWBrushTrackingCollect + PWBrushVelocityMeasure   (acumulan puntos + velocidad)
   ▼
PWBrushToolStroke / PWBrushPlot                   (modelo de trazo + colocación de estampas)
   ▼
PWBrushDrawUnit  (unidades de dibujo) ──► HILO PARALELO (boost::thread)
   ▼
PWBrushDraw (estampa) ──► PWBrushComposite (mezcla) ──► PWBrushOffscreenSet
   ▼
PWCanvas / PWCanvasModel / PWCanvasOpenGLView
```

**Renderizado en paralelo.** El RTTI revela la existencia de un hilo de trabajo:
```
boost::detail::thread_data<
  boost::_bi::bind_t<void,
    void (*)(boost::shared_ptr<Planeswalker::PWBrushDrawUnit>, unsigned int),
    boost::_bi::list<boost::_bi::value<shared_ptr<PWBrushDrawUnit>>, boost::_bi::value<unsigned int>>
  >>
```
Es decir, las estampas del trazo se empaquetan en `PWBrushDrawUnit` y se rasterizan **en paralelo** (un hilo por unidad, con un índice `unsigned` de banda/franja).

## 5. El canvas

```
PWCanvasModel    → PWUndoModel → PWModel          (modelo del lienzo)
PWCanvasController → PWWorkController → PWController (controlador)
PWCanvasView     → PWView                          (vista genérica; 122 vfuncs)
 └── PWCanvasOpenGLView → PWCanvasView → PWView     (vista OpenGL; 122 vfuncs)
PWCanvas         → PWElement                        (elemento de documento "canvas")
PWCanvasNode     → PWElement
PWCanvasItemBase → PWElement                        (base de items dentro del canvas)
 └── PWCanvasItemImage/Movie/Audio/3DCharacter/3DRoom/3DSmallObject/ClipProject/Pose/...
```

- El canvas es **OpenGL** (`PWCanvasOpenGLView`, `PW3DCOpenGLRenderer`, `PW3DCOpenGLShaderManager`, …).
- Los **items del canvas** (`PWCanvasItem*`) son una jerarquía polimórfica bajo `PWCanvasItemBase`.
- Controles de navegación: `PWCanvasRotateCtrl`, `PWCanvasZoomCtrl`, `PWCanvasSelectionView`, `PWCanvasGuideObjectView`, `PWCanvasObjectHandleView`.
- El modelo usa **undo** vía `PWUndoModel` y comandos `PWCanvas*DoCommand` (`PWCanvasPropertyDoCommand`, `PWCanvasSizeDoCommand`, `PWChangeRasterVolume`).

## 6. Herramientas (ecosistema `PWToolOperation`)

Todas derivan de `PWToolOperation` (79–83 vfuncs, máquina de estados de herramienta). Inventario relevante al dibujo:

- Pincel: `PWBrushTool`, `PWBrushTrackingTool`, `PWBrushTool3DHelper`.
- Relleno: `PWFillTool`, `PWCloseFillTool`, `PWContourFillTool`.
- Trazos: `PWLineTool`, `PWPolylineTool`, `PWStreamLineTool`, `PWConcentrateLineTool`.
- Puntos/spray: `PWDotTool`, `PWDustTool`, `PWCopyStampTool`.
- Selección: `PWLassoTool`, `PWSelectAreaTool`, `PWSelectLayerTool`, `PWRubberBandDraw`.
- Deformación: `PWLiquifyTool` (+ `PWBrushToolStroke`-like `PWLiquifyToolStroke`, `PWLiquifyingPlot`).
- Otros: `PWGradationTool`, `PWTextTool`, `PWVector*Tool`, `PWPerspectiveRulerTool`, `PWSymmetryRulerTool`, etc.

Fábricas: `PWToolFactory` → `PWBrushToolFactory`, `PWFillToolFactory`, `PWVectorToolFactory`, `PWShapeToolFactory`, `PWComicToolFactory`, `PWViewToolFactory`, …

## 7. Hallazgos clave (resumen)

1. **Nombre en clave `Planeswalker`**: `PW*` (motor), `Urza::UR*` (UI), `Odyssey::OD*` (serialización `.clip`), `C3D*` (3D).
2. **El pincel es vectorial**: `PWBrushDraw` hereda de `PWVectorDraw`.
3. **Estampa + composición**: `PWBrushDraw` (dab) → `PWBrushComposite` (blend) → `PWBrushOffscreenSet` (buffers) → canvas.
4. **Multihilo**: `PWBrushDrawUnit` se rasteriza en un `boost::thread` paralelo.
5. **Dinámica rica**: dureza, desenfoque con máscaras geométricas, borde de agua, spray, patrón/material, y efectores por presión/inclinación/velocidad.
6. **Arquitectura MVC + Command + Element-tree**, con persistencia ODC.

## 8. Cómo seguir (si quieres profundizar)

- Renombrar (`rename`) y tipar (`set_type`, `make_data`) las estructuras observadas para que Hex-Rays genere pseudocódigo legible.
- Seguir los `xrefs` de las cadenas de configuración (IDs de ajuste 9501/9520…) para mapear cada parámetro del pincel a su lógica.
- Decompilar `sub_1024A2DE4`/`sub_1024A31A4` (los dos caminos de dibujo de `PWBrushDraw::vfunc5`) y `sub_1024A0874` (el dibujo real).
- Localizar el hilo de `PWBrushDrawUnit` buscando el `bind_t` (función libre `void(shared_ptr<PWBrushDrawUnit>, unsigned)`).

## 9. Archivos generados en esta carpeta

| Archivo | Contenido |
|---|---|
| `REPORT.md` | Este informe |
| `tools_list.json` | Las 66 herramientas MCP de IDA |
| `names.tsv` / `names_demangled.tsv` | 128 341 símbolos (crudos + demangled) |
| `strings.txt` | 54 745 cadenas |
| `pw_classes.txt` | 2 084 clases de `Planeswalker` |
| `vtable_addr.tsv` | tabla clase→vtable (2 543 clases) |
| `rtti_report.tsv` | jerarquía RTTI + vfuncs por clase |
| `decomp/*.c` | pseudocódigo descompilado (motor de pincel) |
| `ida_mcp.py`, `decompile_batch.py`, `dump_names.py`, `analyze_classes.py` | scripts de extracción |
| `survey_binary.json` | overview del binario |

---

## 10. Pseudocódigo legible (tipado y renombrado de `PWBrushDraw`)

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
v6 = *((_DWORD *)this->m_brushStyle + 32);   // flag dentro de PWBrushStyle
```

### Estructura reconstruida

`struct PWBrushDraw` (declarada en [`PWBrushDraw.h`](</Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/PWBrushDraw.h>)), **624 bytes (0x270)**, base `PWVectorDraw` (72 bytes):

| Offset | Campo | Tipo / significado |
|---|---|---|
| 0x00 | `vptr` | vtable (`_ZTV` + 0x10) |
| 0x18/0x1C | `origin_x`/`origin_y` | origen del dibujo |
| 0x48 | `m_brushStyle` | `shared_ptr<PWBrushStyle>` |
| 0x68 | `m_size` | radio/tamaño del pincel (double) |
| 0xC0 | `m_flag192` | flag (modo borde/acuarela) |
| 0xD0 | `m_flag208` | flag |
| 0xE0 | `m_default224` | default = 33 |
| 0xE8 | `m_offscreenSet` | `shared_ptr<PWBrushOffscreenSet>` (472 B) |
| 0x100 | `m_flag256` | flag |
| 0x108/0x110 | `m_scale_x`/`m_scale_y` | default 1.0 |
| 0x118/0x11C | `m_dim_w`/`m_dim_h` | default 1×1 |
| 0x130/0x140 | `m_f304`/`m_f320`/`m_f336` | buffers de render (120 B / 760 B / 760 B) |
| 0x178 | `m_clipObj` | objeto de recorte |
| 0x250 | `m_points` | acumulador de puntos del trazo |
| 0x268 | `m_flag616` | flag |

### Métodos renombrados (17 funciones en `decomp_typed/`)

| Dirección | Nombre | Qué hace (ya legible) |
|---|---|---|
| `0x1024a045c` | `PWBrushDraw__ctor` | inicializa todos los campos |
| `0x1024a05d8` | `PWBrushDraw__dtor` | libera campos |
| `0x1024a06b4` | `PWBrushDraw__SetupAndDraw` | configura offscreen y dibuja |
| `0x1024a2b24` | `PWBrushDraw__GetTipParams` | lee forma de la punta |
| `0x1024a2c08` | `PWBrushDraw__ComputeOpacity` | modulación de opacidad |
| `0x1024a2cd0` | `PWBrushDraw__Draw` | **dispatch**: flag `0x20` → `DrawWaterEdge` / `DrawNormal` |
| `0x1024a3628` | `PWBrushDraw__MeasureDistance` | velocidad (√(dx²+dy²)) |
| `0x1024a36ec` | `PWBrushDraw__PlotEllipse` | genera el contorno elíptico (4–80 segmentos) |
| `0x1024a3884` | `PWBrushDraw__ClipTest` | test de recorte |
| `0x1024a39a4` | `PWBrushDraw__InitFromStroke` | init desde un trazo |
| `0x1024a3dc0` | `PWBrushDraw__BuildPath` | reconstruye la ruta de puntos |
| `0x1024a3e68` | `PWBrushDraw__DrawStroke` | dibuja el trazo completo |
| `0x1024a07a0` | `PWBrushDraw__Setup` | asigna perezosamente los buffers de render |
| `0x1024a0874` | `PWBrushDraw__DrawCore` | núcleo del dibujo |
| `0x1024a13d4` | `PWBrushDraw__ExecuteDraw` | ejecuta el dibujo |
| `0x1024a2de4` | `PWBrushDraw__DrawWaterEdge` | camino con borde de agua |
| `0x1024a31a4` | `PWBrushDraw__DrawNormal` | camino normal |

### Hallazgos adicionales del tipado

- **`PWBrushOffscreenSet` = 472 bytes (0x1D8)** (asignado en `Setup`).
- El pincel asigna **dos buffers de 760 B (0x2F8)** para raster (`m_f320`, `m_f336`) y uno de **120 B (0x78)** (`m_f304`).
- La punta del pincel es una `PWBrushStyle` con un **campo de flags en +0x80** (bit `0x20` = modo borde/agua; bit `0x40` = aspect/roundness).
- `Draw` decide el algoritmo por ese flag: `m_brushStyle.flags & 0x20`.

## 11. Siguiente iteración sugerida

Para seguir mejorando la legibilidad (en orden de impacto):
1. Definir `PWBrushStyle` (la punta), `PWBrushOffscreenSet`, `PWVectorDraw` y aplicar `this` a sus métodos.
2. Tipar `PWBrushTool`/`PWBrushTrackingTool` y `PWBrushToolStroke` (el pipeline de captura).
3. Tipar `PWCanvasModel`/`PWCanvasOpenGLView`.
4. Tipar `PWBrushStyleManager` y los efectores (`PWBrushHardnessEffect`, `PWBrushWaterEdge`, `PWBrushBlurMask*`).
5. Renombrar los helpers internos restantes (`sub_1024C4*` = consultas de `PWBrushStyle`).

Los cambios quedan persistidos en el IDB abierto (IDA los recuerda en la sesión). Guarda la base (`Ctrl+W` / `idb_save`) para no perderlos.

---

## 12. Segunda iteración: punta (`PWBrushStyle`), offscreen y base vectorial

Tipé y renombré 9 funciones más (26 en total en `decomp_typed/`), cubriendo las clases que `PWBrushDraw` referencia. Ahora el `Draw` se lee casi como fuente:

```c
if ( (m_brushStyle->flags & 0x20) != 0 )
    PWBrushDraw__DrawWaterEdge(this, ...);
else
    PWBrushDraw__DrawNormal(this, ...);
```

### Estructuras nuevas (en [`brush_types.h`](</Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/brush_types.h>))

| Struct | Tamaño | Notas |
|---|---|---|
| `PWVectorDraw` | 72 B (0x48) | base del dibujo; `origin_x/y`, acumulador de puntos en `f30` |
| `PWBrushStyle` | **1856 B (0x740)** | la punta; **flags DWORD en +0x80** (default `0x1C600`) + ~15 sub-objetos de dinámica |
| `PWBrushOffscreenSet` | **472 B (0x1D8)** | ~50 slots de 16 B (buffers offscreen) + `scale_x/scale_y` (1.0) |
| `PWBrushDraw` | 624 B (0x270) | ahora con `PWBrushStyle *m_brushStyle` y `PWBrushOffscreenSet *m_offscreenSet` |

### Métodos añadidos

- `PWBrushStyle__ctor/dtor/clone` — `clone` hace `operator new(0x740)` (confirma el tamaño de la punta).
- `PWBrushOffscreenSet__ctor/SetA/SetRect/Commit`.
- `PWVectorDraw__ctor/dtor`.

### Interpretación consolidada del motor de pincel

1. **Punta = `PWBrushStyle` (1856 B)**: un objeto grande con flags de modo (bit `0x20` = borde de agua, `0x40` = roundness) y ~15 sub-objetos que modelan **dureza, tamaño, opacidad, densidad, textura, mezcla**… (inicializados por `sub_1024AF400`, uno por parámetro).
2. **Estampa = `PWBrushDraw` (624 B)**: usa `PWBrushStyle` (punta) + `PWBrushOffscreenSet` (buffers) + dos buffers de raster de 760 B.
3. **Composición = `PWBrushOffscreenSet` (472 B)**: mantiene los buffers de color/máscara/textura y los factores de escala; `Commit` los vuelca al canvas.
4. **Base = `PWVectorDraw` (72 B)**: origen + acumulador de puntos, compartido con `PWLiquify` y `PWRubberBandDraw`.

## 13. Siguiente iteración sugerida

Ahora el `PWBrushDraw` ya es legible. El siguiente objetivo de mayor impacto es el **pipeline de captura del trazo**:
- `PWBrushToolStroke` (contiene el `PWBrushDraw` que renderiza),
- `PWBrushTool` / `PWBrushTrackingTool` (máquina de estados + captura de eventos),
- `PWBrushTrackingCollect` + `PWBrushVelocityMeasure` (puntos y velocidad del lápiz).

Y en paralelo, renombrar los helpers `sub_1024C4*` (consultas de `PWBrushStyle`: `sub_1024C4BBC` = tamaño, `sub_1024C4C78` = aspect/roundness, `sub_1024C4CC8` = densidad, `sub_1024C465C` = forma de punta, `sub_1024C4720`/`sub_1024C4D64` = modulación).

---

## 14. Tercera iteración: pipeline de captura del trazo

Tipé y renombré 11 funciones más (37 en total en `decomp_typed/`), cubriendo el flujo **entrada → trazo → render**.

### Estructuras nuevas (en [`brush_pipeline.h`](</Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/brush_pipeline.h>))

| Struct | Tamaño | Rol |
|---|---|---|
| `PWBrushToolStroke` | 352 B (0x160) | el **trazo**: contiene `m_draw` = `PWBrushDraw` (el renderizador, 624 B) |
| `PWBrushVelocityMeasure` | 144 B (0x90) | mide la **velocidad** del lápiz (`m_maxVelocity`, default 1.0) |
| `PWBrushTrackingCollect` | 48 B (0x30) | acumula los **puntos** del trazo (más un buffer heap de 0xE8) |
| `PWBrushTool` | ~856 B | herramienta base (hereda `PWToolOperation`, 79 vfuncs) |
| `PWBrushTrackingTool` | 1088 B (0x440) | captura del trazo (hereda `PWBrushTool`) |

### Campos clave de `PWBrushTrackingTool`

| Offset | Campo | Significado |
|---|---|---|
| 0x3D0 (+976) | `m_dispatcher` | despachador de eventos (registra callbacks `boost::function`) |
| 0x3F0 (+1008) | `m_tracking` | estado de seguimiento (`PWBrushTrackingCollect`) |
| 0x434 (+1076) | `m_state434` | estado de la pluma (down/up) |
| 0x438 (+1080) | `m_state438` | modo del pincel (0..4) |

El constructor además registra un **puntero global** (`qword_104CB31C8` = la herramienta activa), confirmando el patrón "herramienta actual" (singleton de la herramienta en uso).

### El flujo ya es legible

```c
// PWBrushToolStroke__ctor: el trazo crea su renderizador
v3 = (PWBrushDraw *)operator new(0x270u);   // PWBrushDraw = 624 B
j_PWBrushDraw__ctor(v3);
sub_1028EBA30(&this->m_draw, v3);            // m_draw = shared_ptr<PWBrushDraw>

// PWBrushTrackingTool__OnStroke: máquina de estados de captura
v16 = sub_1021B0540(&this->m_dispatcher, ...);
this->m_state438 = sub_102E2A5F8(...) == 0;
...
sub_1028EE370(&this->m_tracking, &v28);      // actualiza el acumulador
sub_1028EE37C(&this->m_tracking, &v25);
```

### Pipeline consolidado (entrada → píxel)

```
PWBrushTrackingTool (1088 B)  ── m_dispatcher / m_tracking / m_state4xx
   │  OnStroke*: lee eventos de pluma (presión/posición), decide modo (0..4)
   ▼
PWBrushToolStroke (352 B)  ── m_draw: PWBrushDraw (624 B)
   │  crea el renderizador al iniciar el trazo
   ▼
PWBrushDraw  ── PWBrushStyle (punta, 1856 B) + PWBrushOffscreenSet (buffers, 472 B)
   │  PlotEllipse → DrawNormal/DrawWaterEdge → ExecuteDraw → Commit
   ▼
PWCanvas / PWCanvasOpenGLView
```

## 15. Estado actual y siguiente paso

**Logrado**: 37 funciones tipadas y renombradas; el núcleo del pincel (`PWBrushDraw` + punta + offscreen) y el pipeline de captura (`PWBrushTrackingTool` + `PWBrushToolStroke`) ya producen pseudocódigo legible en `decomp_typed/`.

**Siguiente (opcional)**: tipar `PWToolOperation` (base común de 79 vfuncs), los helpers `sub_1024C4*` (consultas de la punta), o `PWCanvasModel`/`PWCanvasOpenGLView` (el lienzo). Los cambios persisten en el IDB; guarda con `Ctrl+W`.

---

## 16. El motor del canvas (documento + vista + render OpenGL)

Reconecté al MCP (nueva instancia, pid 3092) y verifiqué que **los tipos/renombres previos persistieron** en el IDB. Luego tipé y renombré 18 funciones más (55 en total en `decomp_typed/`), cubriendo el lienzo y su pipeline de render.

### Jerarquía (MVC + árbol de elementos)

```
PWCanvasModel (1184 B)  → PWUndoModel → PWModel          (MODELO: estado del documento/capas, undo)
PWCanvasController (640 B) → PWWorkController → PWController  (CONTROLADOR)
PWCanvasView (864 B)    → PWView                          (VISTA base)
 └── PWCanvasOpenGLView (952 B) → PWCanvasView            (VISTA OpenGL)
PWCanvas (400 B)        → PWElement                       (elemento "canvas" del documento)
PWCanvasNode (296 B)    → PWElement                       (nodo del árbol del canvas)
PWCanvasItemBase (576 B)→ PWElement                       (base de los items dentro del canvas)
 └── PWCanvasItemImage / Movie / Audio / 3DCharacter / 3DRoom / 3DSmallObject / ClipProject / Pose / ...
```

### Pipeline de render (GPU)

```
PWCanvasOpenGLView (952 B)          [campo m_glFlag en +860]
   │  PWCanvasOpenGLView__Draw: renderiza 2 buffers (+904, +920)
   ▼
PW3DCOpenGLRenderingManager (40 B)   [m_bufferManager + m_renderer]
   ▼
PW3DCOpenGLRenderer (48 B)           [BATCHER de llamadas GL]
   ├─ m_glCtx     : sub-objeto GL de 840 B (0x348)
   ├─ m_renderer  : shared_ptr a un renderer
   └─ m_drawCount : contador de draws → glFlush() cada 2001
   ▼
PW3DCOpenGLBufferManager (8 B)       [gestión de buffers]
```

El lienzo se dibuja como **mallas GPU**: el renderer recibe `PW3DDMeshDataT<shared_ptr<PW3DIVertexBuffer>>` (datos de malla + vertex buffers) y hace *batching* de llamadas de dibujo (`glFinish` para sincronizar, `glFlush` cada ~2000 draws).

### Métodos del renderer (legibles)

```c
// PW3DCOpenGLRenderer__DrawMesh
sub_102012CE0(this, meshData);
DrawElemArray = PW3DDMeshDataT<...>::GetDrawElemArray(meshData);
this->m_drawCount -= 1171354717 * (nDrawElems >> 6);   // acumula draw-elems (hash)
if ( this->m_drawCount >= 2001 ) {
    glFlush();
    this->m_drawCount = 0;
}
```

### Detalles notables

- `PWCanvas` tiene **dimensión/resolución por defecto 72.0** (doble en +0x100) y otro **30.0** (en +0x120) — parámetros de impresión/resolución del lienzo.
- El modelo `PWCanvasModel` (1184 B) guarda el estado de capas con soporte de **undo** (`PWUndoModel`) y varios sub-objetos de estado (transformaciones, selección).
- `PWCanvasItem*` forma una **jerarquía polimórfica de items** bajo `PWCanvasItemBase` (imagen, película, audio, 3D, clip, pose…), persistida vía `PWElement`.

## 17. Estado final del análisis del motor

Resumen de lo reconstruido (todo en `decomp_typed/`, 55 funciones tipadas):

1. **Pincel**: `PWBrushDraw` + `PWBrushStyle` (punta) + `PWBrushOffscreenSet` + efectos/dinámica.
2. **Captura**: `PWBrushTrackingTool` + `PWBrushToolStroke` + `PWBrushVelocityMeasure` + `PWBrushTrackingCollect`.
3. **Canvas**: `PWCanvasModel`/`PWCanvasView`/`PWCanvasOpenGLView`/`PWCanvasController` + árbol `PWCanvasNode`/`PWCanvasItem*`.
4. **Render GL**: `PW3DCOpenGLRenderer`/`PW3DCOpenGLRenderingManager`/`PW3DCOpenGLBufferManager`.

Los cambios persisten en el IDB (guardar con `Ctrl+W` para consolidar). Estructuras en [`brush_types.h`](</Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/brush_types.h>), [`brush_pipeline.h`](</Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/brush_pipeline.h>) y [`canvas_types.h`](</Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/canvas_types.h>).

---

## 18. Escarbado profundo por las 6 áreas del motor de lienzo

Segunda pasada con el MCP de IDA, tipando 32 funciones más (87 en total en `decomp_typed/`) y reconstruyendo los subsistemas restantes.

### Área 1 — Modelo de datos y árbol de capas

| Clase | Tamaño | Rol |
|---|---|---|
| `PWElement` | 88 B | **base de todo**: nodo de árbol con `kind` (+8), `id` (+12, default -1), 2 pares nombre/ref (+24/+32, +40/+48) y **lista intrusiva de hijos** (+56/+64, head=tail=self) |
| `PWModel` | ~96 B | base MVC: shared_ptr de contexto + lista de observadores |
| `PWUndoModel` | ~224 B | modelo con **undo** (límite **200 pasos** en +200) + dispatcher (+168) |
| `PWController` | ~96 B | base controlador (mismo patrón que PWModel) |
| `PWView` | ~800 B | base vista (119 vfuncs), también con lista de hijos |
| `PWDoCommand` | ~80 B | **Command pattern** (undo/redo): typeId + datos |

Patrón clave: **`PWControllerT<T, BaseController>`** — los controladores son plantillas sobre su modelo (`PWControllerT<PWCanvasModel, PWWorkController>`).

### Área 2 — Núcleo del pincel (objetos de datos)

| Clase | Tamaño | Rol |
|---|---|---|
| `PWBrushComposite` | ~488 B | **composición/mezcla**: modo de mezcla, color, matrices (2 constantes xmmword) |
| `PWBrushPlot` | ~676 B | **colocación de estampas**: espaciado (1.0), 5 sub-objetos, límite 255 |
| `PWBrushDrawUnit` | ~752 B | **unidad de trabajo paralelo**: 13 OWORDs de parámetros + 2 sub-objetos |

### Área 3 — Captura + dinámica

- **`PWBrushParameterEffector` (~88 B)**: la **dinámica por parámetro** (mapea presión/velocidad → valor mediante una curva). Hallazgo clave: `PWBrushStyle` contiene **~15 de estos** (uno por parámetro: tamaño, opacidad, dureza, densidad, textura…).
- **`PWBrushEffectorGraphData` (~376 B, → PWElement)**: la **curva editable** de dinámica.
- **`PWBrushVelocityMeasure` (144 B)**: velocidad del lápiz.

### Área 4 — Efectos de la punta

| Clase | Tamaño | Detalle |
|---|---|---|
| `PWBrushHardnessEffect` | ~92 B | **dureza**: bitmask `1 << índice`, valor default `-1.0` |
| `PWBrushWaterEdge` | ~376 B | **acuarela**: objeto grande (estado de simulación de agua) |
| `PWBrushBlur` | ~208 B | desenfoque + máscara (sub-objeto con radio 7) |
| `PWBrushFixedSpray` | ~132 B (→ PWElement) | rociado |
| `PWBrushPatternImage/Style` | → PWElement | pinceles de patrón/imagen |

### Área 5 — Render y rendimiento

- **`PW3DCOpenGLRenderer` (48 B)**: *batching* de llamadas GL (`glFlush` cada 2001 draw-elems, `glFinish` para sincronizar), dibuja mallas `PW3DDMeshDataT<shared_ptr<PW3DIVertexBuffer>>`.
- **`PWBrushDrawUnit`** se procesa en **hilos paralelos** (`boost::thread`, worker `void(shared_ptr<PWBrushDrawUnit>, unsigned)` — confirmado por RTTI).

### Área 6 — Ecosistema de herramientas

- **`PWToolOperation` (~100 B, 79 vfuncs)**: máquina de estados de herramienta; `+96 = 1000` (límite de puntos/throttle).
- **`PWToolFactory`**: **docenas de subclases** (una por herramienta) — patrón Factory.
- **`PWToolManager` (18 vfuncs) → `PWToolManagerBase`**: gestión de herramientas.

## 19. Inventario final

**87 funciones tipadas y renombradas**, 30+ estructuras definidas. Cobertura del motor de lienzo:

```
Documento (PWElement → árbol)
  ├── Modelo (PWModel/PWUndoModel) + Controlador (PWController) + Vista (PWView)
  ├── Canvas (PWCanvasModel/PWCanvasOpenGLView/PWCanvasController) + items (PWCanvasItem*)
  └── Capas (raster/vector/link) + comandos (PWDoCommand)
Pincel (PWBrushDraw + PWBrushStyle/punta + PWBrushOffscreenSet + PWBrushComposite/PWBrushPlot)
  ├── Dinámica (PWBrushParameterEffector ×15 + PWBrushVelocityMeasure + graph)
  └── Efectos (dureza/acuarela/desenfoque/spray/patrón)
Captura (PWBrushTrackingTool/PWBrushToolStroke/PWBrushTrackingCollect)
Render (PW3DCOpenGLRenderer/RenderingManager/BufferManager + PWBrushDrawUnit paralelo)
Herramientas (PWToolOperation/PWToolFactory/PWToolManager)
```

---

## 20. Acuarela, composición por capas y serialización

Tercera pasada (28 funciones más, **99 en total** en `decomp_typed/`), cubriendo los tres subsistemas.

### 20.1 Simulación de acuarela (borde de agua)

- **`PWBrushWaterEdge` (~376 B)**: estado de la simulación de agua; **`PWBrushSmoothWaterEdge`** suaviza el borde.
- El dispatch está en `PWBrushDraw::Draw`: `m_brushStyle->flags & 0x20` → `DrawWaterEdge` (vs `DrawNormal`).
- **Algoritmo = simulación de doble buffer** (flag `+352 == 2`), usando dos buffers (`+320` y `+336`) y composición vía `PWBrushComposite`. Cuatro pasos (ya tipados):

| Método | Rol |
|---|---|
| `PWBrushDraw__WaterEdgeSetup` | prepara/elige buffer(es) y aplica el modo de agua (valor 33 default) |
| `PWBrushDraw__WaterEdgeSample` | muestrea el borde en una posición redondeada (px) |
| `PWBrushDraw__WaterEdgeSimulate` | bucle por-pixel de la simulación (el más grande, 6.8 KB) |
| `PWBrushDraw__WaterEdgeRender` | compone el resultado (umbral por tamaño + composición) |

Interpretación: el "wet edge"/acuarela se modela como **acumulación de pigmento en dos buffers** (agua + pigmento) que se re-componen cada estampa, en vez de un simple borde.

### 20.2 Composición por capas (importante)

| Clase | Tamaño | Rol |
|---|---|---|
| `PWLayer` | ~584 B (→ PWElement) | **la capa**: contenido (+88), lista de sub-capas/efectos (+112 y +312 auto-referenciadas), opacidad (default 1.0, +400), tamaño 256 (+448) |
| `PWLayerComp` | ~216 B (→ PWElement) | **composición de capa**: parámetros de mezcla |
| `PWLayerRender` | ~280 B | **renderizador**: opacidad 128 (+60), transformación, 2 sub-objetos de render |
| `PWCompositeGray` | ~120 B | **modo de mezcla "escala de grises/luminosidad"** con matrices de color (2 constantes xmmword) |
| `PWRasterFilterPass` / `PWRasterFilterPassHandler` / `PWRasterFilterRunInfo/RunResult` | — | pipeline de filtros raster por pasadas |

- `PWLayerRender::Render` (16.7 KB) es el **bucle principal de composición**: itera el contenido de la capa, obtiene mezcla/opacidad/transformación vía métodos de `PWLayer` (`sub_10257xxxx`) y compone con funciones raster de bajo nivel (`sub_1036xxxx`).
- Los **modos de mezcla** son clases `PWComposite*` con matrices de color (el de grises convierte a luminosidad). El motor separa "composición" (qué se mezcla) de "filtro" (procesado raster por pasadas).

### 20.3 Serialización (formato `.clip` / Odyssey)

| Clase | Tamaño | Rol |
|---|---|---|
| `PWDataStream` | ~72 B (10 vfuncs) | **stream de bytes buffered** (buffer de **64 KB = 0x10000**); primitivas read/write/seek |
| `PWExportStream` / `PWImportStream` | ~32 B | envoltorios de export/import; lanzan `PWException` si el stream falla |
| `PWDocumentOpenDB` | ~16 B | abre la **base de datos `.clip`** |
| `Odyssey::serialize::ODCImporterT<T>` / `ODCChunkCellImporterT<T>` / `ODCChunkCellIgnoreT<T>` | — | importación **por chunks/celdas** (plantillas) |

- El formato `.clip` es **chunk/cell + traits**: cada objeto define `serialize_traits<T>` con **etiquetas** por campo (vimos `kSerializeLabelOpacity`), de modo que la serialización es un mapa clave→valor de chunks, tolerante a versiones (los `ODCChunkCellIgnoreT` ignoran celdas desconocidas).
- El stream base maneja un buffer de 64 KB, y las capas/documento se guardan como chunks etiquetados.

## 21. Resumen de la sesión (estado final)

**99 funciones tipadas y renombradas**, ~35 estructuras, y cobertura arquitectónica completa:

```
Documento .clip (Odyssey ODC chunks) ⇄ PWDataStream/PWDocumentOpenDB
  └── árbol de elementos (PWElement) → capas (PWLayer/PWLayerComp) + canvas (PWCanvas/items)
        └── PWLayerRender (composición por capas, modos de mezcla PWComposite*)
Pincel (PWBrushDraw + punta PWBrushStyle + dinámica PWBrushParameterEffector ×15
        + efectos: dureza/desenfoque/spray/patrón/acuarela PWBrushWaterEdge)
Captura (PWBrushTrackingTool/PWBrushToolStroke/PWBrushTrackingCollect/PWBrushVelocityMeasure)
Render (PW3DCOpenGLRenderer/RenderingManager/BufferManager + PWBrushDrawUnit en hilos)
Herramientas (PWToolOperation/PWToolFactory/PWToolManager)
```
