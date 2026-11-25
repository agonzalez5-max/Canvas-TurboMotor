// Shapes.h — geometría de herramientas de forma para el motor de trazo.
#pragma once

#include "StrokeEngine.h"

enum class ShapeKind { Line, Rectangle, Ellipse };

// Recorre el contorno (o relleno por espiral) de la forma. Requiere motor iniciado.
void traceShape(StrokeEngine& engine, ShapeKind kind, float x0, float y0, float x1, float y1,
                float pressure);
