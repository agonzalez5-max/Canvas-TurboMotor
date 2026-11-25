# Análisis: motor de lienzo, barra de herramientas y funcionalidad

> Reconstrucción educativa desde IDA Pro (CLIP STUDIO PAINT · nombre interno `Planeswalker`).
> Complementa a [`REPORT.md`](REPORT.md) y [`ARQUITECTURA.md`](ARQUITECTURA.md).

## 1. El motor de lienzo (resumen)

Arquitectura **MVC + Command + Element-tree**:

| Capa | Clases clave | Responsabilidad |
|---|---|---|
| **Modelo** | `PWCanvasModel` → `PWUndoModel` → `PWModel` | estado del documento/capas, undo (200 pasos) |
| **Controlador** | `PWCanvasController` → `PWWorkController` → `PWController` | orquesta modelo↔vista |
| **Vista** | `PWCanvasOpenGLView` → `PWCanvasView` → `PWView` | render OpenGL del lienzo |
| **Elemento** | `PWElement` → `PWCanvas` / `PWCanvasNode` / `PWCanvasItem*` | árbol de objetos del documento |
| **Composición** | `PWLayer` + `PWLayerComp` + `PWLayerRender` + `PWComposite*` | capas y modos de mezcla |
| **Render** | `PW3DCOpenGLRenderer` + `PW3DCOpenGLRenderingManager` + `PW3DCOpenGLBufferManager` | batching GPU + buffers |

**Pipeline de dibujo**: entrada → captura (`PWBrushTrackingTool`) → trazo (`PWBrushToolStroke`) → estampa (`PWBrushDraw` + punta `PWBrushStyle` + dinámica + efectos) → composición → canvas → render GPU (paralelo).

## 2. La barra de herramientas

La barra es **una vista `PWView`** (no un widget aparte), compuesta de sub-vistas:

| Clase | Tamaño | Rol |
|---|---|---|
| `PWToolBar` | **744 B** (120 vfuncs, → `PWView`) | la barra; contiene una **lista de botones** (lista intrusiva en +704/+728) |
| `PWToolBarButton` | (→ `PWView`) | un botón de herramienta |
| `PWToolBarSeparator` | (→ `PWSeparator` → `PWView`) | separador |
| `PWToolBarRefreshInfo` | — | datos de refresco de la barra |
| `PWToolManager` | **840 B** (18 vfuncs, → `PWToolManagerBase`) | **gestor de herramientas**: lista de herramientas/variantes + dispatcher (+240) |
| `PWToolManagerMap` | — | mapa herramienta→definición |
| `PWToolVariant` | **112 B** | **variante** de herramienta (p. ej. pincel → lápiz/pluma/aerógrafo/acuarela) |
| `PWToolVariantManager` / `PWToolVariantNode` / `PWWrapToolVariant` | — | gestión/árbol de variantes |
| `PWToolIconManager` | 32 B | iconos de herramienta (lista) |
| `PWToolCursorSetting` | 64 B | **cursor** (forma + hotspot, constantes de máscara) |
| `PWToolOptionControl` | (→ `PWView`) | **panel de opciones** de la herramienta |
| `PWToolPreview` / `PWToolPreviewManager` | — | **previsualización** del pincel en tiempo real |
| `PWToolModifyKey` | — | teclas modificadoras (Shift/Alt/Ctrl) |
| `PWToolMaterialUtility` / `PWToolPatternInMaterial` | — | materiales/patrones de la herramienta |

**Patrón**: cada herramienta es una `PWToolOperation` (79 vfuncs = máquina de estados), creada por una `PWToolFactory` (docenas de subclases). El `PWToolManager` mantiene la lista, y cada herramienta tiene **variantes** (`PWToolVariant`), **icono**, **cursor**, **panel de opciones** y **preview**.

## 3. Funcionalidad (inventario de herramientas)

