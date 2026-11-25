// Brush.h — parámetros de la punta y de la dinámica (mapeo: PWBrushStyle,
// PWBrushParameterEffector; la dinámica se aplica en el controlador).
#pragma once

#include "Types.h"

enum class Blend { Normal, Multiply, Screen, Erase, Grayscale };

struct Brush {
  float radius = 18.0f;     // px de lienzo
  float hardness = 0.55f;   // 0 = borde totalmente suave, 1 = duro
  float opacity = 1.0f;
  float flow = 1.0f;
  float spacing = 0.25f;    // fracción del diámetro entre estampas
  float sizePressure = 0.6f;
  float opacityPressure = 0.5f;
  Color color{30, 90, 220, 255};
  Blend mode = Blend::Normal;

  float tipAlpha(float d) const {
    if (d >= 1.0f) return 0.0f;
    if (d <= hardness) return 1.0f;
    float t = (d - hardness) / (1.0f - hardness);
    return 1.0f - t * t * (3.0f - 2.0f * t);
  }
};
