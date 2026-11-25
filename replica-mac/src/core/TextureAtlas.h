// TextureAtlas.h — grano de papel tileable y determinista.
// Vive en el núcleo, así que cualquier backend puede reemplazarlo por texturas importadas
// sin cambiar el motor. Se muestrea en coordenadas de documento.
#pragma once

#include <cstdint>

#include "Brush.h"

class TextureAtlas {
 public:
  static constexpr int kSize = 256;
  static const TextureAtlas& shared();

  // Grano en 0..1 (1 = papel lleno). Coordenadas envueltas a la baldosa.
  float paper(int x, int y) const {
    return grain_[static_cast<size_t>(wrap(y)) * kSize + wrap(x)];
  }

  // Modulación de cobertura: `grain` 0 no toca, 1 deja pasar sólo el 15 % de los valles.
  float modulate(float coverage, int x, int y, float grain) const {
    if (grain <= 0.0f) return coverage;
    float t = 1.0f - 0.85f * grain * (1.0f - paper(x, y));
    return coverage * t;
  }

 private:
  TextureAtlas();
  static int wrap(int v) { return static_cast<int>(static_cast<uint32_t>(v) & (kSize - 1)); }
  float grain_[static_cast<size_t>(kSize) * kSize]{};
};

// Cada preset usa una semilla de grano distinta para que el papel no se repita igual.
inline float paperGrain(const TextureAtlas& atlas, int x, int y, int offsetX, int offsetY) {
  return atlas.paper(x + offsetX, y + offsetY);
}