Reconstruido del conjunto de clases `PW*Tool` + `PW*ToolFactory`:

| Grupo | Herramientas | Factory |
|---|---|---|
| **Pincel** | `PWBrushTool`, `PWBrushTrackingTool`, `PWBrushTool3DHelper` | `PWBrushToolFactory` |
| **Relleno** | `PWFillTool`, `PWCloseFillTool`, `PWContourFillTool` | `PWFillToolFactory` |
| **Trazo/línea** | `PWLineTool`, `PWPolylineTool`, `PWStreamLineTool`, `PWConcentrateLineTool`, `PWLineWidthTool` | `PWShapeToolFactory` |
| **Puntos/spray** | `PWDotTool`, `PWDustTool`, `PWCopyStampTool` | `PWGeneralToolFactory` |
| **Selección** | `PWLassoTool`, `PWSelectAreaTool`, `PWSelectLayerTool`, `PWRubberBandDraw` | `PWGeneralToolFactory` |
| **Transformación** | `PWTransformTool`, `PWResizingTool`, `PWRotateTool`, `PWShiftingTool` | — |
| **Licuar** | `PWLiquifyTool` (+ `PWLiquifyToolStroke`, `PWLiquifyingPlot`) | `PWLiquifyToolFactory` |
| **Degradado** | `PWGradationTool` | `PWGeneralToolFactory` |
| **Texto** | `PWTextTool` | `PWTextToolFactory` |
| **Vector** | `PWVectorEditTool`, `PWVectorPointTool`, `PWVectorPinchTool`, `PWVectorRedrawTool`, `PWVectorResizeTool` | `PWVectorToolFactory` |
| **Regla** | `PWRulerTool`, `PWPerspectiveRulerTool`, `PWSymmetryRulerTool`, `PWSpecialRulerTool` | `PWRulerToolFactory` |
| **Formas/viñetas** | `PWSimpleRectTool`, `PWFixedShapeTool`, `PWBalloonTool`, `PWBalloonTailTool`, `PWComicFrameTool`, `PWCutFrameTool` | `PWComicToolFactory` / `PWShapeToolFactory` |
| **Navegación** | `PWHandTool`, `PWZoomTool`, `PWObjectTool`, `PWLayerMoveTool`, `PWLightTableTool`, `PWTimeLineEditTool` | `PWViewToolFactory` / `PWLayerToolFactory` |
| **Cuentagotas** | `PWSpuitTool` | `PWGeneralToolFactory` |

**Capacidades transversales** (de la familia `PWBrush*` y `PWFilter*`):
- **Pincel** con punta (`PWBrushStyle`), dinámica por presión/tilt/velocidad (`PWBrushParameterEffector` ×15), y efectos: dureza, desenfoque (máscaras círculo/elipse/rect), **acuarela** (`PWBrushWaterEdge`), rociado, patrón, promedio de color.
- **Capas** raster/vectorial, modos de mezcla (`PWComposite*`), máscaras, filtros por pasadas (`PWRasterFilterPass*`, `PWFilterGaussBlur`).
- **Render** GPU con batching y rasterizado paralelo (`PWBrushDrawUnit`).
- **Persistencia** `.clip` (chunks etiquetados, tolerante a versiones) y **undo** por comandos (`PWDoCommand`).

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
7. **Acuarela con difusión real** (flujo de agua entre celdas vecinas), no solo doble buffer; hoy `PWBrushWaterEdge` es borde + doble buffer.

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
16. **Grabación de macros/acciones** (replay de comandos `PWDoCommand`).

**Resumen**: el motor ya está bien arquitecturado (MVC + elementos + comandos + GPU). Lo que le falta para "potente" es, en orden de impacto: **(1) tileado + caché de capas** (rendimiento), **(2) pincel con espaciado/mezcla por curvatura y textura animada** (expresividad), **(3) color lineal + ICC** (calidad), y **(4) rasterizado en GPU + hilos** (escala).
