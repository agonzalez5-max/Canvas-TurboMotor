// Transform.h — transformaciones afines de una región de píxeles.
// La región se extrae, se limpia y se vuelve a estampar transformada; el
// llamador elige la región que cubre origen y destino para el undo.
#pragma once

#include "TileCanvas.h"
#include "Types.h"

enum class TransformKind { Move, Scale, Rotate, FlipH, FlipV };

// Devuelve el rectángulo destino ocupado. `a`/`b`: desplazamiento, escala o grados.
RectI transformRegion(TileCanvas& canvas, RectI region, TransformKind kind, float a, float b);

// Bounds destino sin aplicar nada (para calcular la región de undo y el recorte).
RectI transformBounds(RectI region, TransformKind kind, float a, float b);
