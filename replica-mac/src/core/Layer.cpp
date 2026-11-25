#include "Layer.h"

#include <algorithm>

#include "ColorMath.h"

Layer::Layer(int w, int h, std::string name, LayerKind kind)
    : pixels_(std::max(1, w), std::max(1, h)), kind_(kind) {
  props_.name = std::move(name);
}

void Layer::ensureMask() {
  if (mask_) return;
  mask_ = std::make_unique<TileCanvas>(width(), height());
  for (int y = 0; y < height(); ++y) {
    for (int x = 0; x < width(); ++x) mask_->set(x, y, Color{255, 255, 255, 255});
  }
}

void Layer::removeMask() { mask_.reset(); }

std::unique_ptr<TileCanvas> Layer::takeMask() { return std::move(mask_); }

Color Layer::composePixel(int x, int y, Color base) const {
  if (!props_.visible || props_.opacity <= 0.0005f) return base;
  Color src = pixels_.get(x, y);
  if (src.a == 0) return base;
  float alpha = (src.a / 255.0f) * props_.opacity;
  if (mask_) alpha *= mask_->get(x, y).a / 255.0f;
  if (alpha <= 0.0005f) return base;
  // Camino rápido: nada debajo y modo normal.
  if (base.a == 0 && props_.blend == Blend::Normal) {
    return Color{src.r, src.g, src.b, colormath::toByte(alpha)};
  }
  return colormath::blendOver(base, src, alpha, props_.blend);
}

void Layer::composeRegion(RectI region, uint8_t* dst, int dstWidth) const {
  if (!props_.visible || props_.opacity <= 0.0005f) return;
  RectI r = region.intersected(pixels_.bounds());
  if (r.empty()) return;

  for (int y = r.y; y < r.bottom(); ++y) {
    uint8_t* row = dst + static_cast<size_t>(y - region.y) * dstWidth * 4;
    for (int x = r.x; x < r.right(); ++x) {
      Color src = pixels_.get(x, y);
      float alpha = (src.a / 255.0f) * props_.opacity;
      if (mask_) {
        float m = mask_->get(x, y).a / 255.0f;
        alpha *= m;
      }
      if (alpha <= 0.0005f) continue;
      uint8_t* p = row + static_cast<size_t>(x - region.x) * 4;
      Color base{p[0], p[1], p[2], p[3]};
      Color out = colormath::blendOver(base, src, alpha, props_.blend);
      p[0] = out.r; p[1] = out.g; p[2] = out.b; p[3] = out.a;
    }
  }
}
