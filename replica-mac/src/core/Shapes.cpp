#include "Shapes.h"

#include <cmath>

void traceShape(StrokeEngine& engine, ShapeKind kind, float x0, float y0, float x1, float y1,
                float pressure) {
  switch (kind) {
    case ShapeKind::Line:
      engine.feedPoint(x0, y0, pressure);
      engine.feedPoint(x1, y1, pressure);
      return;
    case ShapeKind::Rectangle: {
      float l = std::min(x0, x1), r = std::max(x0, x1);
      float t = std::min(y0, y1), b = std::max(y0, y1);
      engine.feedPoint(l, t, pressure);
      engine.feedPoint(r, t, pressure);
      engine.feedPoint(r, b, pressure);
      engine.feedPoint(l, b, pressure);
      engine.feedPoint(l, t, pressure);
      return;
    }
    case ShapeKind::Ellipse: {
      float cx = (x0 + x1) * 0.5f, cy = (y0 + y1) * 0.5f;
      float rx = std::fabs(x1 - x0) * 0.5f, ry = std::fabs(y1 - y0) * 0.5f;
      constexpr int kSteps = 160;
      for (int i = 0; i <= kSteps; ++i) {
        float a = static_cast<float>(i) / kSteps * 6.2831853f;
        engine.feedPoint(cx + std::cos(a) * rx, cy + std::sin(a) * ry, pressure);
      }
      return;
    }
  }
}
