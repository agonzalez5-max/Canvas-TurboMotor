// Brush.h — parámetros de punta y dinámica (mapeo: PWBrushStyle, PWBrushParameterEffector).
// El perfil de la punta y la acumulación por trazo viven en TipProfile y StrokeBuffer.
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

#include "Types.h"

enum class Blend { Normal, Multiply, Screen, Erase, Grayscale };

// Perfil radial de cobertura precalculado (1D) con antialiasing por tabla.
class TipProfile {
 public:
  static constexpr int kSamples = 1024;

  void build(float hardness) {
    hardness_ = std::max(0.0f, std::min(0.995f, hardness));
    for (int i = 0; i < kSamples; ++i) {
      float d = static_cast<float>(i) / (kSamples - 1);
      samples_[i] = edge(d);
    }
  }

  // d = distancia normalizada 0 (centro) … 1 (borde).
  float alpha(float d) const {
    if (d <= 0.0f) return 1.0f;
    if (d >= 1.0f) return 0.0f;
    float pos = d * (kSamples - 1);
    int i = static_cast<int>(pos);
    float f = pos - i;
    return samples_[i] + (samples_[i + 1] - samples_[i]) * f;
  }

  float hardness() const { return hardness_; }

 private:
  float edge(float d) const {
    if (d <= hardness_) return 1.0f;
    float t = (d - hardness_) / std::max(0.0001f, 1.0f - hardness_);
    return 1.0f - t * t * (3.0f - 2.0f * t);
  }

  std::array<float, kSamples> samples_{};
  float hardness_ = 0.5f;
};

struct Brush {
  float radius = 18.0f;       // px de lienzo (radio)
  float minRadius = 0.5f;     // suelo al reducir por presión
  float hardness = 0.55f;
  float opacity = 1.0f;       // opacidad objetivo del trazo completo
  float flow = 1.0f;          // reservado: multiplica la cobertura por dab
  float spacing = 0.10f;      // fracción del diámetro entre dabs
  float smoothing = 0.35f;    // 0 = crudo, 0.95 = estabilizador fuerte
  float sizePressure = 0.6f;
  float opacityPressure = 0.5f;
  float angle = 0.0f;         // radianes
  bool angleFollowsDirection = false;
  float roundness = 1.0f;     // 1 = circular, <1 = elipse
  float tiltSize = 0.0f;      // 0..1, aplasta según inclinación de tableta
  float jitter = 0.0f;        // 0..1, dispersión relativa al radio
  float taperIn = 0.0f;       // px de rampa de entrada
  float taperOut = 0.0f;      // px de rampa de salida
  Color color{30, 90, 220, 255};
  Blend mode = Blend::Normal;

  float alphaFor(float pressure) const {
    float p = std::max(0.0f, std::min(1.0f, pressure));
    return opacity * (1.0f - opacityPressure * (1.0f - p));
  }

  float radiusFor(float pressure) const {
    float p = std::max(0.0f, std::min(1.0f, pressure));
    float scale = 1.0f - sizePressure * (1.0f - p);
    return std::max(minRadius, radius * scale);
  }

  float spacingPx(float dabRadius) const {
    return std::max(0.35f, dabRadius * 2.0f * std::max(0.02f, spacing));
  }

  // Perfil analítico (sólo para la ruta directa de `stamp`); el motor usa TipProfile.
  float tipAlpha(float d) const {
    if (d >= 1.0f) return 0.0f;
    if (d <= hardness) return 1.0f;
    float t = (d - hardness) / std::max(0.0001f, 1.0f - hardness);
    return 1.0f - t * t * (3.0f - 2.0f * t);
  }
};

// Hash determinista para jitter (sin estado global ni <random>).
inline uint32_t brushHash(uint32_t x) {
  x ^= x >> 16;
  x *= 0x7feb352dU;
  x ^= x >> 15;
  x *= 0x846ca68bU;
  x ^= x >> 16;
  return x;
}
