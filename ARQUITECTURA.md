# Arquitectura del motor de lienzo — de inicio a fin

> Reconstrucción educativa desde IDA Pro (CLIP STUDIO PAINT, nombre interno `Planeswalker`).
> Se adjunta también el SVG estático [`arquitectura.svg`](arquitectura.svg).

## Diagrama de flujo (pipeline principal)

```mermaid
flowchart TD
    PERSIST[0 · PERSISTENCIA<br/>.clip ⇄ Odyssey ODC chunks<br/>PWDataStream / PWDocumentOpenDB]
    ENTRADA[1 · ENTRADA<br/>lápiz/ratón: posición, presión, tilt]
    CAPTURA[2 · CAPTURA<br/>PWBrushTrackingTool<br/>+ TrackingCollect + VelocityMeasure]
    TRAZO[3 · TRAZO<br/>PWBrushToolStroke<br/>contiene PWBrushDraw]
    PINCEL[4 · PINCEL<br/>PWBrushDraw + PWBrushStyle<br/>+ Effector ×15 + efectos]
    COMP[5 · COMPOSICIÓN<br/>PWBrushComposite + PWLayerRender<br/>+ modos de mezcla]
    CANVAS[6 · CANVAS<br/>PWCanvasModel / PWCanvasOpenGLView<br/>+ árbol PWCanvasItem]
    RENDER[7 · RENDER GPU<br/>PW3DCOpenGLRenderer (batching)<br/>+ PWBrushDrawUnit (hilos)]
    SALIDA[8 · SALIDA<br/>pantalla OpenGL/Metal]

    PERSIST --> CANVAS
    ENTRADA --> CAPTURA --> TRAZO --> PINCEL --> COMP --> CANVAS --> RENDER --> SALIDA
```

## Diagrama de clases (jerarquía clave)

```mermaid
classDiagram
    class PWElement {
        +kind, id
        +childrenList
    }
    class PWModel
    class PWUndoModel {
        +undoLimit = 200
    }
    class PWController
    class PWView
    class PWDoCommand
    class PWDoMultiCommand

    PWElement <|-- PWLayer
    PWElement <|-- PWCanvas
    PWElement <|-- PWCanvasItemBase
    PWElement <|-- PWBrushStyle
    PWElement <|-- PWVectorDraw
    PWModel <|-- PWUndoModel
    PWDoCommand <|-- PWDoMultiCommand
    PWDoCommand <|-- PWRasterLayerDoCommand

    PWVectorDraw <|-- PWBrushDraw
    PWVectorDraw <|-- PWLiquify

    PWModel <|-- PWCanvasModel
    PWController <|-- PWCanvasController
    PWView <|-- PWCanvasView
    PWCanvasView <|-- PWCanvasOpenGLView

    class PWToolOperation
    PWToolOperation <|-- PWBrushTool
    PWBrushTool <|-- PWBrushTrackingTool
```

## Componentes del pincel

```mermaid
flowchart LR
    STYLE[PWBrushStyle<br/>punta 1856 B]
    EFF[PWBrushParameterEffector ×15<br/>dinámica]
    HARD[PWBrushHardnessEffect]
    BLUR[PWBrushBlur + máscaras]
    WATER[PWBrushWaterEdge<br/>acuarela]
    SPRAY[PWBrushFixedSpray]
    PAT[PWBrushPatternImage]

    STYLE --> EFF
    STYLE --> HARD
    STYLE --> BLUR
    STYLE --> WATER
    STYLE --> SPRAY
    STYLE --> PAT
```

## Notas clave

- **MVC + Command + Element-tree + Factory + GPU batching + hilos** son los patrones que sostienen todo.
- La **acuarela** es una simulación de doble buffer compuesta vía `PWBrushComposite`.
- La **composición por capas** separa "mezcla" (`PWComposite*`, matrices de color) de "filtro" (`PWRasterFilterPass*`).
- La **serialización** es chunk/cell con `serialize_traits<T>` (etiquetas por campo), tolerante a versiones.
