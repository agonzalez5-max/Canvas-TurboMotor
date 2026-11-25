// StrokeBuffer.h — acumulación de un trazo completo antes de fijarlo al lienzo.
// Guarda el original de cada baldosa tocada y aplica sólo la diferencia de cobertura,
// de modo que los dabs solapados no oscurecen y el borrador es exacto.
#pragma once

#include <cstdint>
#include <map>
#include <utility>
#include <vector>

#include "Brush.h"
#include "TileCanvas.h"

class StrokeBuffer {
 public:
  static constexpr int kTile = 64;

  void begin(TileCanvas& canvas);
  // Acumula cobertura (máximo). Devuelve el rect tocado.
  RectI dab(const TipProfile& tip, const Brush& brush, float x, float y, float radius,
            float roundness, float angle, float alpha, uint32_t seed);
  // Aplica al lienzo las diferencias pendientes.
  void flush(TileCanvas& canvas, const Brush& brush);
  // Vuelca y libera.
  void finish(TileCanvas& canvas, const Brush& brush);
  // Escribe los originales y deja la cobertura a cero, conservando las baldosas.
  void restore(TileCanvas& canvas);
  // Restaura y libera (cancelar).
  void revert(TileCanvas& canvas);

  bool empty() const { return tiles_.empty(); }
  size_t pendingTiles() const { return tiles_.size(); }

 private:
  struct Tile {
    std::vector<uint8_t> coverage;
    std::vector<uint8_t> applied;
    std::vector<uint8_t> original;
    int dx0 = kTile, dy0 = kTile, dx1 = -1, dy1 = -1;
    bool captured = false;
  };

  void capture(TileCanvas& canvas, int tx, int ty, Tile& tile);

  std::map<std::pair<int, int>, Tile> tiles_;
  TileCanvas* canvas_ = nullptr;
};
