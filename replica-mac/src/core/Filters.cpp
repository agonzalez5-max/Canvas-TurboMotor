// Filters.cpp — implementación de los filtros de píxel.
#include "Filters.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace {

struct RGBA {
  float r = 0, g = 0, b = 0, a = 0;
};

inline uint8_t clamp255(float v) {
  return static_cast<uint8_t>(std::lround(std::max(0.0f, std::min(255.0f, v))));
}

inline float luma(float r, float g, float b) { return 0.2126f * r + 0.7152f * g + 0.0722f * b; }

inline uint32_t hash(uint32_t x) {
  x ^= x >> 16;
  x *= 0x7feb352dU;
  x ^= x >> 15;
  x *= 0x846ca68bU;
  x ^= x >> 16;
  return x;
}

void blurAxis(std::vector<RGBA>& px, int w, int h, int radius, bool horizontal) {
  if (radius < 1) return;
  std::vector<RGBA> src = px;
  std::vector<float> weight(static_cast<size_t>(radius) * 2 + 1);
  float sum = 0.0f;
  for (int i = -radius; i <= radius; ++i) {
    float v = std::exp(-(i * i) / (2.0f * radius * radius * 0.35f));
    weight[static_cast<size_t>(i + radius)] = v;
    sum += v;
  }
  for (float& v : weight) v /= sum;

  int lines = horizontal ? h : w;
  int span = horizontal ? w : h;
  for (int l = 0; l < lines; ++l) {
    for (int i = 0; i < span; ++i) {
      float r = 0, g = 0, b = 0, a = 0;
      for (int k = -radius; k <= radius; ++k) {
        int j = std::max(0, std::min(span - 1, i + k));
        const RGBA& s = horizontal ? src[static_cast<size_t>(l) * w + j]
                                   : src[static_cast<size_t>(j) * w + l];
        float f = weight[static_cast<size_t>(k + radius)];
        float sa = s.a / 255.0f;
        // Premultiplica para que el halo no arrastre color de píxeles vacíos.
        r += s.r * sa * f;
        g += s.g * sa * f;
        b += s.b * sa * f;
        a += s.a * f;
      }
      float na = a / 255.0f;
      RGBA& d = horizontal ? px[static_cast<size_t>(l) * w + i]
                           : px[static_cast<size_t>(i) * w + l];
      d.a = std::max(0.0f, std::min(255.0f, a));
      if (na > 0.0001f) {
        d.r = std::max(0.0f, std::min(255.0f, r / na));
        d.g = std::max(0.0f, std::min(255.0f, g / na));
        d.b = std::max(0.0f, std::min(255.0f, b / na));
      } else {
        d.r = d.g = d.b = 0;
      }
    }
  }
}

void toHsv(float r, float g, float b, float& h, float& s, float& v) {
  r /= 255.0f;
  g /= 255.0f;
  b /= 255.0f;
  float mx = std::max({r, g, b}), mn = std::min({r, g, b});
  float d = mx - mn;
  v = mx;
  s = mx <= 0.0f ? 0.0f : d / mx;
  if (d <= 0.0f) {
    h = 0.0f;
  } else if (mx == r) {
    h = std::fmod((g - b) / d, 6.0f);
  } else if (mx == g) {
    h = (b - r) / d + 2.0f;
  } else {
    h = (r - g) / d + 4.0f;
  }
  h *= 60.0f;
  if (h < 0.0f) h += 360.0f;
}

void fromHsv(float h, float s, float v, float& r, float& g, float& b) {
  h = std::fmod(h, 360.0f);
  if (h < 0.0f) h += 360.0f;
  float c = v * s;
  float x = c * (1.0f - std::fabs(std::fmod(h / 60.0f, 2.0f) - 1.0f));
  float m = v - c;
  float rr = 0, gg = 0, bb = 0;
  if (h < 60) { rr = c; gg = x; }
  else if (h < 120) { rr = x; gg = c; }
  else if (h < 180) { gg = c; bb = x; }
  else if (h < 240) { gg = x; bb = c; }
  else if (h < 300) { rr = x; bb = c; }
  else { rr = c; bb = x; }
  r = (rr + m) * 255.0f;
  g = (gg + m) * 255.0f;
  b = (bb + m) * 255.0f;
}

}  // namespace

