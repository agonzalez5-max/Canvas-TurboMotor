#include "StrokeBuffer.h"

#include <algorithm>
#include <cmath>
#include <cstring>

#include "ColorMath.h"

namespace {
constexpr size_t kPixels = static_cast<size_t>(StrokeBuffer::kTile) * StrokeBuffer::kTile;
constexpr size_t kBytes = kPixels * 4;
constexpr int kRatio = TileCanvas::kTile / StrokeBuffer::kTile;  // 64 divide a 256

// Cada baldosa de trazo cae dentro de una baldosa del lienzo (sin cruzar bordes).
inline void mapTile(int tx, int ty, int& ctx, int& cty, int& offX, int& offY) {
  ctx = tx / kRatio;
  cty = ty / kRatio;
  offX = (tx % kRatio) * StrokeBuffer::kTile;
  offY = (ty % kRatio) * StrokeBuffer::kTile;
}

inline size_t canvasIndex(int offX, int offY, int lx, int ly) {
  return static_cast<size_t>(offY + ly) * TileCanvas::kTile + (offX + lx);
}
}

void StrokeBuffer::begin(TileCanvas& canvas) {
  canvas_ = &canvas;
  tiles_.clear();
}

void StrokeBuffer::capture(TileCanvas& canvas, int tx, int ty, Tile& tile) {
  int ctx, cty, offX, offY;
  mapTile(tx, ty, ctx, cty, offX, offY);
  const uint8_t* src = canvas.tilePixels(ctx, cty);
  tile.original.resize(kBytes);
  if (src) {
    for (int row = 0; row < kTile; ++row) {
      std::memcpy(tile.original.data() + row * kTile * 4,
                  src + (static_cast<size_t>(offY + row) * TileCanvas::kTile + offX) * 4,
                  kTile * 4);
    }
  } else {
    std::memset(tile.original.data(), 0, kBytes);
  }
  tile.coverage.assign(kPixels, 0);
  tile.applied.assign(kPixels, 0);
  tile.captured = true;
  canvas.notifyTileWillChange(ctx, cty);
}

RectI StrokeBuffer::dab(const TipProfile& tip, const Brush& brush, float x, float y, float radius,
                        float roundness, float angle, float alpha, uint32_t seed) {
  if (!canvas_ || radius <= 0.0f || alpha <= 0.0f) return RectI{};

  float bound = radius * (brush.tip == TipShape::Square ? 1.42f : 1.05f) + 1.0f;
  RectI touched = RectI::fromBounds(static_cast<int>(std::floor(x - bound)),
                                    static_cast<int>(std::floor(y - bound)),
                                    static_cast<int>(std::ceil(x + bound)),
                                    static_cast<int>(std::ceil(y + bound)))
                      .intersected(canvas_->bounds());
  if (touched.empty()) return RectI{};

  float c = std::cos(angle), s = std::sin(angle);
  float rr = std::max(0.05f, std::min(1.0f, roundness));

  int tx0 = touched.x / kTile, tx1 = (touched.right() - 1) / kTile;
  int ty0 = touched.y / kTile, ty1 = (touched.bottom() - 1) / kTile;

  for (int ty = ty0; ty <= ty1; ++ty) {
    for (int tx = tx0; tx <= tx1; ++tx) {
      auto key = std::make_pair(tx, ty);
      auto it = tiles_.find(key);
      if (it == tiles_.end()) {
        Tile fresh;
        capture(*canvas_, tx, ty, fresh);
        it = tiles_.emplace(key, std::move(fresh)).first;
      }
      Tile& tile = it->second;

      RectI local = RectI{tx * kTile, ty * kTile, kTile, kTile}.intersected(touched);
      int lx0 = local.x - tx * kTile, ly0 = local.y - ty * kTile;
      int lx1 = lx0 + local.w, ly1 = ly0 + local.h;
      tile.dx0 = std::min(tile.dx0, lx0);
      tile.dy0 = std::min(tile.dy0, ly0);
      tile.dx1 = std::max(tile.dx1, lx1);
      tile.dy1 = std::max(tile.dy1, ly1);

      for (int ly = ly0; ly < ly1; ++ly) {
        float dy = (ty * kTile + ly + 0.5f) - y;
        for (int lx = lx0; lx < lx1; ++lx) {
          float dx = (tx * kTile + lx + 0.5f) - x;
          // Coordenadas locales de la punta, rotadas y con redondez.
          float ex = (dx * c + dy * s) / rr;
          float ey = -dx * s + dy * c;
          float ux = ex / radius;
          float vy = ey / radius;
          if (std::abs(ux) >= 1.0f || std::abs(vy) >= 1.0f) continue;
          float cov = tipSample(tip, brush.tip, ux, vy, brush.tipTexture, seed) * alpha;
          if (cov <= 0.0008f) continue;
          size_t index = static_cast<size_t>(ly) * kTile + lx;
          uint8_t v = colormath::toByte(cov);
          if (v > tile.coverage[index]) tile.coverage[index] = v;
        }
      }
    }
  }
  return touched;
}

