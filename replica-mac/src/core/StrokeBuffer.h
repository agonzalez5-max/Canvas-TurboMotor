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
  // Recorte opcional (máscara de selección): multiplica la cobertura.
  void setClip(const TileCanvas* clip) { clip_ = clip; }
  // Siembra el color que arrastra el dedo antes del primer dab.
  void seed(Color color) { smear_ = color; }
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
  // Cobertura acumulada en un píxel global (diagnóstico y pruebas).
  uint8_t coverageAt(int gx, int gy) const;
  size_t pendingTiles() const { return tiles_.size(); }

 private:
  struct Tile {
    std::vector<uint8_t> coverage;
    std::vector<uint8_t> applied;
    std::vector<uint8_t> original;
    std::vector<uint8_t> tint;  // sólo trazos de dedo; RGB por píxel
    int dx0 = kTile, dy0 = kTile, dx1 = -1, dy1 = -1;
    bool captured = false;
  };

  void capture(TileCanvas& canvas, int tx, int ty, Tile& tile);
  // Color acumulado bajo un píxel global (original + tinte según cobertura).
  Color sampleAt(int gx, int gy) const;
  // Difunde la cobertura (acuarela) y marca el reborde.
  void spread(float wetness);
  Color smear_{0, 0, 0, 0};
  const TileCanvas* clip_ = nullptr;

  std::map<std::pair<int, int>, Tile> tiles_;
  TileCanvas* canvas_ = nullptr;
};
