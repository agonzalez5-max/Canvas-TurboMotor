# Análisis: motor de lienzo, barra de herramientas y funcionalidad

> Reconstrucción educativa desde IDA Pro (aplicación de referencia · espacio de nombres `Motor`).
> Complementa a [`REPORT.md`](REPORT.md) y [`ARQUITECTURA.md`](ARQUITECTURA.md).

## 1. El motor de lienzo (resumen)

Arquitectura **MVC + Command + Element-tree**:

| Capa | Clases clave | Responsabilidad |
|---|---|---|
| **Modelo** | `CanvasModel` → `UndoModel` → `Model` | estado del documento/capas, undo (200 pasos) |
| **Controlador** | `CanvasController` → `WorkController` → `Controller` | orquesta modelo↔vista |
| **Vista** | `CanvasOpenGLView` → `CanvasView` → `View` | render OpenGL del lienzo |
| **Elemento** | `Element` → `Canvas` / `CanvasNode` / `CanvasItem*` | árbol de objetos del documento |
| **Composición** | `Layer` + `LayerComp` + `LayerRender` + `Composite*` | capas y modos de mezcla |
| **Render** | `3DCOpenGLRenderer` + `3DCOpenGLRenderingManager` + `3DCOpenGLBufferManager` | batching GPU + buffers |

**Pipeline de dibujo**: entrada → captura (`BrushTrackingTool`) → trazo (`BrushToolStroke`) → estampa (`BrushDraw` + punta `BrushStyle` + dinámica + efectos) → composición → canvas → render GPU (paralelo).

## 2. La barra de herramientas

La barra es **una vista `View`** (no un widget aparte), compuesta de sub-vistas:

| Clase | Tamaño | Rol |
|---|---|---|
| `ToolBar` | **744 B** (120 vfuncs, → `View`) | la barra; contiene una **lista de botones** (lista intrusiva en +704/+728) |
| `ToolBarButton` | (→ `View`) | un botón de herramienta |
| `ToolBarSeparator` | (→ `Separator` → `View`) | separador |
| `ToolBarRefreshInfo` | — | datos de refresco de la barra |
| `ToolManager` | **840 B** (18 vfuncs, → `ToolManagerBase`) | **gestor de herramientas**: lista de herramientas/variantes + dispatcher (+240) |
| `ToolManagerMap` | — | mapa herramienta→definición |
| `ToolVariant` | **112 B** | **variante** de herramienta (p. ej. pincel → lápiz/pluma/aerógrafo/acuarela) |
| `ToolVariantManager` / `ToolVariantNode` / `WrapToolVariant` | — | gestión/árbol de variantes |
| `ToolIconManager` | 32 B | iconos de herramienta (lista) |
| `ToolCursorSetting` | 64 B | **cursor** (forma + hotspot, constantes de máscara) |
| `ToolOptionControl` | (→ `View`) | **panel de opciones** de la herramienta |
| `ToolPreview` / `ToolPreviewManager` | — | **previsualización** del pincel en tiempo real |
| `ToolModifyKey` | — | teclas modificadoras (Shift/Alt/Ctrl) |
| `ToolMaterialUtility` / `ToolPatternInMaterial` | — | materiales/patrones de la herramienta |

**Patrón**: cada herramienta es una `ToolOperation` (79 vfuncs = máquina de estados), creada por una `ToolFactory` (docenas de subclases). El `ToolManager` mantiene la lista, y cada herramienta tiene **variantes** (`ToolVariant`), **icono**, **cursor**, **panel de opciones** y **preview**.

## 3. Funcionalidad (inventario de herramientas)

Reconstruido del conjunto de clases `PW*Tool` + `PW*ToolFactory`:

