#include "TileCanvas.h"

#include <cmath>
#include <cstring>

namespace {

inline float srgbToLinear(float c) {
  return c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f);
}

inline float linearToSrgb(float c) {
  c = std::max(0.0f, std::min(1.0f, c));
  return c <= 0.0031308f ? c * 12.92f : 1.055f * std::pow(c, 1.0f / 2.4f) - 0.055f;
}

inline uint8_t toByte(float v) {
  return static_cast<uint8_t>(std::max(0.0f, std::min(255.0f, v * 255.0f + 0.5f)));
}

// Mezcla "over" con modos. src/dst en sRGB recto; composición interna en lineal.
Color blendOver(Color dst, Color src, float alpha, Blend mode) {
  float sa = alpha * (src.a / 255.0f);
  if (sa <= 0.0001f) return dst;

  float sr = srgbToLinear(src.r / 255.0f), sg = srgbToLinear(src.g / 255.0f),
        sb = srgbToLinear(src.b / 255.0f);
  float dr = srgbToLinear(dst.r / 255.0f), dg = srgbToLinear(dst.g / 255.0f),
        db = srgbToLinear(dst.b / 255.0f);

  switch (mode) {
    case Blend::Multiply:
      sr *= dr; sg *= dg; sb *= db; break;
    case Blend::Screen:
      sr = 1.0f - (1.0f - sr) * (1.0f - dr);
      sg = 1.0f - (1.0f - sg) * (1.0f - dg);
      sb = 1.0f - (1.0f - sb) * (1.0f - db);
      break;
    case Blend::Grayscale: {
      float g = 0.2126f * sr + 0.7152f * sg + 0.0722f * sb;
      sr = sg = sb = g;
      break;
    }
    case Blend::Erase: {
      float oa = (dst.a / 255.0f) * (1.0f - sa);
      return Color{dst.r, dst.g, dst.b, toByte(oa)};
    }
    case Blend::Normal:
      break;
  }

  float da = dst.a / 255.0f;
  float oa = sa + da * (1.0f - sa);
  if (oa <= 0.0f) return Color{};
  float w0 = sa / oa, w1 = da * (1.0f - sa) / oa;
  return Color{toByte(linearToSrgb(sr * w0 + dr * w1)),
               toByte(linearToSrgb(sg * w0 + dg * w1)),
               toByte(linearToSrgb(sb * w0 + db * w1)), toByte(oa)};
}

}  // namespace

TileCanvas::TileCanvas(int w, int h) : w_(w), h_(h) {}

TileCanvas::~TileCanvas() = default;

uint8_t* TileCanvas::tilePixels(int tx, int ty, bool create) {
  auto key = std::make_pair(tx, ty);
  auto it = tiles_.find(key);
  if (it != tiles_.end()) return it->second->data();
  if (!create) return nullptr;
  auto tile = std::make_unique<Tile>();
  tile->fill(0);
  uint8_t* p = tile->data();
  tiles_.emplace(key, std::move(tile));
  return p;
}

Color TileCanvas::get(int x, int y) const {
  if (x < 0 || y < 0 || x >= w_ || y >= h_) return Color{};
  auto key = std::make_pair(x / kTile, y / kTile);
  auto it = tiles_.find(key);
  if (it == tiles_.end()) return Color{};
  const uint8_t* p = it->second->data() + ((y % kTile) * kTile + (x % kTile)) * 4;
  return Color{p[0], p[1], p[2], p[3]};
}

void TileCanvas::set(int x, int y, Color c) {
  if (x < 0 || y < 0 || x >= w_ || y >= h_) return;
  int tx = x / kTile, ty = y / kTile;
  if (sink_ && sink_->needsTile(tx, ty)) {
    auto it = tiles_.find(std::make_pair(tx, ty));
    sink_->onTileWillChange(tx, ty, it == tiles_.end() ? nullptr : it->second->data());
  }
  uint8_t* p = tilePixels(tx, ty, true) + ((y % kTile) * kTile + (x % kTile)) * 4;
  p[0] = c.r; p[1] = c.g; p[2] = c.b; p[3] = c.a;
}

RectI TileCanvas::stamp(const Brush& b, float x, float y, float pressure, float size) {
  if (size <= 0.0f) return RectI{};
  float alpha = b.opacity * (1.0f - b.opacityPressure * (1.0f - pressure));
  int x0 = static_cast<int>(std::floor(x - size)) - 1;
  int x1 = static_cast<int>(std::ceil(x + size)) + 1;
  int y0 = static_cast<int>(std::floor(y - size)) - 1;
  int y1 = static_cast<int>(std::ceil(y + size)) + 1;

  RectI touched = RectI::fromBounds(x0, y0, x1, y1).intersected(bounds());
  if (touched.empty()) return RectI{};

  for (int py = touched.y; py < touched.bottom(); ++py) {
    for (int px = touched.x; px < touched.right(); ++px) {
      float dx = (px + 0.5f) - x, dy = (py + 0.5f) - y;
      float d = std::sqrt(dx * dx + dy * dy) / size;
      float a = b.tipAlpha(d) * alpha * b.flow;
      if (a <= 0.0005f) continue;
      set(px, py, blendOver(get(px, py), b.color, std::min(1.0f, a), b.mode));
    }
  }
  dirty_ = dirty_.united(touched);
  return touched;
}

