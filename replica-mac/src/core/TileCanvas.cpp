#include "TileCanvas.h"

#include <cmath>
#include <cstring>
#include <stack>

#include "ColorMath.h"

namespace {

inline uint8_t toByte(float v) { return colormath::toByte(v); }

inline uint8_t* tilePixel(uint8_t* tile, int x, int y) {
  return tile + ((y % TileCanvas::kTile) * TileCanvas::kTile + (x % TileCanvas::kTile)) * 4;
}

inline const uint8_t* tilePixel(const uint8_t* tile, int x, int y) {
  return tile + ((y % TileCanvas::kTile) * TileCanvas::kTile + (x % TileCanvas::kTile)) * 4;
}

inline Color pixelColor(const uint8_t* p) { return Color{p[0], p[1], p[2], p[3]}; }

}  // namespace

TileCanvas::TileCanvas(int w, int h) : w_(std::max(1, w)), h_(std::max(1, h)) {}

TileCanvas::~TileCanvas() = default;

TileCanvas::TileCanvas(TileCanvas&& other) noexcept
    : w_(other.w_), h_(other.h_), revision_(other.revision_), dirty_(other.dirty_),
      tiles_(std::move(other.tiles_)) {
  other.w_ = 1;
  other.h_ = 1;
  other.dirty_ = RectI{};
}

TileCanvas& TileCanvas::operator=(TileCanvas&& other) noexcept {
  if (this == &other) return *this;
  w_ = other.w_;
  h_ = other.h_;
  revision_ = other.revision_;
  dirty_ = other.dirty_;
  tiles_ = std::move(other.tiles_);
  other.w_ = 1;
  other.h_ = 1;
  other.dirty_ = RectI{};
  return *this;
}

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

std::vector<std::pair<int, int>> TileCanvas::tileKeys() const {
  std::vector<std::pair<int, int>> keys;
  keys.reserve(tiles_.size());
  for (const auto& entry : tiles_) keys.push_back(entry.first);
  return keys;
}

const uint8_t* TileCanvas::tilePixels(int tx, int ty) const {
  auto it = tiles_.find(std::make_pair(tx, ty));
  return it == tiles_.end() ? nullptr : it->second->data();
}

Color TileCanvas::get(int x, int y) const {
  if (x < 0 || y < 0 || x >= w_ || y >= h_) return Color{};
  const uint8_t* t = tilePixels(x / kTile, y / kTile);
  if (!t) return Color{};
  return pixelColor(tilePixel(t, x, y));
}

void TileCanvas::notifyTileWillChange(int tx, int ty) {
  if (!sink_ || !sink_->needsTile(tx, ty)) return;
  sink_->onTileWillChange(tx, ty, tilePixels(tx, ty));
}

void TileCanvas::set(int x, int y, Color c) {
  if (x < 0 || y < 0 || x >= w_ || y >= h_) return;
  notifyTileWillChange(x / kTile, y / kTile);
  markDirty(RectI{x, y, 1, 1});
  uint8_t* p = pixelPtr(x, y);
  p[0] = c.r; p[1] = c.g; p[2] = c.b; p[3] = c.a;
}

uint8_t* TileCanvas::pixelPtr(int x, int y) {
  if (x < 0 || y < 0 || x >= w_ || y >= h_) return nullptr;
  uint8_t* t = tilePixels(x / kTile, y / kTile, true);
  return tilePixel(t, x, y);
}

RectI TileCanvas::stamp(const Brush& b, float x, float y, float pressure, float size) {
  if (size <= 0.0f) return RectI{};
  float alpha = b.alphaFor(pressure);
  if (b.mode != Blend::Erase) alpha *= b.flow;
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
      if (d >= 1.0f) continue;
      float a = b.tipAlpha(d) * alpha;
      if (a <= 0.0005f) continue;
      set(px, py, colormath::blendOver(get(px, py), b.color, std::min(1.0f, a), b.mode));
    }
  }
  markDirty(touched);
  return touched;
}

