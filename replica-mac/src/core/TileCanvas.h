// TileCanvas.h — lienzo disperso por baldosas de 256x256 RGBA (mapa: PWCanvas + tileado).
// La escritura avisa a TileSink antes de tocar una baldosa, para undo por región.
#pragma once

#include <array>
#include <map>
#include <memory>
#include <utility>
#include <vector>

#include "Brush.h"
#include "TileSink.h"
#include "Types.h"

class TileCanvas {
 public:
  static constexpr int kTile = 256;

  TileCanvas(int w, int h);
  ~TileCanvas();
  TileCanvas(const TileCanvas&) = delete;
  TileCanvas& operator=(const TileCanvas&) = delete;
  // Mover transfiere las baldosas; el destino queda con el mismo tamaño.
  TileCanvas(TileCanvas&& other) noexcept;
  TileCanvas& operator=(TileCanvas&& other) noexcept;

  int width() const { return w_; }
  int height() const { return h_; }
  RectI bounds() const { return RectI{0, 0, w_, h_}; }

  Color get(int x, int y) const;
  void set(int x, int y, Color c);

  // Escritura de cobertura: avisa al sink una vez por baldosa y devuelve el píxel.
  void notifyTileWillChange(int tx, int ty);
  uint8_t* pixelPtr(int x, int y);

  // Estampa una punta circular. Devuelve el rect tocado. (Ruta directa y pruebas.)
  RectI stamp(const Brush& b, float x, float y, float pressure, float size);

  // Relleno por difusión 4-conexo con tolerancia 0..1. Devuelve píxeles cambiados.
  // `clip` (opcional) limita el relleno a la máscara y lo desvanece en su borde.
  // `reference` (opcional) toma los colores de otra capa pero pinta en ésta.
  size_t floodFill(int x, int y, Color color, float tolerance, Blend mode, float opacity,
                   const TileCanvas* clip = nullptr, const TileCanvas* reference = nullptr);

  // Recorta o amplía; conserva el contenido desde (0,0).
  void resize(int w, int h);
  // Desplaza el contenido sin cambiar el tamaño (recorte por origen).
  void shiftOrigin(int dx, int dy);

  // Vuelca un búfer RGBA de w*h*4 píxeles (filas de w).
  void loadRGBA(const uint8_t* src);

  // Copia el lienzo sobre un fondo opaco (RGBA recto) para exportar.
  void compositeInto(uint8_t* dst, Color background) const;

  // Copia sólo una región; `dst` mide region.w*region.h*4.
  void compositeRegion(const RectI& region, uint8_t* dst, Color background) const;

  // Igual, pero reescala por muestreo nearest a outW×outH.
  void compositeRegionScaled(const RectI& region, int outW, int outH, uint8_t* dst,
                             Color background) const;

  void clear();
  void clearRegion(RectI region);

  size_t tileCount() const { return tiles_.size(); }
  std::vector<std::pair<int, int>> tileKeys() const;
  const RectI& dirty() const { return dirty_; }
  void resetDirty() { dirty_ = RectI{}; }
  void markDirty(RectI region) { dirty_ = dirty_.united(region); ++revision_; }
  uint64_t revision() const { return revision_; }

  void setSink(TileSink* sink) { sink_ = sink; }

  uint8_t* tilePixels(int tx, int ty, bool create);
  const uint8_t* tilePixels(int tx, int ty) const;

 private:
  using Tile = std::array<uint8_t, kTile * kTile * 4>;
  std::map<std::pair<int, int>, std::unique_ptr<Tile>> tiles_;
  int w_, h_;
  RectI dirty_;
  TileSink* sink_ = nullptr;
  uint64_t revision_ = 1;
};
