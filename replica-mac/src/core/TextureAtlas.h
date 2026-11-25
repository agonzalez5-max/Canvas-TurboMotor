// TextureAtlas.h — grano de papel tileable y determinista.
// Vive en el núcleo, así que cualquier backend puede reemplazarlo por texturas importadas
// sin cambiar el motor. Se muestrea en coordenadas de documento.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "Brush.h"

class TextureAtlas {
 public:
  static constexpr int kSize = 256;
  static const TextureAtlas& shared();

  // Textura propia (ya en gris, 0..255, tileable o no). Se lleva a 256² por promedio.
  static bool setUser(std::vector<uint8_t> gray, int width, int height, std::string* error);
  static void clearUser();
  static bool hasUser();
  static const std::string& userPath();
  static void setUserPath(const std::string& path);

  // Grano en 0..1 (1 = papel lleno). Coordenadas envueltas a la baldosa.
  float paper(int x, int y) const {
    return grain_[static_cast<size_t>(wrap(y)) * kSize + wrap(x)] / 255.0f;
  }

  // Modulación de cobertura: `grain` 0 no toca, 1 deja pasar sólo el 15 % de los valles.
  float modulate(float coverage, int x, int y, float grain) const {
    if (grain <= 0.0f) return coverage;
    float t = 1.0f - 0.85f * grain * (1.0f - paper(x, y));
    return coverage * t;
  }

  // Copia para el render fuera del núcleo (256² gris).
  const std::vector<uint8_t>& gray() const { return grain_; }

 private:
  TextureAtlas();
  static int wrap(int v) { return static_cast<int>(static_cast<uint32_t>(v) & (kSize - 1)); }
  std::vector<uint8_t> grain_;
  std::vector<uint8_t> procedural_;
};
