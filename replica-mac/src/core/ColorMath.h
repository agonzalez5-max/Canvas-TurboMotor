// ColorMath.h — conversión sRGB↔lineal con tablas y mezcla "over" por modo.
// La composición interna es lineal; el almacenamiento y la pantalla son sRGB.
#pragma once

#include <cmath>
#include <cstdint>

#include "Types.h"

namespace colormath {

inline const float* srgbToLinearTable() {
  static const float* table = [] {
    auto* t = new float[256];
    for (int i = 0; i < 256; ++i) {
      float c = i / 255.0f;
      t[i] = c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f);
    }
    return t;
  }();
  return table;
}

inline const uint8_t* linearToSrgbTable() {
  static const uint8_t* table = [] {
    auto* t = new uint8_t[4096];
    for (int i = 0; i < 4096; ++i) {
      float c = i / 4095.0f;
      c = c <= 0.0031308f ? c * 12.92f : 1.055f * std::pow(c, 1.0f / 2.4f) - 0.055f;
      long v = std::lround(std::max(0.0f, std::min(1.0f, c)) * 255.0f);
      t[i] = static_cast<uint8_t>(v);
    }
    return t;
  }();
  return table;
}

inline float toLinear(uint8_t c) { return srgbToLinearTable()[c]; }

inline uint8_t toSrgb(float linear) {
  float c = linear <= 0.0f ? 0.0f : (linear >= 1.0f ? 1.0f : linear);
  return linearToSrgbTable()[static_cast<int>(c * 4095.0f)];
}

inline uint8_t lerp(uint8_t a, uint8_t b, float t) {
  t = t <= 0.0f ? 0.0f : (t >= 1.0f ? 1.0f : t);
  return static_cast<uint8_t>(a + (b - a) * t);
}

inline uint8_t toByte(float v) {
  long i = std::lround(v * 255.0f);
  return static_cast<uint8_t>(i < 0 ? 0 : (i > 255 ? 255 : i));
}

// Mezcla `src` por debajo de `dst` (relleno bajo un borde suave): sólo cubre la
// parte transparente del destino, de modo que el borde antialias se completa.
inline Color blendUnder(Color dst, Color src, float alpha) {
  float da = dst.a / 255.0f;
  if (da >= 0.999f || alpha <= 0.0f) return dst;
  float sa = alpha * (src.a / 255.0f) * (1.0f - da);
  float oa = da + sa;
  if (oa <= 0.0004f) return dst;
  float dr = toLinear(dst.r), dg = toLinear(dst.g), db = toLinear(dst.b);
  float sr = toLinear(src.r), sg = toLinear(src.g), sb = toLinear(src.b);
  auto mix = [&](float d, float s) { return toSrgb((d * da + s * sa) / oa); };
  return Color{mix(dr, sr), mix(dg, sg), mix(db, sb), toByte(oa)};
}

// Mezcla `src` sobre `dst` con alfa y modo. `alpha` ya incluye la cobertura.
inline Color blendOver(Color dst, Color src, float alpha, Blend mode) {
  float sa = alpha * (src.a / 255.0f);
  if (sa <= 0.0004f) return dst;

  float sr = toLinear(src.r), sg = toLinear(src.g), sb = toLinear(src.b);
  float dr = toLinear(dst.r), dg = toLinear(dst.g), db = toLinear(dst.b);

  switch (mode) {
    case Blend::Multiply:
      sr *= dr; sg *= dg; sb *= db; break;
    case Blend::Screen:
      sr = 1.0f - (1.0f - sr) * (1.0f - dr);
      sg = 1.0f - (1.0f - sg) * (1.0f - dg);
      sb = 1.0f - (1.0f - sb) * (1.0f - db); break;
    case Blend::Grayscale: {
      float g = 0.2126f * sr + 0.7152f * sg + 0.0722f * sb;
      sr = sg = sb = g; break;
    }
    case Blend::Erase: {
      float oa = (dst.a / 255.0f) * (1.0f - sa);
      return Color{dst.r, dst.g, dst.b, toByte(oa)};
    }
    case Blend::Normal:
    case Blend::Smudge:
      break;
  }

  float da = dst.a / 255.0f;
  float oa = sa + da * (1.0f - sa);
  if (oa <= 0.0f) return Color{};
  float w0 = sa / oa, w1 = da * (1.0f - sa) / oa;
  return Color{toSrgb(sr * w0 + dr * w1), toSrgb(sg * w0 + dg * w1),
               toSrgb(sb * w0 + db * w1), toByte(oa)};
}

}  // namespace colormath
