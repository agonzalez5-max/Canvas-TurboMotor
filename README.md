# Índice maestro — Estudio del motor de lienzo

> Estudio **educativo** de un motor de pintura real: la aplicación comercial de ilustración (1.5) y su
> binario macOS arm64, leídos con un servicio local de análisis. El material se publica ya saneado y
> organizado por subsistemas.
>
> Banco: **368 380 funciones** · 54 745 cadenas · 2 084 clases · 2 543 clases con vtable.

## Resultado en una línea

Se reconstruyó la arquitectura completa del motor de dibujo/cómic: **documento `.ctm` → árbol de capas → composición → pincel (punta + dinámica + efectos) → captura de trazo → render GPU paralelo → herramientas**, más los subsistemas de filtros, color, 3D, texto CJK, tonos de trama, materiales, IA, animación, batch y UI.

---

## 📚 Documentos (orden recomendado de lectura)

| Documento | Contenido |
|---|---|
| **[REPORT.md](REPORT.md)** | Núcleo del motor de dibujo: `BrushDraw` + punta + offscreen, pipeline de trazo, canvas y render GL. |
| **[ARQUITECTURA.md](ARQUITECTURA.md)** | Diagrama de arquitectura **de inicio a fin** (Mermaid + clases). |
| **[arquitectura.svg](arquitectura.svg)** | Diagrama **SVG autocontenido** (abre en cualquier navegador). |
| **[ANALISIS.md](ANALISIS.md)** | Motor de lienzo + **barra de herramientas** + inventario de funcionalidad + hoja de ruta. |
| **[PLAN_POTENCIAR.md](PLAN_POTENCIAR.md)** | **16 mejoras** con algoritmos y orden de ejecución (para llevarlo al siguiente nivel). |
| **[FUNCIONALIDAD.md](FUNCIONALIDAD.md)** | Inventario funcional por subsistema (filtros, color, 3D, texto, IA, materiales…). |
| **[PROFUNDIZACION.md](PROFUNDIZACION.md)** | **Profundización** de los 10 subsistemas (jerarquías, layouts, algoritmos). |
| **[INTERFACES.md](INTERFACES.md)** | Las tres **interfaces**: UI (ventana/vista/attachment), plugin de filtro, red AILIA. |

## 🗺️ Arquitectura (resumen)

```
Documento .ctm (Serializacion C chunks) ⇄ DataStream/DocumentOpenDB
  └── árbol Element → capas (Layer/LayerComp) + canvas (Canvas/items)
        └── LayerRender (composición por capas, modos Composite*)
Pincel (BrushDraw + BrushStyle/punta + BrushParameterEffector×15
        + efectos: dureza/desenfoque/acuarela/spray/patrón)
Captura (BrushTrackingTool/BrushToolStroke/BrushTrackingCollect/BrushVelocityMeasure)
Render (3DCOpenGLRenderer/RenderingManager/BufferManager + BrushDrawUnit en hilos)
Herramientas (ToolOperation/ToolFactory/ToolManager/ToolVariant)
UI (Window/View/Attachment + capa MVC en `Interfaz`)
```

**Patrones**: MVC + Command (undo) + Element-tree + Factory + GPU batching + hilos + serialización chunk/cell tolerante a versiones.

## 🎯 Hallazgos clave

1. **El pincel es vectorial**: `BrushDraw` hereda de `VectorDraw`.
2. **Render paralelo**: `BrushDrawUnit` se rasteriza en hilos `boost::thread`.
3. **La punta tiene ~15 efectores** (`BrushParameterEffector`) — uno por parámetro (presión/velocidad → valor).
4. **Acuarela = simulación de doble buffer** (agua + pigmento).
5. **Gestión de color sí existe** (LUT + CMYK), no falta.
6. **Interoperabilidad**: importa pinceles **ABR de Photoshop** (`ImportAbr`).
7. **IA** vía framework **AILIA** (generación de imagen).
8. **Filtros extensibles por plugins** (Initialize/Run/Terminate).

---

## 🧩 Artefactos generados

### Extractos tipados — `extractos/` (95 funciones)

Extractos **legibles** (con `this->campo` y nombres descriptivos), cubriendo pincel, captura, canvas, capas, filtros, color, 3D, serialización y más.

