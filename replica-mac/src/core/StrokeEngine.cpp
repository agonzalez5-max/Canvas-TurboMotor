#include "StrokeEngine.h"

#include <algorithm>
#include <cmath>

void StrokeEngine::begin(TileCanvas& canvas, Brush brush, uint32_t seed,
                         const TileCanvas* clip) {
  brush_ = brush;
  brush_.radius = std::max(0.2f, brush_.radius);
  tip_.build(brush_.hardness);
  buffer_.begin(canvas);
  buffer_.setClip(clip);
  if (brush_.mode == Blend::Smudge) buffer_.seed(brush_.color);
  dabs_.clear();
  arc_.clear();
  residual_ = 0;
  totalLength_ = 0;
  seed_ = seed ? seed : 1;
  index_ = 0;
  active_ = true;
  dirty_ = false;
  started_ = false;
  smoothSpeed_ = 0.0f;
  idleAcc_ = 0.0f;
  lastTiltX_ = lastTiltY_ = 0.0f;
  lastTimeNs_ = 0;
}

void StrokeEngine::emit(float x, float y, float pressure, float tiltX, float tiltY, float distance,
                        float speed) {
  float v = std::min(1.0f, std::max(0.0f, speed / 2000.0f));
  float radius = brush_.radiusFor(pressure) * (1.0f - brush_.velocitySize * v);
  float flowScale = brush_.pressureFlow.active() ? brush_.pressureFlow.eval(pressure) : 1.0f;
  float alpha = brush_.alphaFor(pressure) * std::max(0.02f, brush_.flow) * flowScale;
  if (alpha <= 0.0005f || radius <= 0.05f) return;

  float angle = brush_.angle + (brush_.angleFollowsDirection ? direction_ : 0.0f);
  float roundness = brush_.roundness;
  if (brush_.tiltSize > 0.0f) {
    float mag = std::min(1.0f, std::sqrt(tiltX * tiltX + tiltY * tiltY));
    if (mag > 0.001f) {
      angle += std::atan2(tiltY, tiltX);
      roundness *= 1.0f - brush_.tiltSize * mag * 0.75f;
    }
  }

  uint32_t h = brushHash(seed_ ^ (index_ * 0x9e3779b9U) ^ 0x51ed270bU);
  float scatter = std::max(brush_.jitter, brush_.scatter);
  if (scatter > 0.0f) {
    float ox = ((h & 0xffff) / 65535.0f - 0.5f) * scatter * radius * 2.0f;
    float oy = (((h >> 16) & 0xffff) / 65535.0f - 0.5f) * scatter * radius * 2.0f;
    x += ox;
    y += oy;
  }
  if (brush_.angleJitter > 0.0f) {
    float j = (((h >> 8) & 0xffff) / 65535.0f - 0.5f) * 2.0f * brush_.angleJitter;
    angle += j;
  }

  float taper = 1.0f;
  if (brush_.taperIn > 0.0f) taper = std::min(taper, std::max(0.05f, totalLength_ / brush_.taperIn));

  float taperRadius = 0.2f + 0.8f * taper;
  uint32_t dabSeed = h;
  dabs_.push_back(Dab{x, y, radius, alpha, angle, roundness, dabSeed});
  arc_.push_back(totalLength_);
  buffer_.dab(tip_, brush_, x, y, radius * taperRadius, roundness, angle,
              alpha * std::max(0.02f, taper), dabSeed);
  ++index_;
  totalLength_ += distance;
  dirty_ = true;
}

