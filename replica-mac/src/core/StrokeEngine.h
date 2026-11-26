// StrokeEngine.h — convierte muestras de entrada en dabs con dinámica.
// Estabilizador, espaciado por longitud de arco, presión, inclinación, jitter y remate.
#pragma once

#include <cstdint>
#include <vector>

#include "Brush.h"
#include "StrokeBuffer.h"
#include "TileCanvas.h"
#include "input/StrokeSample.h"

class StrokeEngine {
 public:
  struct Dab {
    float x, y, radius, alpha, angle, roundness;
    uint32_t seed;
  };

  void begin(TileCanvas& canvas, Brush brush, uint32_t seed,
             const TileCanvas* clip = nullptr);
  // Añade una muestra; escribe sólo la cobertura, no el lienzo.
  void feed(const StrokeSample& sample);
  // Muestra sin estabilizador (formas y líneas rectas).
  void feedPoint(float x, float y, float pressure = 1.0f);
  // Flujo continuo (aerógrafo): deposita mientras la punta no se mueve.
  void idle(TileCanvas& canvas, float dtSeconds);
  // Aplica lo pendiente al lienzo y a undo.
  void flush(TileCanvas& canvas);
  // Cierra el trazo con remate de salida y vuelca.
  void end(TileCanvas& canvas);
  // Cancela y deja el lienzo como estaba.
  void cancel(TileCanvas& canvas);

  bool active() const { return active_; }
  bool dirty() const { return dirty_; }
  const Brush& brush() const { return brush_; }

 private:
  void emit(float x, float y, float pressure, float tiltX, float tiltY, float distance, float speed);
  float direction_ = 0.0f;
  void rebuild(TileCanvas& canvas);

  StrokeBuffer buffer_;
  TipProfile tip_;
  Brush brush_;
  std::vector<Dab> dabs_;
  std::vector<float> arc_;
  float smoothX_ = 0, smoothY_ = 0;
  float rawX_ = 0, rawY_ = 0;
  float smoothPressure_ = 1.0f;
  float residual_ = 0;
  float totalLength_ = 0;
  float smoothSpeed_ = 0.0f;
  float idleAcc_ = 0.0f;
  float lastTiltX_ = 0.0f, lastTiltY_ = 0.0f;
  uint64_t lastTimeNs_ = 0;
  uint32_t seed_ = 0;
  uint32_t index_ = 0;
  bool active_ = false;
  bool dirty_ = false;
  bool started_ = false;
};
