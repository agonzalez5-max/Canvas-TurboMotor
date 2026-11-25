// Stats.h — métricas del HUD (latencia, Hz, memoria). Sin dependencias.
#pragma once

#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>

class Stats {
 public:
  void frame(double ms) {
    frames_[framePos_ % frames_.size()] = ms;
    framePos_++;
  }

  void event() {
    events_[eventPos_ % events_.size()] = nowNs();
    eventPos_++;
  }

  double p95FrameMs() const {
    size_t n = std::min<size_t>(framePos_, frames_.size());
    if (n == 0) return 0.0;
    std::array<double, 240> copy{};
    std::copy_n(frames_.begin(), n, copy.begin());
    std::sort(copy.begin(), copy.begin() + n);
    return copy[std::min(n - 1, (size_t)(n * 0.95))];
  }

  double eventsPerSecond() const {
    if (eventPos_ < 2) return 0.0;
    size_t n = std::min<size_t>(eventPos_, events_.size());
    int64_t span = events_[(eventPos_ - 1) % events_.size()] - events_[(eventPos_ - n) % events_.size()];
    if (span <= 0) return 0.0;
    return (n - 1) * 1e9 / (double)span;
  }

  static int64_t nowNs() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
  }

 private:
  std::array<double, 240> frames_{};
  size_t framePos_ = 0;
  std::array<int64_t, 600> events_{};
  size_t eventPos_ = 0;
};
