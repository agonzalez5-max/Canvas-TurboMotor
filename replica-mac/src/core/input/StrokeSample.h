// StrokeSample.h — muestra de entrada en coordenadas de documento.
// Contrato de ADR 0004: la UI rellena tableta/ratón, el motor consume.
#pragma once

#include <cstdint>

struct StrokeSample {
  float x = 0, y = 0;
  float pressure = 1.0f;   // 0..1
  float tiltX = 0, tiltY = 0;  // -1..1
  float rotation = 0;      // radianes
  int64_t timeNs = 0;
  bool tablet = false;
};
