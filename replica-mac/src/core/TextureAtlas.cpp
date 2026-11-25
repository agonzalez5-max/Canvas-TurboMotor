#include "TextureAtlas.h"

#include <algorithm>
#include <cmath>

namespace {

float lattice(int x, int y, uint32_t seed) {
  uint32_t h = brushHash(seed ^ (static_cast<uint32_t>(x) * 0x9e3779b9U) ^
                         (static_cast<uint32_t>(y) * 0x85ebca6bU));
  return (h & 0xffff) / 65535.0f;
}

float smooth(float t) { return t * t * (3.0f - 2.0f * t); }

// Valor interpolado con envoltura: la baldosa se repite sin costuras.
float sample(int x, int y, int period, uint32_t seed) {
  int cell = TextureAtlas::kSize / period;
  int ix = x / cell, iy = y / cell;
  float fx = smooth((x % cell) / static_cast<float>(cell));
  float fy = smooth((y % cell) / static_cast<float>(cell));
  auto at = [&](int ax, int ay) {
    int wx = ((ax % period) + period) % period;
    int wy = ((ay % period) + period) % period;
    return lattice(wx, wy, seed);
  };
  float a = at(ix, iy), b = at(ix + 1, iy), c = at(ix, iy + 1), d = at(ix + 1, iy + 1);
  return (a + (b - a) * fx) + ((c + (d - c) * fx) - (a + (b - a) * fx)) * fy;
}

}  // namespace

TextureAtlas::TextureAtlas() {
  for (int y = 0; y < kSize; ++y) {
    for (int x = 0; x < kSize; ++x) {
      // Tres octavas: mancha de papel + fibra + diente fino.
      float v = sample(x, y, 8, 0x51ed270bU) * 0.55f + sample(x, y, 24, 0x2545f491U) * 0.30f +
                sample(x, y, 64, 0x9e3779b9U) * 0.15f;
      v = std::max(0.0f, std::min(1.0f, (v - 0.25f) / 0.7f));
      grain_[static_cast<size_t>(y) * kSize + x] = v;
    }
  }
}

const TextureAtlas& TextureAtlas::shared() {
  static const TextureAtlas atlas;
  return atlas;
}
