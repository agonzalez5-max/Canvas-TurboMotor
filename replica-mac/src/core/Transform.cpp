// Transform.cpp — implementación con remuestreo bilineal y alfa recto.
#include "Transform.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace {

struct Px {
  float r = 0, g = 0, b = 0, a = 0;
};

inline float sampleChannel(const std::vector<Px>& src, int w, int h, float x, float y, int ch) {
  if (x < -0.5f || y < -0.5f || x > w - 0.5f || y > h - 0.5f) return 0.0f;
  int x0 = static_cast<int>(std::floor(x)), y0 = static_cast<int>(std::floor(y));
  float fx = x - x0, fy = y - y0;
  auto at = [&](int px, int py, int c) -> float {
    px = std::max(0, std::min(w - 1, px));
    py = std::max(0, std::min(h - 1, py));
    const Px& p = src[static_cast<size_t>(py) * w + px];
    // Premultiplica para que el borde no arrastre negro.
    float v = c == 0 ? p.r : c == 1 ? p.g : c == 2 ? p.b : p.a;
    return c == 3 ? v : v * (p.a / 255.0f);
  };
  float v00 = at(x0, y0, ch), v10 = at(x0 + 1, y0, ch);
  float v01 = at(x0, y0 + 1, ch), v11 = at(x0 + 1, y0 + 1, ch);
  return (v00 * (1 - fx) + v10 * fx) * (1 - fy) + (v01 * (1 - fx) + v11 * fx) * fy;
}

}  // namespace

RectI transformBounds(RectI region, TransformKind kind, float a, float b) {
  switch (kind) {
    case TransformKind::Move:
      return RectI{region.x + static_cast<int>(std::lround(a)),
                   region.y + static_cast<int>(std::lround(b)), region.w, region.h};
    case TransformKind::Scale: {
      int w = std::max(1, static_cast<int>(std::lround(region.w * std::fabs(a))));
      int h = std::max(1, static_cast<int>(std::lround(region.h * std::fabs(b))));
      int cx = region.x + region.w / 2, cy = region.y + region.h / 2;
      return RectI{cx - w / 2, cy - h / 2, w, h};
    }
    case TransformKind::Rotate: {
      double rad = a * M_PI / 180.0;
      float c = std::fabs((float)std::cos(rad)), s = std::fabs((float)std::sin(rad));
      int w = std::max(1, static_cast<int>(std::lround(region.w * c + region.h * s)));
      int h = std::max(1, static_cast<int>(std::lround(region.w * s + region.h * c)));
      int cx = region.x + region.w / 2, cy = region.y + region.h / 2;
      return RectI{cx - w / 2, cy - h / 2, w, h};
    }
    case TransformKind::FlipH:
    case TransformKind::FlipV:
      return region;
  }
  return region;
}

RectI transformRegion(TileCanvas& canvas, RectI region, TransformKind kind, float a, float b) {
  RectI src = region.intersected(canvas.bounds());
  if (src.empty()) return RectI{};

  std::vector<Px> px(static_cast<size_t>(src.w) * src.h);
  for (int y = 0; y < src.h; ++y)
    for (int x = 0; x < src.w; ++x) {
      Color c = canvas.get(src.x + x, src.y + y);
      px[static_cast<size_t>(y) * src.w + x] = Px{static_cast<float>(c.r), static_cast<float>(c.g),
                                                  static_cast<float>(c.b), static_cast<float>(c.a)};
    }

  // Limpia sólo los píxeles con contenido de la región de origen.
  for (int y = src.y; y < src.bottom(); ++y)
    for (int x = src.x; x < src.right(); ++x)
      if (canvas.get(x, y).a) canvas.set(x, y, Color{0, 0, 0, 0});

  RectI dst = transformBounds(src, kind, a, b);

  if (kind == TransformKind::Move || kind == TransformKind::FlipH ||
      kind == TransformKind::FlipV) {
    for (int y = 0; y < src.h; ++y)
      for (int x = 0; x < src.w; ++x) {
        const Px& s = px[static_cast<size_t>(y) * src.w + x];
        if (s.a <= 0.0f) continue;
        int dx = kind == TransformKind::FlipH ? src.w - 1 - x : x;
        int dy = kind == TransformKind::FlipV ? src.h - 1 - y : y;
        int tx = dst.x + dx, ty = dst.y + dy;
        if (tx < 0 || ty < 0 || tx >= canvas.width() || ty >= canvas.height()) continue;
        canvas.set(tx, ty, Color{static_cast<uint8_t>(std::lround(s.r)),
                                 static_cast<uint8_t>(std::lround(s.g)),
                                 static_cast<uint8_t>(std::lround(s.b)),
                                 static_cast<uint8_t>(std::lround(s.a))});
      }
    return dst;
  }

  // Escala y rotación: mapeo inverso con bilineal.
  float sx = kind == TransformKind::Scale ? (std::fabs(a) < 0.01f ? 1.0f : a) : 1.0f;
  float sy = kind == TransformKind::Scale ? (std::fabs(b) < 0.01f ? 1.0f : b) : 1.0f;
  double rad = kind == TransformKind::Rotate ? -a * M_PI / 180.0 : 0.0;
  float cs = (float)std::cos(rad), sn = (float)std::sin(rad);
  float scx = src.w / 2.0f, scy = src.h / 2.0f;
  float dcx = dst.w / 2.0f, dcy = dst.h / 2.0f;

  for (int y = 0; y < dst.h; ++y) {
    for (int x = 0; x < dst.w; ++x) {
      float u = (x + 0.5f - dcx) / sx, v = (y + 0.5f - dcy) / sy;
      float sxf = cs * u - sn * v + scx - 0.5f;
      float syf = sn * u + cs * v + scy - 0.5f;
      float alpha = sampleChannel(px, src.w, src.h, sxf, syf, 3);
      if (alpha <= 0.5f) continue;
      float na = alpha / 255.0f;
      float r = sampleChannel(px, src.w, src.h, sxf, syf, 0) / na;
      float g = sampleChannel(px, src.w, src.h, sxf, syf, 1) / na;
      float bl = sampleChannel(px, src.w, src.h, sxf, syf, 2) / na;
      int tx = dst.x + x, ty = dst.y + y;
      if (tx < 0 || ty < 0 || tx >= canvas.width() || ty >= canvas.height()) continue;
      canvas.set(tx, ty,
                 Color{static_cast<uint8_t>(std::lround(std::min(255.0f, r))),
                       static_cast<uint8_t>(std::lround(std::min(255.0f, g))),
                       static_cast<uint8_t>(std::lround(std::min(255.0f, bl))),
                       static_cast<uint8_t>(std::lround(std::min(255.0f, alpha)))});
    }
  }
  return dst;
}
