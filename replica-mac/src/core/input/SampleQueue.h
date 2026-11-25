// SampleQueue.h — cola acotada de muestras con coalescencia y contadores.
#pragma once

#include <cstddef>
#include <cstdint>
#include <mutex>
#include <vector>

#include "StrokeSample.h"

class SampleQueue {
 public:
  explicit SampleQueue(size_t capacity = 4096) : capacity_(capacity) { samples_.reserve(capacity); }

  // Añade una muestra; descarta la más antigua si está llena.
  void push(const StrokeSample& sample);

  // Extrae todas las muestras disponibles en orden.
  void drain(std::vector<StrokeSample>& out);

  size_t pending() const;
  uint64_t pushed() const { return pushed_; }
  uint64_t dropped() const { return dropped_; }
  void resetCounters();

 private:
  std::vector<StrokeSample> samples_;
  size_t capacity_;
  mutable std::mutex mutex_;
  uint64_t pushed_ = 0;
  uint64_t dropped_ = 0;
};
