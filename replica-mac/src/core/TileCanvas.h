// TileCanvas.h — lienzo disperso por baldosas de 256x256 RGBA.
// Mapeo IDA: PWCanvas + tileado + PWBrushOffscreenSet (buffer por baldosa).
#pragma once

#include <array>
#include <map>
#include <memory>
#include <utility>
#include <vector>

#include "Brush.h"
#include "TileSink.h"

class TileCanvas {
 public:
  static constexpr int kTile = 256;

  TileCanvas(int w, int h);
  ~TileCanvas();
  TileCanvas(const TileCanvas&) = delete;
  TileCanvas& operator=(const TileCanvas&) = delete;

  int width() const { return w_; }
  int height() const { return h_; }
  RectI bounds() const { return RectI{0, 0, w_, h_}; }

  Color get(int x, int y) const;
  void set(int x, int y, Color c);

  // Estampa una punta circular con caída de dureza. Devuelve el rect tocado.
  RectI stamp(const Brush& b, float x, float y, float pressure, float size);

  // Copia el lienzo sobre un fondo opaco (RGBA recto) para pantalla/export.
  void compositeInto(uint8_t* dst, Color background) const;

  // Copia sólo una región; `dst` mide region.w*region.h*4.
  void compositeRegion(const RectI& region, uint8_t* dst, Color background) const;

  // Igual, pero reescala por muestreo nearest a outW×outH (LOD de zoom-out).
  void compositeRegionScaled(const RectI& region, int outW, int outH, uint8_t* dst,
                             Color background) const;

  void clear();

  size_t tileCount() const { return tiles_.size(); }
  const RectI& dirty() const { return dirty_; }
  void resetDirty() { dirty_ = RectI{}; }

  void setSink(TileSink* sink) { sink_ = sink; }

  uint8_t* tilePixels(int tx, int ty, bool create);

 private:
  using Tile = std::array<uint8_t, kTile * kTile * 4>;
  std::map<std::pair<int, int>, std::unique_ptr<Tile>> tiles_;
  int w_, h_;
  RectI dirty_;
  TileSink* sink_ = nullptr;
};