RectI applyFilter(TileCanvas& canvas, RectI region, FilterKind kind, const FilterParams& p,
                  const TileCanvas* clip) {
  RectI r = region.intersected(canvas.bounds());
  if (r.empty()) return RectI{};

  const int w = r.w, h = r.h;
  std::vector<RGBA> px(static_cast<size_t>(w) * h);
  for (int y = 0; y < h; ++y)
    for (int x = 0; x < w; ++x) {
      Color c = canvas.get(r.x + x, r.y + y);
      px[static_cast<size_t>(y) * w + x] =
          RGBA{static_cast<float>(c.r), static_cast<float>(c.g), static_cast<float>(c.b),
               static_cast<float>(c.a)};
    }

  RectI touched = r;
  switch (kind) {
    case FilterKind::Blur: {
      int radius = std::max(1, static_cast<int>(std::lround(p.a)));
      for (int pass = 0; pass < 3; ++pass) {
        blurAxis(px, w, h, radius, true);
        blurAxis(px, w, h, radius, false);
      }
      break;
    }
    case FilterKind::Sharpen: {
      std::vector<RGBA> blurred = px;
      int radius = std::max(1, static_cast<int>(std::lround(std::max(1.0f, p.a))));
      blurAxis(blurred, w, h, radius, true);
      blurAxis(blurred, w, h, radius, false);
      float amount = std::max(0.0f, p.b <= 0.0f ? 0.8f : p.b);
      for (size_t i = 0; i < px.size(); ++i) {
        px[i].r = px[i].r + (px[i].r - blurred[i].r) * amount;
        px[i].g = px[i].g + (px[i].g - blurred[i].g) * amount;
        px[i].b = px[i].b + (px[i].b - blurred[i].b) * amount;
      }
      break;
    }
    case FilterKind::Noise: {
      float amount = std::max(0.0f, p.a);
      for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
          size_t i = static_cast<size_t>(y) * w + x;
          if (px[i].a == 0) continue;
          uint32_t n = hash(p.seed + static_cast<uint32_t>(i) * 2654435761U);
          float d = (static_cast<float>(n & 0xffff) / 65535.0f - 0.5f) * 2.0f * amount;
          px[i].r += d;
          px[i].g += d;
          px[i].b += d;
        }
      break;
    }
    case FilterKind::Threshold: {
      float level = p.a <= 0.0f ? 128.0f : p.a;
      for (RGBA& q : px) {
        if (q.a == 0) continue;
        float v = luma(q.r, q.g, q.b) >= level ? 255.0f : 0.0f;
        q.r = q.g = q.b = v;
      }
      break;
    }
    case FilterKind::Levels: {
      float black = std::min(254.0f, std::max(0.0f, p.a));
      float white = std::max(black + 1.0f, std::min(255.0f, p.b <= 0.0f ? 255.0f : p.b));
      float gamma = std::max(0.05f, p.c);
      for (RGBA& q : px) {
        float ch[3] = {q.r, q.g, q.b};
        for (float& v : ch) {
          float t = std::max(0.0f, std::min(1.0f, (v - black) / (white - black)));
          v = std::pow(t, 1.0f / gamma) * 255.0f;
        }
        q.r = ch[0];
        q.g = ch[1];
        q.b = ch[2];
      }
      break;
    }
    case FilterKind::HueSaturation: {
      float shift = p.a;                            // grados
      float sat = 1.0f + p.b;                       // -1..1
      float light = p.c;                            // multiplicador
      for (RGBA& q : px) {
        if (q.a == 0) continue;
        float hh, ss, vv;
        toHsv(q.r, q.g, q.b, hh, ss, vv);
        hh += shift;
        ss = std::max(0.0f, std::min(1.0f, ss * sat));
        vv = std::max(0.0f, std::min(255.0f, vv * light));
        fromHsv(hh, ss, vv, q.r, q.g, q.b);
      }
      break;
    }
    case FilterKind::Sepia: {
      float mix = p.b <= 0.0f ? 1.0f : std::min(1.0f, p.b);
      for (RGBA& q : px) {
        if (q.a == 0) continue;
        float rr = 0.393f * q.r + 0.769f * q.g + 0.189f * q.b;
        float gg = 0.349f * q.r + 0.686f * q.g + 0.168f * q.b;
        float bb = 0.272f * q.r + 0.534f * q.g + 0.131f * q.b;
        q.r += (rr - q.r) * mix;
        q.g += (gg - q.g) * mix;
        q.b += (bb - q.b) * mix;
      }
      break;
    }
    case FilterKind::Pixelate: {
      int block = std::max(1, static_cast<int>(std::lround(p.a)));
      for (int y = 0; y < h; y += block)
        for (int x = 0; x < w; x += block) {
          float rsum = 0, gsum = 0, bsum = 0, asum = 0, n = 0;
          for (int yy = y; yy < std::min(h, y + block); ++yy)
            for (int xx = x; xx < std::min(w, x + block); ++xx) {
              const RGBA& s = px[static_cast<size_t>(yy) * w + xx];
              float sa = s.a / 255.0f;
              rsum += s.r * sa;
              gsum += s.g * sa;
              bsum += s.b * sa;
              asum += s.a;
              n += 1.0f;
            }
          float na = asum / n / 255.0f;
          float rr = na > 0.0001f ? rsum / n / na : 0.0f;
          float gg = na > 0.0001f ? gsum / n / na : 0.0f;
          float bb = na > 0.0001f ? bsum / n / na : 0.0f;
          for (int yy = y; yy < std::min(h, y + block); ++yy)
            for (int xx = x; xx < std::min(w, x + block); ++xx) {
              RGBA& d = px[static_cast<size_t>(yy) * w + xx];
              d = RGBA{rr, gg, bb, asum / n};
            }
        }
      break;
    }
  }

  for (int y = 0; y < h; ++y)
    for (int x = 0; x < w; ++x) {
      const RGBA& q = px[static_cast<size_t>(y) * w + x];
      int cx = r.x + x, cy = r.y + y;
      float t = 1.0f;
      if (clip) t = clip->get(cx, cy).a / 255.0f;
      if (t <= 0.0f) continue;
      Color before = canvas.get(cx, cy);
      Color after;
      if (q.a <= 0.0f) {
        after = Color{0, 0, 0, 0};
      } else {
        after = Color{clamp255(q.r), clamp255(q.g), clamp255(q.b), clamp255(q.a)};
      }
      if (t < 1.0f) {
        after.r = static_cast<uint8_t>(std::lround(before.r + (after.r - before.r) * t));
        after.g = static_cast<uint8_t>(std::lround(before.g + (after.g - before.g) * t));
        after.b = static_cast<uint8_t>(std::lround(before.b + (after.b - before.b) * t));
        after.a = static_cast<uint8_t>(std::lround(before.a + (after.a - before.a) * t));
      }
      if (after.r != before.r || after.g != before.g || after.b != before.b ||
          after.a != before.a)
        canvas.set(cx, cy, after);
    }
  return touched;
}
