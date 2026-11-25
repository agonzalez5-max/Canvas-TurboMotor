// Layer.h — capa del documento (mapeo: PWLayer / PWLayerComp).
// El píxel vive en un TileCanvas disperso; la composición la hace Document.
#pragma once

#include <cstdint>
#include <memory>
#include <string>

#include "Brush.h"
#include "TileCanvas.h"
#include "Types.h"

enum class LayerKind { Raster, Group, Adjustment };

struct LayerProps {
  std::string name;
  bool visible = true;
  bool locked = false;
  float opacity = 1.0f;
  Blend blend = Blend::Normal;
  bool operator==(const LayerProps& o) const {
    return name == o.name && visible == o.visible && locked == o.locked &&
           opacity == o.opacity && blend == o.blend;
  }
};

class Layer {
 public:
  Layer(int w, int h, std::string name, LayerKind kind = LayerKind::Raster);

  int width() const { return pixels_.width(); }
  int height() const { return pixels_.height(); }
  LayerKind kind() const { return kind_; }

  TileCanvas& pixels() { return pixels_; }
  const TileCanvas& pixels() const { return pixels_; }

  LayerProps& props() { return props_; }
  const LayerProps& props() const { return props_; }

  bool hasMask() const { return mask_ != nullptr; }
  TileCanvas* mask() { return mask_.get(); }
  const TileCanvas* mask() const { return mask_.get(); }
  void ensureMask();
  void removeMask();
  std::unique_ptr<TileCanvas> takeMask();

  // Compone la capa (con opacidad y máscara) sobre `dst`, recortando a `region`.
  void composeRegion(RectI region, uint8_t* dst, int dstWidth) const;
  // Compone un píxel sobre `base` y devuelve el resultado.
  Color composePixel(int x, int y, Color base) const;

 private:
  TileCanvas pixels_;
  std::unique_ptr<TileCanvas> mask_;
  LayerProps props_;
  LayerKind kind_ = LayerKind::Raster;
};
