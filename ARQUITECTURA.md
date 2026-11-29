# Arquitectura del motor de lienzo — de inicio a fin

> Reconstrucción educativa desde IDA Pro (aplicación de referencia, espacio de nombres `Motor`).
> Se adjunta también el SVG estático [`arquitectura.svg`](arquitectura.svg).

## Diagrama de flujo (pipeline principal)

```mermaid
flowchart TD
    PERSIST[0 · PERSISTENCIA<br/>.clip ⇄ Serializacion C chunks<br/>DataStream / DocumentOpenDB]
    ENTRADA[1 · ENTRADA<br/>lápiz/ratón: posición, presión, tilt]
    CAPTURA[2 · CAPTURA<br/>BrushTrackingTool<br/>+ TrackingCollect + VelocityMeasure]
    TRAZO[3 · TRAZO<br/>BrushToolStroke<br/>contiene BrushDraw]
    PINCEL[4 · PINCEL<br/>BrushDraw + BrushStyle<br/>+ Effector ×15 + efectos]
    COMP[5 · COMPOSICIÓN<br/>BrushComposite + LayerRender<br/>+ modos de mezcla]
    CANVAS[6 · CANVAS<br/>CanvasModel / CanvasOpenGLView<br/>+ árbol CanvasItem]
    RENDER[7 · RENDER GPU<br/>3DCOpenGLRenderer (batching)<br/>+ BrushDrawUnit (hilos)]
    SALIDA[8 · SALIDA<br/>pantalla OpenGL/Metal]

    PERSIST --> CANVAS
    ENTRADA --> CAPTURA --> TRAZO --> PINCEL --> COMP --> CANVAS --> RENDER --> SALIDA
```

## Diagrama de clases (jerarquía clave)

```mermaid
classDiagram
    class Element {
        +kind, id
        +childrenList
    }
    class Model
    class UndoModel {
        +undoLimit = 200
    }
    class Controller
    class View
    class DoCommand
    class DoMultiCommand

    Element <|-- Layer
    Element <|-- Canvas
    Element <|-- CanvasItemBase
    Element <|-- BrushStyle
    Element <|-- VectorDraw
    Model <|-- UndoModel
    DoCommand <|-- DoMultiCommand
    DoCommand <|-- RasterLayerDoCommand

    VectorDraw <|-- BrushDraw
    VectorDraw <|-- Liquify

    Model <|-- CanvasModel
    Controller <|-- CanvasController
    View <|-- CanvasView
    CanvasView <|-- CanvasOpenGLView

    class ToolOperation
    ToolOperation <|-- BrushTool
    BrushTool <|-- BrushTrackingTool
```

## Componentes del pincel

```mermaid
flowchart LR
    STYLE[BrushStyle<br/>punta 1856 B]
    EFF[BrushParameterEffector ×15<br/>dinámica]
    HARD[BrushHardnessEffect]
    BLUR[BrushBlur + máscaras]
    WATER[BrushWaterEdge<br/>acuarela]
    SPRAY[BrushFixedSpray]
    PAT[BrushPatternImage]

    STYLE --> EFF
    STYLE --> HARD
    STYLE --> BLUR
    STYLE --> WATER
    STYLE --> SPRAY
    STYLE --> PAT
```

## Notas clave

- **MVC + Command + Element-tree + Factory + GPU batching + hilos** son los patrones que sostienen todo.
- La **acuarela** es una simulación de doble buffer compuesta vía `BrushComposite`.
- La **composición por capas** separa "mezcla" (`Composite*`, matrices de color) de "filtro" (`RasterFilterPass*`).
- La **serialización** es chunk/cell con `serialize_traits<T>` (etiquetas por campo), tolerante a versiones.
