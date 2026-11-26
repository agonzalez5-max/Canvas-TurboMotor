// Selection.h — máscara de selección por documento.
// La máscara es un lienzo de alfa: 255 dentro, 0 fuera. Las operaciones se combinan
// con los cuatro modos clásicos y el pincel la respeta al estampar.
#pragma once

#include <cstdint>
#include <vector>

#include "TileCanvas.h"
#include "Types.h"

enum class SelectMode { Replace, Add, Subtract, Intersect };

class Selection {
 public:
  Selection() = default;

  bool active() const { return active_; }
  const RectI& bounds() const { return bounds_; }
  const TileCanvas& mask() const { return mask_; }

  void clear();
  // 0..255; 0 si no hay selección.
  uint8_t alphaAt(int x, int y) const;

  void setRect(RectI r, SelectMode mode);
  // Polígono relleno por par-impar con bordes suavizados.
  void setPolygon(const std::vector<PointI>& points, SelectMode mode);
  // Región contigua de color parecido desde la semilla (varita).
  void setWand(const TileCanvas& source, int x, int y, float tolerance, SelectMode mode);
  // Adopta una máscara ya dibujada (máscara rápida).
  void setFromMask(const TileCanvas& mask);

  // Marca todo el documento.
  void selectAll(RectI document);
  void invert(RectI document);
  // Encoge el borde un píxel para que el antialias no se corte (contrato).
  void contract();

  // Ajusta la máscara tras recortar el documento.
  void shift(int dx, int dy);
  void resize(RectI document);

  // Segmentos de borde dentro de `region`, cada `step` píxeles, para las hormigas.
  std::vector<RectI> boundary(RectI region, int step) const;

 private:
  void ensureSize(RectI document);
  void recomputeBounds();
  void combine(const TileCanvas& other, SelectMode mode, RectI document);

  TileCanvas mask_{1, 1};
  bool active_ = false;
  RectI bounds_{};
};