| Grupo | Herramientas | Factory |
|---|---|---|
| **Pincel** | `BrushTool`, `BrushTrackingTool`, `BrushTool3DHelper` | `BrushToolFactory` |
| **Relleno** | `FillTool`, `CloseFillTool`, `ContourFillTool` | `FillToolFactory` |
| **Trazo/línea** | `LineTool`, `PolylineTool`, `StreamLineTool`, `ConcentrateLineTool`, `LineWidthTool` | `ShapeToolFactory` |
| **Puntos/spray** | `DotTool`, `DustTool`, `CopyStampTool` | `GeneralToolFactory` |
| **Selección** | `LassoTool`, `SelectAreaTool`, `SelectLayerTool`, `RubberBandDraw` | `GeneralToolFactory` |
| **Transformación** | `TransformTool`, `ResizingTool`, `RotateTool`, `ShiftingTool` | — |
| **Licuar** | `LiquifyTool` (+ `LiquifyToolStroke`, `LiquifyingPlot`) | `LiquifyToolFactory` |
| **Degradado** | `GradationTool` | `GeneralToolFactory` |
| **Texto** | `TextTool` | `TextToolFactory` |
| **Vector** | `VectorEditTool`, `VectorPointTool`, `VectorPinchTool`, `VectorRedrawTool`, `VectorResizeTool` | `VectorToolFactory` |
| **Regla** | `RulerTool`, `PerspectiveRulerTool`, `SymmetryRulerTool`, `SpecialRulerTool` | `RulerToolFactory` |
| **Formas/viñetas** | `SimpleRectTool`, `FixedShapeTool`, `BalloonTool`, `BalloonTailTool`, `ComicFrameTool`, `CutFrameTool` | `ComicToolFactory` / `ShapeToolFactory` |
| **Navegación** | `HandTool`, `ZoomTool`, `ObjectTool`, `LayerMoveTool`, `LightTableTool`, `TimeLineEditTool` | `ViewToolFactory` / `LayerToolFactory` |
| **Cuentagotas** | `SpuitTool` | `GeneralToolFactory` |

**Capacidades transversales** (de la familia `Brush*` y `Filter*`):
- **Pincel** con punta (`BrushStyle`), dinámica por presión/tilt/velocidad (`BrushParameterEffector` ×15), y efectos: dureza, desenfoque (máscaras círculo/elipse/rect), **acuarela** (`BrushWaterEdge`), rociado, patrón, promedio de color.
- **Capas** raster/vectorial, modos de mezcla (`Composite*`), máscaras, filtros por pasadas (`RasterFilterPass*`, `FilterGaussBlur`).
- **Render** GPU con batching y rasterizado paralelo (`BrushDrawUnit`).
- **Persistencia** `.clip` (chunks etiquetados, tolerante a versiones) y **undo** por comandos (`DoCommand`).

## 4. Qué falta para continuar haciéndolo "potente"

Basado en lo observado (qué tiene y qué no se ve, o qué está solo esbozado), esta es la hoja de ruta para llevar un motor equivalente al siguiente nivel:

### Fase A — Robustez del núcleo (base sólida)
1. **Undo por franja/región** (no por estampa completa): los trazos grandes con miles de estampas saturan el histórico; el límite de 200 pasos es un paliativo.
2. **Tileado real del lienzo**: renderizar solo las baldosas visibles (hoy el render parece por malla/buffer completo).
3. **Mipmaps/LOD** para zoom lejano (evitar re-rasterizar todo en zoom-out).

### Fase B — Pincel más expresivo
4. **Espaciado adaptativo por curvatura** (no solo por velocidad): más estampas en curvas cerradas para evitar "rosarios".
5. **Mezcla por presión/tilt con histéresis**: evitar saltos bruscos de tamaño/opacidad al temblar la mano.
6. **Textura con rotación/acumulación por trazo** (scroll de la textura del pincel), no estampa fija.
7. **Acuarela con difusión real** (flujo de agua entre celdas vecinas), no solo doble buffer; hoy `BrushWaterEdge` es borde + doble buffer.

### Fase C — Composición y color
8. **Gestión de color completa** (perfiles ICC, wide-gamut, CMYK): no se ve explícitamente en las clases reconstruidas.
9. **Modos de mezcla en espacio lineal** (composición en float, no en 8 bits), para evitar banding.
10. **Capas de ajuste no destructivas** y **máscaras vectoriales** combinables.

### Fase D — Rendimiento
11. **Persistencia del batching GPU por capa** (cachear capas ya rasterizadas como texturas).
12. **Rasterizado en GPU** (compute/vertex), no solo CPU multi-hilo con volcado a GL.
13. **Memoria**: compresión de buffers offscreen y de la base `.clip` en memoria.

### Fase E — UX / herramientas
14. **Preview del pincel en GPU** (hoy el preview pasa por el mismo pipeline de dibujo).
15. **Variantes de herramienta data-driven** (que se carguen de configuración, no hardcodeadas por factory).
16. **Grabación de macros/acciones** (replay de comandos `DoCommand`).

**Resumen**: el motor ya está bien arquitecturado (MVC + elementos + comandos + GPU). Lo que le falta para "potente" es, en orden de impacto: **(1) tileado + caché de capas** (rendimiento), **(2) pincel con espaciado/mezcla por curvatura y textura animada** (expresividad), **(3) color lineal + ICC** (calidad), y **(4) rasterizado en GPU + hilos** (escala).
