#include "StrokeBuffer.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "ColorMath.h"
#include "TextureAtlas.h"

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
  smear_ = Color{0, 0, 0, 0};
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

uint8_t StrokeBuffer::coverageAt(int gx, int gy) const {
  int tx = gx / kTile, ty = gy / kTile;
  auto it = tiles_.find(std::make_pair(tx, ty));
  if (it == tiles_.end()) return 0;
  return it->second.coverage[static_cast<size_t>(gy % kTile) * kTile + (gx % kTile)];
}

Color StrokeBuffer::sampleAt(int gx, int gy) const {
  if (!canvas_) return Color{0, 0, 0, 0};
  int tx = gx / kTile, ty = gy / kTile;
  int lx = gx % kTile, ly = gy % kTile;
  auto it = tiles_.find(std::make_pair(tx, ty));
  if (it != tiles_.end()) {
    const Tile& tile = it->second;
    size_t index = static_cast<size_t>(ly) * kTile + lx;
    const uint8_t* orig = tile.original.data() + index * 4;
    Color base{orig[0], orig[1], orig[2], orig[3]};
    if (tile.tint.empty()) return base;
    const uint8_t* t = tile.tint.data() + index * 3;
    float f = tile.coverage[index] / 255.0f;
    return Color{colormath::lerp(base.r, t[0], f), colormath::lerp(base.g, t[1], f),
                 colormath::lerp(base.b, t[2], f), base.a};
  }
  int ctx, cty, offX, offY;
  mapTile(tx, ty, ctx, cty, offX, offY);
  const uint8_t* p = canvas_->tilePixels(ctx, cty);
  if (!p) return Color{0, 0, 0, 0};
  const uint8_t* src = p + canvasIndex(offX, offY, lx, ly) * 4;
  return Color{src[0], src[1], src[2], src[3]};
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

  bool smudge = brush.mode == Blend::Smudge;
  if (smudge) {
    // Arrastra el color que hay bajo la punta, promediando cinco muestras.
    Color pick = sampleAt(static_cast<int>(x), static_cast<int>(y));
    // Promedio ponderado por alfa: los huecos transparentes no oscurecen el color.
    float wr = pick.r * static_cast<float>(pick.a);
    float wg = pick.g * static_cast<float>(pick.a);
    float wb = pick.b * static_cast<float>(pick.a);
    float wsum = static_cast<float>(pick.a);
    // Cinco muestras con el centro ponderado doble: arrastre más fino y direccional.
    for (int k = 0; k < 4; ++k) {
      float ox = (k == 0 ? -0.35f : k == 1 ? 0.35f : 0.0f) * radius;
      float oy = (k == 2 ? -0.35f : k == 3 ? 0.35f : 0.0f) * radius;
      Color other = sampleAt(static_cast<int>(x + ox), static_cast<int>(y + oy));
      float w = static_cast<float>(other.a);
      wr += other.r * w; wg += other.g * w; wb += other.b * w;
      wsum += w;
    }
    wr += pick.r * static_cast<float>(pick.a);
    wg += pick.g * static_cast<float>(pick.a);
    wb += pick.b * static_cast<float>(pick.a);
    float total = wsum + static_cast<float>(pick.a);
    if (total > 1.0f) {
      pick.r = static_cast<uint8_t>(wr / total);
      pick.g = static_cast<uint8_t>(wg / total);
      pick.b = static_cast<uint8_t>(wb / total);
    }
    pick.a = static_cast<uint8_t>(wsum / 4.0f);  // pigmento medio bajo la punta
    float k = 0.55f + 0.45f * std::max(0.0f, std::min(1.0f, brush.smudgePickup));
    if (pick.a > 8) {
      if (smear_.a == 0) smear_ = pick;
      smear_.r = colormath::lerp(smear_.r, pick.r, k);
      smear_.g = colormath::lerp(smear_.g, pick.g, k);
      smear_.b = colormath::lerp(smear_.b, pick.b, k);
      smear_.a = 240;
    } else if (smear_.a == 0) {
      smear_ = brush.color;  // sin pigmento debajo: usa el color del pincel
      smear_.a = 240;
    }
  }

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
      if (smudge && tile.tint.empty()) {
        tile.tint.assign(kPixels * 3, 0);
        for (size_t i = 0; i < kPixels; ++i) {
          tile.tint[i * 3 + 0] = tile.original[i * 4 + 0];
          tile.tint[i * 3 + 1] = tile.original[i * 4 + 1];
          tile.tint[i * 3 + 2] = tile.original[i * 4 + 2];
        }
      }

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
          if (clip_) {
            uint8_t m = clip_->get(tx * kTile + lx, ty * kTile + ly).a;
            if (m == 0) continue;
            if (m < 255) cov *= m / 255.0f;
          }
          if (brush.grain > 0.0f)
            cov = TextureAtlas::shared().modulate(cov, tx * kTile + lx, ty * kTile + ly,
                                                  brush.grain);
          size_t index = static_cast<size_t>(ly) * kTile + lx;
          uint8_t v = colormath::toByte(cov);
          if (smudge) {
            uint8_t* tint = tile.tint.data() + index * 3;
            float f = std::min(1.0f, std::max(0.25f, cov * 2.5f));
            // Píxel aún virgen: parte del color original, no de negro.
            tint[0] = colormath::lerp(tint[0], smear_.r, f);
            tint[1] = colormath::lerp(tint[1], smear_.g, f);
            tint[2] = colormath::lerp(tint[2], smear_.b, f);
          }
          if (brush.buildup)
            tile.coverage[index] = static_cast<uint8_t>(
                std::min(255, tile.coverage[index] + v));
          else if (v > tile.coverage[index])
            tile.coverage[index] = v;
        }
      }
    }
  }
  return touched;
}