size_t TileCanvas::floodFill(int x, int y, Color color, float tolerance, Blend blend,
                             float opacity, const TileCanvas* clip,
                             const TileCanvas* reference) {
  if (x < 0 || y < 0 || x >= w_ || y >= h_) return 0;
  if (clip && clip->get(x, y).a == 0) return 0;
  // La referencia tiene que cubrir la zona; si no, se recorta a su tamaño.
  auto sample = [&](int px, int py) {
    if (!reference) return get(px, py);
    if (px < 0 || py < 0 || px >= reference->width() || py >= reference->height())
      return Color{0, 0, 0, 0};
    return reference->get(px, py);
  };
  Color seed = sample(x, y);
  int threshold = static_cast<int>(std::max(0.0f, std::min(1.0f, tolerance)) * 255.0f);
  std::vector<uint8_t> visited(static_cast<size_t>(w_) * h_, 0);
  // El núcleo no atraviesa el antialias (alfa < 48); el borde se añade después
  // con una pasada de 1 px para que no queden halos blancos.
  auto inside = [&](int px, int py) {
    return !clip || clip->get(px, py).a > 0;
  };
  auto clipAlpha = [&](int px, int py) {
    return clip ? clip->get(px, py).a / 255.0f : 1.0f;
  };
  // Con la semilla vacía el trazo no puede juzgarse por color: la zona blanca es
  // "lo mismo" y cualquier píxel con tinta es borde, sin importar la tolerancia.
  auto matches = [&](Color c) {
    if (seed.a < 8) return c.a < 8;
    if (c.a < 48) return false;
    int d = std::max(std::max(std::abs(c.r - seed.r), std::abs(c.g - seed.g)),
                     std::abs(c.b - seed.b));
    return d <= threshold;
  };
  auto index = [&](int px, int py) { return static_cast<size_t>(py) * w_ + px; };

  size_t changed = 0;
  RectI bounds{};
  std::vector<std::pair<int, int>> stack;
  stack.emplace_back(x, y);
  visited[index(x, y)] = 1;

  while (!stack.empty()) {
    auto [sx, sy] = stack.back();
    stack.pop_back();
    if (!matches(sample(sx, sy))) continue;

    int left = sx, right = sx;
    while (left > 0 && !visited[index(left - 1, sy)] && matches(sample(left - 1, sy)) &&
           inside(left - 1, sy))
      --left;
    while (right + 1 < w_ && !visited[index(right + 1, sy)] && matches(sample(right + 1, sy)) &&
           inside(right + 1, sy))
      ++right;

    int tx = left / kTile, txEnd = right / kTile;
    for (int t = tx; t <= txEnd; ++t) notifyTileWillChange(t, sy / kTile);

    for (int px = left; px <= right; ++px) {
      visited[index(px, sy)] = 1;
      uint8_t* p = pixelPtr(px, sy);
      Color dst = pixelColor(p);
      // Sobre un borde semitransparente el relleno se compone por debajo.
      float o = opacity * clipAlpha(px, sy);
      Color out = dst.a < 250 ? colormath::blendUnder(dst, color, o)
                              : colormath::blendOver(dst, color, o, blend);
      p[0] = out.r; p[1] = out.g; p[2] = out.b; p[3] = out.a;
      ++changed;
      bounds = bounds.united(RectI{px, sy, 1, 1});

      for (int ny : {sy - 1, sy + 1}) {
        if (ny < 0 || ny >= h_) continue;
        size_t ni = index(px, ny);
        if (!visited[ni] && matches(sample(px, ny)) && inside(px, ny)) {
          visited[ni] = 1;
          stack.emplace_back(px, ny);
        }
      }
    }
  }

  // Pasada de borde: completa el antialias contiguo al relleno, por debajo.
  std::vector<std::pair<int, int>> rim;
  if (changed) rim.reserve(changed);
  for (int sy = 0; sy < h_; ++sy) {
    for (int px = 0; px < w_; ++px) {
      if (visited[index(px, sy)] != 1) continue;
      for (int ny = std::max(0, sy - 1); ny <= std::min(h_ - 1, sy + 1); ++ny) {
        for (int nx = std::max(0, px - 1); nx <= std::min(w_ - 1, px + 1); ++nx) {
          size_t ni = index(nx, ny);
          if (visited[ni]) continue;
          Color c = sample(nx, ny);
          if (c.a == 0 || c.a >= 48) continue;
          if (!inside(nx, ny)) continue;
          visited[ni] = 2;
          rim.emplace_back(nx, ny);
        }
      }
    }
  }
  for (const auto& [px, sy] : rim) {
    notifyTileWillChange(px / kTile, sy / kTile);
    uint8_t* p = pixelPtr(px, sy);
    Color out = colormath::blendUnder(pixelColor(p), color, opacity * clipAlpha(px, sy));
    p[0] = out.r; p[1] = out.g; p[2] = out.b; p[3] = out.a;
    bounds = bounds.united(RectI{px, sy, 1, 1});
    ++changed;
  }

  if (changed) markDirty(bounds);
  return changed;
}

void TileCanvas::shiftOrigin(int dx, int dy) {
  if (!dx && !dy) return;
  TileCanvas next(w_, h_);
  for (const auto& [key, tile] : tiles_) {
    int nx = key.first * kTile + dx;
    int ny = key.second * kTile + dy;
    // Baldosas que caen total o parcialmente dentro del lienzo.
    int x0 = std::max(0, nx), y0 = std::max(0, ny);
    int x1 = std::min(w_, nx + kTile), y1 = std::min(h_, ny + kTile);
    if (x0 >= x1 || y0 >= y1) continue;
    for (int row = y0; row < y1; ++row) {
      const uint8_t* src = tilePixel(tile->data(), x0 - nx, row - ny);
      uint8_t* dst = next.pixelPtr(x0, row);
      std::memcpy(dst, src, static_cast<size_t>(x1 - x0) * 4);
    }
  }
  tiles_ = std::move(next.tiles_);
  ++revision_;
  dirty_ = bounds();
}

