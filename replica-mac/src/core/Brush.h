// Brush.h — parámetros de punta y dinámica (mapeo: PWBrushStyle, PWBrushParameterEffector).
// El perfil de la punta y la acumulación por trazo viven en TipProfile y StrokeBuffer.
#pragma once

#include <algorithm>
#include <array>
#include <initializer_list>
#include <utility>
#include <cmath>
#include <cstdint>

#include "Types.h"

enum class Blend { Normal, Multiply, Screen, Erase, Grayscale, Smudge };

// Forma de la punta. Las texturizadas usan ruido determinista por semilla.
enum class TipShape { Round, Square, Chalk, Spray };

// Curva por tramos para dinámica (x = entrada 0..1, y = salida 0..1).
class Curve {
 public:
  static constexpr int kPoints = 8;

  void reset() {
    count_ = 2;
    xs_[0] = 0.0f; ys_[0] = 0.0f;
    xs_[1] = 1.0f; ys_[1] = 1.0f;
  }
  bool active() const { return count_ >= 2; }
  int count() const { return count_; }
  float x(int i) const { return xs_[i]; }
  float y(int i) const { return ys_[i]; }

  void setPoint(int i, float x, float y) {
    if (i < 0 || i >= kPoints) return;
    for (int j = count_; j < i; ++j) {
      xs_[j] = static_cast<float>(j) / (kPoints - 1);
      ys_[j] = xs_[j];
    }
    xs_[i] = std::max(0.0f, std::min(1.0f, x));
    ys_[i] = std::max(0.0f, std::min(1.0f, y));
    if (i + 1 > count_) count_ = i + 1;
    sortPoints();
  }

  void set(std::initializer_list<std::pair<float, float>> points) {
    count_ = 0;
    for (const auto& p : points) setPoint(count_, p.first, p.second);
  }

  float eval(float t) const {
    if (count_ == 0) return std::max(0.0f, std::min(1.0f, t));
    t = std::max(0.0f, std::min(1.0f, t));
    if (t <= xs_[0]) return ys_[0];
    for (int i = 1; i < count_; ++i) {
      if (t <= xs_[i]) {
        float span = std::max(0.00001f, xs_[i] - xs_[i - 1]);
        float f = (t - xs_[i - 1]) / span;
        return ys_[i - 1] + (ys_[i] - ys_[i - 1]) * f;
      }
    }
    return ys_[count_ - 1];
  }

 private:
  void sortPoints() {
    for (int i = 1; i < count_; ++i) {
      float kx = xs_[i], ky = ys_[i];
      int j = i - 1;
      while (j >= 0 && xs_[j] > kx) {
        xs_[j + 1] = xs_[j];
        ys_[j + 1] = ys_[j];
        --j;
      }
      xs_[j + 1] = kx;
      ys_[j + 1] = ky;
    }
  }

  float xs_[kPoints]{};
  float ys_[kPoints]{};
  int count_ = 0;
};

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
  TipShape tip = TipShape::Round;
  float tipTexture = 0.0f;    // 0..1, rotura de la punta texturizada
  Curve pressureSize;         // si está activa sustituye a sizePressure
  Curve pressureOpacity;      // si está activa sustituye a opacityPressure
  Curve pressureFlow;         // multiplica el flujo por dab
  float velocitySize = 0.0f;  // 0..1, adelgaza al acelerar
  float velocitySpacing = 0.0f;  // 0..1, separa los dabs al acelerar
  float angleJitter = 0.0f;   // radianes de variación de ángulo
  float scatter = 0.0f;       // 0..1, dispersión relativa al radio
  bool buildup = false;       // la cobertura suma por dab en vez de tomar el máximo
  bool flowTime = false;      // sigue depositando mientras la punta está quieta
  float flowRate = 48.0f;     // dabs por segundo del flujo continuo
  float smudgePickup = 0.35f; // 0..1, cuánto pigmento arrastra el dedo
  float wetness = 0.0f;       // 0..1, difusión y reborde de acuarela
  float grain = 0.0f;         // 0..1, diente del papel (atlas de textura)
  float stabilizeHold = 0.0f; // 0..1, histéresis: resiste los micro-movimientos
  Color color{30, 90, 220, 255};
  Blend mode = Blend::Normal;

  float alphaFor(float pressure) const {
    float p = std::max(0.0f, std::min(1.0f, pressure));
    if (pressureOpacity.active()) return opacity * pressureOpacity.eval(p);
    return opacity * (1.0f - opacityPressure * (1.0f - p));
  }

  float radiusFor(float pressure) const {
    float p = std::max(0.0f, std::min(1.0f, pressure));
    float scale = pressureSize.active() ? pressureSize.eval(p)
                                        : 1.0f - sizePressure * (1.0f - p);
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

// Muestreo de punta en coordenadas normalizadas (u, v) ya rotadas y con redondez.
// `texture` rompe el borde en tiza y rociado; la semilla hace el patrón reproducible.
inline float tipSample(const TipProfile& tip, TipShape shape, float u, float v, float texture,
                       uint32_t seed) {
  float d = std::sqrt(u * u + v * v);
  float base = 0.0f;
  if (shape == TipShape::Square) {
    base = tip.alpha(std::max(std::abs(u), std::abs(v)));
  } else {
    base = tip.alpha(d);
  }
  if (base <= 0.0f) return 0.0f;
  if (shape != TipShape::Chalk && shape != TipShape::Spray) return base;

  int ix = static_cast<int>(u * 512.0f);
  int iy = static_cast<int>(v * 512.0f);
  uint32_t h = brushHash(seed ^ (static_cast<uint32_t>(ix) * 73856093U) ^
                         (static_cast<uint32_t>(iy) * 19349663U));
  float n = (h & 0xffff) / 65535.0f;
  if (shape == TipShape::Chalk) {
    // Poroso sólo hacia el borde: el centro queda sólido y la fibra es fina.
    float edge = std::max(0.0f, std::min(1.0f, (d - 0.55f) / 0.45f));
    if (n < texture * (0.20f + 0.80f * edge)) return 0.0f;
    return base * (0.82f + 0.18f * n);
  }
  // Rociado: grano disperso, más denso en el centro.
  float p = 0.18f * (1.0f - 0.6f * texture) * (1.0f - 0.55f * d);
  if (n > p) return 0.0f;
  return base;
}

