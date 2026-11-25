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
  float top = a + (b - a) * fx;
  float bottom = c + (d - c) * fx;
  return top + (bottom - top) * fy;
}

}  // namespace

TextureAtlas::TextureAtlas() {
  grain_.resize(static_cast<size_t>(kSize) * kSize);
  for (int y = 0; y < kSize; ++y) {
    for (int x = 0; x < kSize; ++x) {
      // Tres octavas: mancha de papel + fibra + diente fino.
      float v = sample(x, y, 8, 0x51ed270bU) * 0.55f + sample(x, y, 24, 0x2545f491U) * 0.30f +
                sample(x, y, 64, 0x9e3779b9U) * 0.15f;
      v = std::max(0.0f, std::min(1.0f, (v - 0.25f) / 0.7f));
      grain_[static_cast<size_t>(y) * kSize + x] = static_cast<uint8_t>(v * 255.0f);
    }
  }
  procedural_ = grain_;
}

namespace {
bool gHasUser = false;
std::string gUserPath;
}  // namespace

const TextureAtlas& TextureAtlas::shared() {
  static const TextureAtlas atlas;
  return atlas;
}

bool TextureAtlas::setUser(std::vector<uint8_t> gray, int width, int height, std::string* error) {
  if (width <= 0 || height <= 0 || gray.size() < static_cast<size_t>(width) * height) {
    if (error) *error = "imagen de textura vacía";
    return false;
  }
  // Remuestreo por caja a 256² y realce del contraste medio.
  std::vector<uint8_t> target(static_cast<size_t>(kSize) * kSize);
  for (int y = 0; y < kSize; ++y) {
    for (int x = 0; x < kSize; ++x) {
      int x0 = x * width / kSize, x1 = std::max(x0 + 1, (x + 1) * width / kSize);
      int y0 = y * height / kSize, y1 = std::max(y0 + 1, (y + 1) * height / kSize);
      uint32_t sum = 0, count = 0;
      for (int sy = y0; sy < y1 && sy < height; ++sy)
        for (int sx = x0; sx < x1 && sx < width; ++sx) {
          sum += gray[static_cast<size_t>(sy) * width + sx];
          ++count;
        }
      target[static_cast<size_t>(y) * kSize + x] =
          count ? static_cast<uint8_t>(sum / count) : 128;
    }
  }
  // Contraste: el papel importado suele venir plano.
  for (uint8_t& v : target) {
    int c = (static_cast<int>(v) - 128) * 3 / 2 + 128;
    v = static_cast<uint8_t>(std::max(0, std::min(255, c)));
  }
  const_cast<TextureAtlas&>(shared()).grain_ = std::move(target);
  gHasUser = true;
  if (error) error->clear();
  return true;
}

void TextureAtlas::clearUser() {
  const_cast<TextureAtlas&>(shared()).grain_ = shared().procedural_;
  gHasUser = false;
  gUserPath.clear();
}

bool TextureAtlas::hasUser() { return gHasUser; }
const std::string& TextureAtlas::userPath() { return gUserPath; }
void TextureAtlas::setUserPath(const std::string& path) { gUserPath = path; }