void TileCanvas::resize(int w, int h) {
  w = std::max(1, w);
  h = std::max(1, h);
  if (w == w_ && h == h_) return;

  TileCanvas next(w, h);
  int cw = std::min(w_, w), ch = std::min(h_, h);
  for (int ty = 0; ty < (ch + kTile - 1) / kTile; ++ty) {
    for (int tx = 0; tx < (cw + kTile - 1) / kTile; ++tx) {
      const uint8_t* src = tilePixels(tx, ty);
      if (!src) continue;
      uint8_t* dstTile = next.tilePixels(tx, ty, true);
      for (int row = 0; row < kTile; ++row) {
        int gy = ty * kTile + row;
        if (gy >= ch) break;
        size_t bytes = static_cast<size_t>(std::min(kTile, cw - tx * kTile)) * 4;
        std::memcpy(dstTile + row * kTile * 4, src + row * kTile * 4, bytes);
      }
    }
  }
  tiles_.swap(next.tiles_);
  w_ = w;
  h_ = h;
  markDirty(bounds());
}

void TileCanvas::loadRGBA(const uint8_t* src) {
  if (!src) return;
  for (int y = 0; y < h_; y += kTile) {
    for (int x = 0; x < w_; x += kTile) {
      uint8_t* tile = tilePixels(x / kTile, y / kTile, true);
      int cols = std::min(kTile, w_ - x), rows = std::min(kTile, h_ - y);
      for (int row = 0; row < rows; ++row)
        std::memcpy(tilePixel(tile, 0, row),
                    src + (static_cast<size_t>(y + row) * w_ + x) * 4,
                    static_cast<size_t>(cols) * 4);
    }
  }
  ++revision_;
  dirty_ = bounds();
}

void TileCanvas::clear() {
  if (sink_) {
    for (const auto& entry : tiles_) {
      if (sink_->needsTile(entry.first.first, entry.first.second))
        sink_->onTileWillChange(entry.first.first, entry.first.second, entry.second->data());
    }
  }
  tiles_.clear();
  markDirty(bounds());
}

void TileCanvas::clearRegion(RectI region) {
  region = region.intersected(bounds());
  if (region.empty()) return;
  for (int ty = region.y / kTile; ty <= (region.bottom() - 1) / kTile; ++ty) {
    for (int tx = region.x / kTile; tx <= (region.right() - 1) / kTile; ++tx) {
      uint8_t* tile = tilePixels(tx, ty, false);
      if (!tile) continue;
      notifyTileWillChange(tx, ty);
      RectI local = RectI::fromBounds(tx * kTile, ty * kTile, (tx + 1) * kTile, (ty + 1) * kTile)
                        .intersected(region);
      for (int y = local.y; y < local.bottom(); ++y)
        std::memset(tilePixel(tile, local.x, y), 0, static_cast<size_t>(local.w) * 4);
    }
  }
  markDirty(region);
}

void TileCanvas::compositeInto(uint8_t* dst, Color bg) const {
  std::memset(dst, 0, static_cast<size_t>(w_) * h_ * 4);
  compositeRegion(bounds(), dst, bg);
}

void TileCanvas::compositeRegion(const RectI& region, uint8_t* dst, Color bg) const {
  RectI r = region.intersected(bounds());
  if (r.empty()) return;
  size_t n = static_cast<size_t>(r.w) * r.h;
  for (size_t i = 0; i < n; ++i) {
    dst[i * 4 + 0] = bg.r; dst[i * 4 + 1] = bg.g;
    dst[i * 4 + 2] = bg.b; dst[i * 4 + 3] = 255;
  }
  for (int ty = r.y / kTile; ty <= (r.bottom() - 1) / kTile; ++ty) {
    for (int tx = r.x / kTile; tx <= (r.right() - 1) / kTile; ++tx) {
      const uint8_t* tile = tilePixels(tx, ty);
      if (!tile) continue;
      RectI local = RectI::fromBounds(tx * kTile, ty * kTile, (tx + 1) * kTile, (ty + 1) * kTile)
                        .intersected(r);
      for (int gy = local.y; gy < local.bottom(); ++gy) {
        for (int gx = local.x; gx < local.right(); ++gx) {
          const uint8_t* s = tilePixel(tile, gx, gy);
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
        d[0] = bg.r; d[1] = bg.g; d[2] = bg.b; d[3] = 255;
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
