# Mapa de equivalencias: extracto → código propio

Correspondencia entre cada subsistema leído y su equivalente en la reescritura propia.
**Nota**: la app propia usa Web (HTML5 Canvas + JS) porque es la única vía para entregar una **interfaz completa e interactiva** sin toolkits externos. La lógica es idéntica en concepto; solo cambia el soporte gráfico (Canvas/WebGL en vez de OpenGL/Metal).

| # | Subsistema (clases) | Qué hace | Reescritura propia (módulo) |
|---|---|---|---|
| 1 | `Canvas` / `CanvasModel` / `CanvasView` | lienzo MVC | `TiledCanvas` + `Document` (modelo) + vista |
| 2 | `Element` (árbol) | árbol de objetos | `Document.layers[]` (árbol de capas) |
| 3 | `Layer` / `LayerComp` / `LayerRender` | capas + composición | `Layer` (opacidad, modo de mezcla, canvas offscreen) |
| 4 | `Composite*` / `CompositeGray` | modos de mezcla (matrices) | `Blend` (normal/multiply/screen/overlay/grayscale) |
| 5 | `BrushStyle` (punta 1856 B) | punta: forma/dureza/opacidad | `Brush` (radio, dureza, opacidad, espaciado, color) |
| 6 | `BrushDraw` (estampa) | estampa "dab" | `stamp()` con perfil de dureza (núcleo + caída suave) |
| 7 | `BrushPlot` / `BrushToolStroke` | colocar estampas con espaciado | `Stroke.render()` (espaciado adaptativo, acumula distancia) |
| 8 | `BrushParameterEffector` (×15) | dinámica presión/velocidad→valor | `Dynamics` (tamaño/opacidad por presión, espaciado por velocidad) |
| 9 | `BrushVelocityMeasure` | velocidad del trazo | cálculo de velocidad entre puntos |
| 10 | `BrushTrackingTool` / `BrushTrackingCollect` | captura del trazo | `BrushTool.onMove()` (acumula puntos, suavizado) |
| 11 | `BrushHardnessEffect` | dureza | `tipAlpha()` (perfil) |
| 12 | `BrushBlur` + máscaras | desenfoque de punta | dureza baja = caída suave (mismo efecto) |
| 13 | `BrushWaterEdge` / `BrushSmoothWaterEdge` | acuarela (doble buffer) | `WatercolorTool` (overlay húmedo + borde oscuro) |
| 14 | `BrushFixedSpray` | rociado | `SprayTool` (estampas aleatorias) |
| 15 | `BrushColorAverage` | promedio de color | suavizado de color en acuarela |
| 16 | `Filter*` (48) | filtros | `Filter` (gaussiano, escala de grises, invertir, umbral, sepia, pixelado) |
| 17 | `ColorManagement` (LUT/CMYK) | gestión de color | espacio de color RGBA + convertidor HSV (simplificado) |
| 18 | `DoCommand` / `UndoModel` (límite 200) | undo por comando | `UndoStack` (snapshot de región, límite 200) |
| 19 | `ToolOperation` / `ToolFactory` | herramientas (estado) | `Tool` (base) + factory `createTool(type)` |
| 20 | `ToolManager` / `ToolVariant` | gestor de herramientas | `ToolManager` + variantes (pincel/lápiz/aerógrafo) |
| 21 | `ToolBar` / `ToolBarButton` | barra de herramientas | toolbar HTML (botones) |
| 22 | `ToolOptionControl` / `ToolCursorSetting` / `ToolPreview` | panel de opciones + cursor + preview | panel lateral + cursor circular + preview del pincel |
| 23 | `DataStream` / `DocumentOpenDB` (`.clip`) | serialización | `Serializer` (guardar/cargar JSON del proyecto) + export PNG |
| 24 | `BrushDrawUnit` (hilos) | render paralelo | (web: single-thread; documentado como extensión futura a Web Workers) |
| 25 | `3DCOpenGLRenderer` (batching) | batching GPU | composición de capas en canvas (el navegador bachea) |

## Qué incluirá la aplicación (completa)

**Barra de herramientas**: pincel, lápiz, aerógrafo, borrador, relleno, acuarela, rociado, línea; undo/redo, limpiar, guardar/cargar, exportar PNG, zoom +/−, reset zoom.

**Panel de opciones**: tamaño, dureza, opacidad, espaciado, presión (dinámica), color (picker + hex), modo de mezcla.

**Panel de capas**: añadir/quitar/subir/bajar, visibilidad, opacidad y modo de mezcla por capa.

**Menú de filtros**: desenfoque gaussiano, escala de grises, invertir, umbral, sepia, pixelado.

**Lienzo**: por capas (offscreen), zoom y paneo, preview del cursor/pincel, acuarela con borde húmedo.

**Persistencia**: guardar/cargar proyecto (JSON) y exportar PNG.

## Orden de construcción

1. Motor (Canvas/Layer/Blend/Brush/Dynamics/Stroke/Filter/Undo/Serializer).
2. Herramientas (Tool base + Brush/Eraser/Fill/Watercolor/Spray/Line + factory).
3. UI (toolbar, paneles, capas, filtros, zoom, preview).
4. Verificación (sintaxis JS + smoke test + render a PNG).
