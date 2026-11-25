#include "SampleQueue.h"

#include <cmath>

void SampleQueue::push(const StrokeSample& sample) {
  std::lock_guard<std::mutex> lock(mutex_);
  ++pushed_;

  // Coalesce movimientos subpíxel sin cambio de presión ni de inclinación.
  if (!samples_.empty()) {
    StrokeSample& last = samples_.back();
    float dx = sample.x - last.x, dy = sample.y - last.y;
    bool samePen = std::fabs(sample.pressure - last.pressure) < 0.004f &&
                   std::fabs(sample.tiltX - last.tiltX) < 0.004f &&
                   std::fabs(sample.tiltY - last.tiltY) < 0.004f;
    if (samePen && dx * dx + dy * dy < 0.25f) {
      last.x = sample.x;
      last.y = sample.y;
      last.timeNs = sample.timeNs;
      return;
    }
  }

  if (samples_.size() == capacity_) {
    samples_.erase(samples_.begin());
    ++dropped_;
  }
  samples_.push_back(sample);
}

void SampleQueue::drain(std::vector<StrokeSample>& out) {
  std::lock_guard<std::mutex> lock(mutex_);
  out.insert(out.end(), samples_.begin(), samples_.end());
  samples_.clear();
}

size_t SampleQueue::pending() const {
  std::lock_guard<std::mutex> lock(mutex_);
  return samples_.size();
}

void SampleQueue::resetCounters() {
  std::lock_guard<std::mutex> lock(mutex_);
  pushed_ = 0;
  dropped_ = 0;
}