void TileCanvas::compositeInto(uint8_t* dst, Color bg) const {
  size_t n = static_cast<size_t>(w_) * h_;
  for (size_t i = 0; i < n; ++i) {
    dst[i * 4 + 0] = bg.r; dst[i * 4 + 1] = bg.g;
    dst[i * 4 + 2] = bg.b; dst[i * 4 + 3] = bg.a;
  }
  for (const auto& kv : tiles_) {
    int tx = kv.first.first, ty = kv.first.second;
    const uint8_t* src = kv.second->data();
    for (int ly = 0; ly < kTile; ++ly) {
      int gy = ty * kTile + ly;
      if (gy >= h_) break;
      for (int lx = 0; lx < kTile; ++lx) {
        int gx = tx * kTile + lx;
        if (gx >= w_) break;
        const uint8_t* s = src + (ly * kTile + lx) * 4;
        if (s[3] == 0) continue;
        uint8_t* d = dst + (static_cast<size_t>(gy) * w_ + gx) * 4;
        float sa = s[3] / 255.0f, da = d[3] / 255.0f;
        float oa = sa + da * (1.0f - sa);
        if (oa <= 0.0f) continue;
        d[0] = toByte((s[0] / 255.0f * sa + d[0] / 255.0f * da * (1.0f - sa)) / oa);
        d[1] = toByte((s[1] / 255.0f * sa + d[1] / 255.0f * da * (1.0f - sa)) / oa);
        d[2] = toByte((s[2] / 255.0f * sa + d[2] / 255.0f * da * (1.0f - sa)) / oa);
        d[3] = toByte(oa);
      }
    }
  }
}

void TileCanvas::compositeRegion(const RectI& region, uint8_t* dst, Color bg) const {
  RectI r = region.intersected(bounds());
  if (r.empty()) return;
  size_t n = static_cast<size_t>(r.w) * r.h;
  for (size_t i = 0; i < n; ++i) {
    dst[i * 4 + 0] = bg.r; dst[i * 4 + 1] = bg.g;
    dst[i * 4 + 2] = bg.b; dst[i * 4 + 3] = bg.a;
  }
  // Baldosas que tocan la región.
  int tx0 = r.x / kTile, tx1 = (r.right() - 1) / kTile;
  int ty0 = r.y / kTile, ty1 = (r.bottom() - 1) / kTile;
  for (int ty = ty0; ty <= ty1; ++ty) {
    for (int tx = tx0; tx <= tx1; ++tx) {
      auto it = tiles_.find(std::make_pair(tx, ty));
      if (it == tiles_.end()) continue;
      const uint8_t* src = it->second->data();
      RectI local = RectI::fromBounds(tx * kTile, ty * kTile, (tx + 1) * kTile, (ty + 1) * kTile)
                        .intersected(r);
      for (int gy = local.y; gy < local.bottom(); ++gy) {
        for (int gx = local.x; gx < local.right(); ++gx) {
          const uint8_t* s = src + ((gy % kTile) * kTile + (gx % kTile)) * 4;
          if (s[3] == 0) continue;
          uint8_t* d = dst + (static_cast<size_t>(gy - r.y) * r.w + (gx - r.x)) * 4;
          float sa = s[3] / 255.0f, da = d[3] / 255.0f;
          float oa = sa + da * (1.0f - sa);
          if (oa <= 0.0f) continue;
          d[0] = toByte((s[0] / 255.0f * sa + d[0] / 255.0f * da * (1.0f - sa)) / oa);
          d[1] = toByte((s[1] / 255.0f * sa + d[1] / 255.0f * da * (1.0f - sa)) / oa);
          d[2] = toByte((s[2] / 255.0f * sa + d[2] / 255.0f * da * (1.0f - sa)) / oa);
          d[3] = toByte(oa);
        }
      }
    }
  }
}

void TileCanvas::compositeRegionScaled(const RectI& region, int outW, int outH, uint8_t* dst,
                                       Color bg) const {
  RectI r = region.intersected(bounds());
  if (r.empty() || outW <= 0 || outH <= 0) return;

  for (int oy = 0; oy < outH; ++oy) {
    int sy = r.y + (int)((int64_t)oy * r.h / outH);
    for (int ox = 0; ox < outW; ++ox) {
      int sx = r.x + (int)((int64_t)ox * r.w / outW);
      Color c = get(sx, sy);
      uint8_t* d = dst + (static_cast<size_t>(oy) * outW + ox) * 4;
      if (c.a == 0) {
        d[0] = bg.r; d[1] = bg.g; d[2] = bg.b; d[3] = bg.a;
        continue;
      }
      float sa = c.a / 255.0f;
      d[0] = toByte(c.r / 255.0f * sa + bg.r / 255.0f * (1.0f - sa));
      d[1] = toByte(c.g / 255.0f * sa + bg.g / 255.0f * (1.0f - sa));
      d[2] = toByte(c.b / 255.0f * sa + bg.b / 255.0f * (1.0f - sa));
      d[3] = 255;
    }
  }
}

void TileCanvas::clear() {
  tiles_.clear();
  dirty_ = bounds();
}