void StrokeBuffer::flush(TileCanvas& canvas, const Brush& brush) {
  for (auto& entry : tiles_) {
    int tx = entry.first.first, ty = entry.first.second;
    Tile& tile = entry.second;
    if (tile.dx1 <= tile.dx0) continue;
    int ctx, cty, offX, offY;
    mapTile(tx, ty, ctx, cty, offX, offY);
    uint8_t* dst = canvas.tilePixels(ctx, cty, true);
    if (!dst) continue;

    for (int ly = tile.dy0; ly < tile.dy1; ++ly) {
      for (int lx = tile.dx0; lx < tile.dx1; ++lx) {
        size_t index = static_cast<size_t>(ly) * kTile + lx;
        uint8_t cov = tile.coverage[index];
        uint8_t applied = tile.applied[index];
        if (cov == applied || cov == 0) continue;

        int gx = tx * kTile + lx, gy = ty * kTile + ly;
        if (gx >= canvas.width() || gy >= canvas.height()) continue;

        const uint8_t* orig = tile.original.data() + index * 4;
        Color base{orig[0], orig[1], orig[2], orig[3]};
        Color out = colormath::blendOver(base, brush.color, cov / 255.0f, brush.mode);
        uint8_t* p = dst + canvasIndex(offX, offY, lx, ly) * 4;
        p[0] = out.r; p[1] = out.g; p[2] = out.b; p[3] = out.a;
        tile.applied[index] = cov;
      }
    }
    canvas.markDirty(RectI{tx * kTile + tile.dx0, ty * kTile + tile.dy0,
                           tile.dx1 - tile.dx0, tile.dy1 - tile.dy0});
    tile.dx0 = kTile; tile.dy0 = kTile; tile.dx1 = -1; tile.dy1 = -1;
  }
}

void StrokeBuffer::finish(TileCanvas& canvas, const Brush& brush) {
  flush(canvas, brush);
  tiles_.clear();
  canvas_ = nullptr;
}

void StrokeBuffer::restore(TileCanvas& canvas) {
  for (auto& entry : tiles_) {
    int tx = entry.first.first, ty = entry.first.second;
    Tile& tile = entry.second;
    int ctx, cty, offX, offY;
    mapTile(tx, ty, ctx, cty, offX, offY);
    uint8_t* dst = canvas.tilePixels(ctx, cty, true);
    if (!dst) continue;
    for (int row = 0; row < kTile; ++row) {
      std::memcpy(dst + (static_cast<size_t>(offY + row) * TileCanvas::kTile + offX) * 4,
                  tile.original.data() + row * kTile * 4, kTile * 4);
    }
    tile.coverage.assign(kPixels, 0);
    tile.applied.assign(kPixels, 0);
    tile.dx0 = kTile; tile.dy0 = kTile; tile.dx1 = -1; tile.dy1 = -1;
    canvas.markDirty(RectI{tx * kTile, ty * kTile, kTile, kTile});
  }
}

void StrokeBuffer::revert(TileCanvas& canvas) {
  restore(canvas);
  tiles_.clear();
  canvas_ = nullptr;
}