void StrokeEngine::feed(const StrokeSample& sample) {
  if (!active_) return;

  if (!started_) {
    started_ = true;
    smoothX_ = rawX_ = sample.x;
    smoothY_ = rawY_ = sample.y;
    smoothPressure_ = sample.pressure;
    emit(sample.x, sample.y, sample.pressure, sample.tiltX, sample.tiltY, 0.0f, 0.0f);
    return;
  }

  float k = std::max(0.06f, 1.0f - brush_.smoothing * 0.92f);
  // Histéresis: dentro de la banda el punto apenas avanza, así el pulso no vibra.
  float rawDx = sample.x - rawX_, rawDy = sample.y - rawY_;
  float rawDist = std::sqrt(rawDx * rawDx + rawDy * rawDy);
  float band = 0.6f + brush_.stabilizeHold * 9.0f;
  if (brush_.stabilizeHold > 0.0f && rawDist < band) k *= 0.10f + 0.25f * (1.0f - brush_.stabilizeHold);
  rawX_ = sample.x;
  rawY_ = sample.y;
  float px = smoothX_, py = smoothY_;
  smoothX_ += (sample.x - smoothX_) * k;
  smoothY_ += (sample.y - smoothY_) * k;
  smoothPressure_ += (sample.pressure - smoothPressure_) * 0.35f;
  smoothPressure_ = std::max(0.0f, std::min(1.0f, smoothPressure_));

  float dx = smoothX_ - px, dy = smoothY_ - py;
  float dist = std::sqrt(dx * dx + dy * dy);
  if (dist <= 0.0f) return;
  direction_ = std::atan2(dy, dx);
  lastTiltX_ = sample.tiltX;
  lastTiltY_ = sample.tiltY;

  uint64_t now = sample.timeNs ? sample.timeNs : lastTimeNs_ + 8333333ull;
  double dt = lastTimeNs_ && now > lastTimeNs_ ? (now - lastTimeNs_) / 1e9 : 1.0 / 120.0;
  lastTimeNs_ = now;
  dt = std::max(0.002, std::min(0.05, dt));
  smoothSpeed_ += (dist / static_cast<float>(dt) - smoothSpeed_) * 0.25f;

  residual_ += dist;

  float speedScale = 1.0f + brush_.velocitySpacing * std::min(1.0f, smoothSpeed_ / 2000.0f);
  float spacing = brush_.spacingPx(brush_.radiusFor(smoothPressure_) *
                                   std::max(0.25f, brush_.roundness)) * speedScale;
  int guard = 0;
  while (residual_ >= spacing && guard++ < 4096) {
    residual_ -= spacing;
    float t = 1.0f - residual_ / std::max(dist, 0.0001f);
    // El remanente puede venir de tramos anteriores; se coloca en el tramo actual.
    t = std::max(0.0f, std::min(1.0f, t));
    float x = px + dx * t, y = py + dy * t;
    emit(x, y, smoothPressure_, sample.tiltX, sample.tiltY, spacing, smoothSpeed_);
  }
  if (residual_ > spacing * 4.0f) residual_ = std::fmod(residual_, spacing);
}

void StrokeEngine::feedPoint(float x, float y, float pressure) {
  if (!active_) return;
  if (!started_) {
    started_ = true;
    smoothX_ = x;
    smoothY_ = y;
    emit(x, y, pressure, 0.0f, 0.0f, 0.0f, 0.0f);
    return;
  }
  float dx = x - smoothX_, dy = y - smoothY_;
  float dist = std::sqrt(dx * dx + dy * dy);
  smoothX_ = x;
  smoothY_ = y;
  if (dist <= 0.0f) return;
  direction_ = std::atan2(dy, dx);
  residual_ += dist;
  float spacing = brush_.spacingPx(brush_.radiusFor(pressure) *
                                   std::max(0.25f, brush_.roundness));
  int guard = 0;
  while (residual_ >= spacing && guard++ < 8192) {
    residual_ -= spacing;
    float t = 1.0f - residual_ / dist;
    t = std::max(0.0f, std::min(1.0f, t));
    emit(smoothX_ - dx * (1.0f - t), smoothY_ - dy * (1.0f - t), pressure, 0.0f, 0.0f, spacing,
         0.0f);
  }
  if (residual_ > 0.0f) {
    emit(x, y, pressure, 0.0f, 0.0f, residual_, 0.0f);
    residual_ = 0.0f;
  }
}

void StrokeEngine::idle(TileCanvas& canvas, float dtSeconds) {
  (void)canvas;
  if (!active_ || !brush_.flowTime) return;
  float rate = std::max(4.0f, brush_.flowRate);
  idleAcc_ += std::min(0.1f, std::max(0.0f, dtSeconds));
  int guard = 0;
  while (idleAcc_ >= 1.0f / rate && guard++ < 16) {
    idleAcc_ -= 1.0f / rate;
    emit(smoothX_, smoothY_, smoothPressure_, lastTiltX_, lastTiltY_, 0.0f, 0.0f);
  }
}

void StrokeEngine::flush(TileCanvas& canvas) {
  if (!active_ || !dirty_) return;
  buffer_.flush(canvas, brush_);
  dirty_ = false;
}

void StrokeEngine::rebuild(TileCanvas& canvas) {
  buffer_.restore(canvas);
  for (size_t i = 0; i < dabs_.size(); ++i) {
    const Dab& d = dabs_[i];
    float taper = 1.0f;
    if (brush_.taperIn > 0.0f) taper = std::min(taper, arc_[i] / brush_.taperIn);
    if (brush_.taperOut > 0.0f) taper = std::min(taper, (totalLength_ - arc_[i]) / brush_.taperOut);
    buffer_.dab(tip_, brush_, d.x, d.y, d.radius * (0.2f + 0.8f * taper), d.roundness,
                d.angle, d.alpha * std::max(0.02f, taper), d.seed);
  }
}

void StrokeEngine::end(TileCanvas& canvas) {
  if (!active_) return;
  if (brush_.taperOut > 0.0f && dabs_.size() > 1) {
    rebuild(canvas);
    dirty_ = true;
  }
  buffer_.finish(canvas, brush_);
  active_ = false;
  dirty_ = true;
}

void StrokeEngine::cancel(TileCanvas& canvas) {
  if (!active_) return;
  buffer_.revert(canvas);
  active_ = false;
  dirty_ = true;
}