### Estructuras reconstruidas — `*_types.h`

Definiciones C de las clases (tamaños/offsets), declaradas en la base de análisis:
`brush_types.h` · `brush_pipeline.h` · `canvas_types.h` · `base_types.h` · `layer_types.h` · `filter_types.h` · `color_types.h` · `d3_types.h` · `ser_types.h` · `area*.h` · `BrushDraw.h`.

### Volcados crudos (base de análisis local)

| Archivo | Contenido |
|---|---|
| `nombres.tsv` / `nombres_legibles.tsv` | 128 341 símbolos (crudos y legibles); la columna codificada conserva longitudes antiguas |
| `cadenas.txt` | 54 745 cadenas |
| `tipos.tsv` | jerarquía RTTI + vfuncs de 2 543 clases |
| `funciones_virtuales.tsv` | tabla clase → vtable |
| `clases.txt` | 2 084 clases |

### Scripts reutilizables

| Script | Uso |
|---|---|
| `entorno.py` | importa los módulos del analizador para los cuatro scripts que leen la base |
| `puente.py` | cliente del servicio local (handshake + `tools/call`) |
| `aplicar_tipos.py` | declara structs, tipa, renombra, recompila y vuelve a extraer |
| `extraer_lote.py` | extrae una lista de direcciones |
| `analizar_clases.py` | reconstruye RTTI + vtables de todas las clases |
| `volcar_nombres.py` / `volcar_cadenas.py` | vuelca nombres y cadenas |

---

## 🏷️ Origen y saneado

El material viene de una aplicación comercial de ilustración y aquí se ha saneado para que no quede
ni su nombre ni el de su fabricante:

- Prefijos cortos eliminados (`PW`, `UR`, `OD`, `C3D`) y espacios de nombre traducidos: `Motor`,
  `Interfaz` (UI), `Serializacion`, `TresD` (3D).
- El nombre de la aplicación se sustituye por **`CanvasTurboMotor`** en rutas y cadenas; el fabricante,
  por `oncromatic`. La extensión del documento se cita como **`.ctm`**.
- Archivos y carpetas con nombres neutros: `extractos/`, `extractos_crudos/`, `nombres*.tsv`,
  `cadenas.txt`, `clases.txt`, `tipos.tsv`, `funciones_virtuales.tsv`.

Fuera queda también el vocabulario de la herramienta con la que se hizo el estudio: no se nombra, y la
base de la que salen los volcados se cita como `CanvasTurboMotor.base`. Lo único que sigue llamándose
como se llamaba son los conceptos de C++ (`vtable`, `vfunc`, `RTTI`, `sub_*`) y los módulos nativos
del analizador, que viven en `entorno.py`, más los nombres y valores que el servicio espera en sus
llamadas (`decompile`, `set_type`, formato `ida`), que no se pueden traducir sin romperlo.

Las cadenas y los nombres codificados son, por tanto, **adaptados**, no literales. Quedan siglas
cortas de subsistema (`BV`, `UX`, `SC`…) en las listas y palabras de concepto que no vienen del nombre
(`ClipPlane`, `MotionClip`). Los extractos no compilan: los nombres que empiezan por dígito
(`3DCOpenGLRenderer`) siguen así. El texto es una reconstrucción; la licencia MIT de este repositorio cubre la
reconstrucción y los documentos, no la aplicación de la que salen.

## 🔁 Cómo continuar / reproducir

1. **Conectar**: levanta el servicio de análisis en `127.0.0.1:13337` (interfaz MCP con herramientas
   `server_health` y `decompile`) y comprueba que responde con
   `python3 puente.py tools/call '{"name":"server_health","arguments":{}}'`.
2. **Añadir una clase nueva**: `aplicar_tipos.py <header.h> <elementos.tsv>` con el formato
   `addr<TAB>signature<TAB>name`.
3. **Extraer algo**: `python3 extraer_lote.py <archivo.txt>` (líneas `label<TAB>addr`).
4. Lo tipado y renombrado vive en la base de análisis y hay que guardarlo para conservarlo.

## ⚠️ Nota

Todo el material es para **fines educativos**. Los extractos pertenecen al autor de la aplicación; no deben usarse para reproducir o redistribuir la aplicación propietaria.
