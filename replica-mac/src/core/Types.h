// Types.h — tipos base del motor de lienzo (clean-room).
#pragma once

#include <cstdint>
#include <algorithm>

struct Color {
  uint8_t r = 0, g = 0, b = 0, a = 0;
};

struct RectI {
  int x = 0, y = 0, w = 0, h = 0;

  bool empty() const { return w <= 0 || h <= 0; }
  int right() const { return x + w; }
  int bottom() const { return y + h; }

  static RectI fromBounds(int x0, int y0, int x1, int y1) {
    return RectI{x0, y0, x1 - x0, y1 - y0};
  }

  RectI united(const RectI& o) const {
    if (empty()) return o;
    if (o.empty()) return *this;
    int x0 = std::min(x, o.x), y0 = std::min(y, o.y);
    int x1 = std::max(right(), o.right()), y1 = std::max(bottom(), o.bottom());
    return fromBounds(x0, y0, x1, y1);
  }

  RectI intersected(const RectI& o) const {
    int x0 = std::max(x, o.x), y0 = std::max(y, o.y);
    int x1 = std::min(right(), o.right()), y1 = std::min(bottom(), o.bottom());
    return fromBounds(x0, y0, x1, y1);
  }
};

struct PointI {
  int x = 0, y = 0;
};

static_assert(sizeof(Color) == 4, "Color debe ser RGBA de 4 bytes");
