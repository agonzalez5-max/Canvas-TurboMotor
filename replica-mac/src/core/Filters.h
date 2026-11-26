// Filters.h — filtros de píxel sobre una región y una máscara de recorte.
// Todos trabajan en alfa recto y sólo dentro de la región; el recorte mezcla el
// resultado por alfa para no endurecer el borde de la selección.
#pragma once

#include <cstdint>

#include "TileCanvas.h"
#include "Types.h"

enum class FilterKind {
  Blur,
  Sharpen,
  Noise,
  Threshold,
  Levels,
  HueSaturation,
  Sepia,
  Pixelate,
};

struct FilterParams {
  float a = 0.0f;   // radio / intensidad / nivel negro / tono / tamaño de bloque
  float b = 0.0f;   // nivel blanco / saturación
  float c = 1.0f;   // gamma / luminosidad
  uint32_t seed = 1;
};

// Aplica el filtro a `region` del lienzo. Devuelve los píxeles tocados.
RectI applyFilter(TileCanvas& canvas, RectI region, FilterKind kind, const FilterParams& p,
                  const TileCanvas* clip = nullptr);