void StrokeBuffer::spread(float wetness) {
  int gx0 = 1 << 30, gy0 = 1 << 30, gx1 = -1, gy1 = -1;
  for (const auto& entry : tiles_) {
    const Tile& tile = entry.second;
    if (tile.dx1 <= tile.dx0) continue;
    gx0 = std::min(gx0, entry.first.first * kTile + tile.dx0);
    gy0 = std::min(gy0, entry.first.second * kTile + tile.dy0);
    gx1 = std::max(gx1, entry.first.first * kTile + tile.dx1);
    gy1 = std::max(gy1, entry.first.second * kTile + tile.dy1);
  }
  if (gx1 <= gx0) return;

  auto at = [&](int gx, int gy) -> uint8_t* {
    auto it = tiles_.find(std::make_pair(gx / kTile, gy / kTile));
    if (it == tiles_.end()) return nullptr;
    int lx = gx % kTile, ly = gy % kTile;
    if (lx < it->second.dx0 || lx >= it->second.dx1 || ly < it->second.dy0 || ly >= it->second.dy1)
      return nullptr;
    return &it->second.coverage[static_cast<size_t>(ly) * kTile + lx];
  };

  int w = gx1 - gx0, h = gy1 - gy0;
  std::vector<uint8_t> src(static_cast<size_t>(w) * h, 0), dst(src.size(), 0);
  for (int y = 0; y < h; ++y)
    for (int x = 0; x < w; ++x) {
      src[static_cast<size_t>(y) * w + x] = coverageAt(gx0 + x, gy0 + y);
    }

  int radius = 1 + static_cast<int>(wetness * 2.0f);
  auto pass = [&](bool horizontal) {
    for (int y = 0; y < h; ++y) {
      for (int x = 0; x < w; ++x) {
        int sum = 0, n = 0;
        for (int k = -radius; k <= radius; ++k) {
          int sx = horizontal ? x + k : x, sy = horizontal ? y : y + k;
          if (sx < 0 || sy < 0 || sx >= w || sy >= h) continue;
          sum += src[static_cast<size_t>(sy) * w + sx];
          ++n;
        }
        dst[static_cast<size_t>(y) * w + x] = static_cast<uint8_t>(sum / std::max(1, n));
      }
    }
    src.swap(dst);
  };
  pass(true);
  pass(false);

  for (int y = 0; y < h; ++y)
    for (int x = 0; x < w; ++x) {
      uint8_t* p = at(gx0 + x, gy0 + y);
      if (!p) continue;
      size_t i = static_cast<size_t>(y) * w + x;
      // Realce alrededor del difuminado: el borde gana cobertura, el centro se aclara.
      float v = src[i] + (src[i] - *p) * 0.38f * wetness;
      *p = static_cast<uint8_t>(std::max(0.0f, std::min(255.0f, v)));
    }
}

void StrokeBuffer::flush(TileCanvas& canvas, const Brush& brush) {
  if (brush.wetness > 0.0f) spread(brush.wetness);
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
        Color paint = brush.color;
        Blend mode = brush.mode;
        if (brush.mode == Blend::Smudge) {
          if (tile.tint.empty()) continue;
          const uint8_t* t = tile.tint.data() + index * 3;
          paint = Color{t[0], t[1], t[2], smear_.a};

          mode = Blend::Normal;
        }
        Color out = colormath::blendOver(base, paint, cov / 255.0f, mode);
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
