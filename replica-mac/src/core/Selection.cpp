// Selection.cpp — operaciones de máscara de selección.
#include "Selection.h"

#include <algorithm>
#include <cmath>
#include <deque>

namespace {

inline uint8_t toByte(float v) {
  return static_cast<uint8_t>(std::lround(std::max(0.0f, std::min(1.0f, v)) * 255.0f));
}

// Cobertura de un píxel por muestreo 4×4 dentro del polígono (borde suave).
float coverage(const std::vector<PointI>& pts, int x, int y) {
  if (pts.size() < 3) return 0.0f;
  int hits = 0;
  for (int sy = 0; sy < 4; ++sy) {
    float py = y + (sy + 0.5f) / 4.0f;
    for (int sx = 0; sx < 4; ++sx) {
      float px = x + (sx + 0.5f) / 4.0f;
      bool inside = false;
      for (size_t i = 0, j = pts.size() - 1; i < pts.size(); j = i++) {
        const PointI& a = pts[i];
        const PointI& b = pts[j];
        if ((a.y > py) != (b.y > py)) {
          float t = (py - a.y) / static_cast<float>(b.y - a.y);
          if (px < a.x + t * (b.x - a.x)) inside = !inside;
        }
      }
      if (inside) ++hits;
    }
  }
  return hits / 16.0f;
}

}  // namespace

void Selection::clear() {
  mask_ = TileCanvas(1, 1);
  active_ = false;
  bounds_ = RectI{};
}

uint8_t Selection::alphaAt(int x, int y) const {
  if (!active_) return 0;
  return mask_.get(x, y).a;
}

void Selection::ensureSize(RectI document) {
  if (mask_.width() == document.w && mask_.height() == document.h) return;
  TileCanvas fresh(std::max(1, document.w), std::max(1, document.h));
  if (active_) {
    for (int y = 0; y < std::min(document.h, mask_.height()); ++y)
      for (int x = 0; x < std::min(document.w, mask_.width()); ++x) {
        Color c = mask_.get(x, y);
        if (c.a) fresh.set(x, y, c);
      }
  }
  mask_ = std::move(fresh);
}

void Selection::recomputeBounds() {
  RectI b{};
  bool any = false;
  for (int y = 0; y < mask_.height(); ++y)
    for (int x = 0; x < mask_.width(); ++x) {
      if (mask_.get(x, y).a == 0) continue;
      if (!any) {
        b = RectI{x, y, 1, 1};
        any = true;
      } else {
        int x0 = std::min(b.x, x), y0 = std::min(b.y, y);
        int x1 = std::max(b.right(), x + 1), y1 = std::max(b.bottom(), y + 1);
        b = RectI::fromBounds(x0, y0, x1, y1);
      }
    }
  active_ = any;
  bounds_ = any ? b : RectI{};
}

void Selection::combine(const TileCanvas& other, SelectMode mode, RectI document) {
  ensureSize(document);
  active_ = true;
  RectI area = document.intersected(other.bounds());
  for (int y = area.y; y < area.bottom(); ++y)
    for (int x = area.x; x < area.right(); ++x) {
      uint8_t src = other.get(x, y).a;
      uint8_t dst = mask_.get(x, y).a;
      uint8_t out = dst;
      switch (mode) {
        case SelectMode::Replace: out = src; break;
        case SelectMode::Add: out = std::max(dst, src); break;
        case SelectMode::Subtract: out = static_cast<uint8_t>(dst * (255 - src) / 255); break;
        case SelectMode::Intersect: out = static_cast<uint8_t>(dst * src / 255); break;
      }
      mask_.set(x, y, Color{0, 0, 0, out});
    }
  recomputeBounds();
}

void Selection::setRect(RectI r, SelectMode mode) {
  RectI doc{0, 0, std::max(1, mask_.width()), std::max(1, mask_.height())};
  TileCanvas shape(std::max(1, doc.w), std::max(1, doc.h));
  RectI area = r.intersected(doc);
  for (int y = area.y; y < area.bottom(); ++y)
    for (int x = area.x; x < area.right(); ++x) shape.set(x, y, Color{0, 0, 0, 255});
  combine(shape, mode, doc);
}

void Selection::setPolygon(const std::vector<PointI>& points, SelectMode mode) {
  RectI doc{0, 0, std::max(1, mask_.width()), std::max(1, mask_.height())};
  TileCanvas shape(doc.w, doc.h);
  if (points.size() >= 3) {
    RectI area{};
    int x0 = points[0].x, y0 = points[0].y, x1 = x0, y1 = y0;
    for (const PointI& p : points) {
      x0 = std::min(x0, p.x);
      y0 = std::min(y0, p.y);
      x1 = std::max(x1, p.x + 1);
      y1 = std::max(y1, p.y + 1);
    }
    area = RectI::fromBounds(x0, y0, x1, y1).intersected(doc);
    for (int y = area.y; y < area.bottom(); ++y)
      for (int x = area.x; x < area.right(); ++x) {
        uint8_t a = toByte(coverage(points, x, y));
        if (a) shape.set(x, y, Color{0, 0, 0, a});
      }
  }
  combine(shape, mode, doc);
}

void Selection::setWand(const TileCanvas& source, int x, int y, float tolerance, SelectMode mode) {
  RectI doc{0, 0, std::max(1, mask_.width()), std::max(1, mask_.height())};
  TileCanvas shape(doc.w, doc.h);
  if (!source.bounds().intersected(RectI{x, y, 1, 1}).empty()) {
    Color seed = source.get(x, y);
    float tol = std::max(0.0f, tolerance) * 255.0f;
    std::vector<uint8_t> seen(static_cast<size_t>(doc.w) * doc.h, 0);
    std::deque<PointI> queue;
    queue.push_back(PointI{x, y});
    seen[static_cast<size_t>(y) * doc.w + x] = 1;
    while (!queue.empty()) {
      PointI p = queue.front();
      queue.pop_front();
      Color c = source.get(p.x, p.y);
      int d = std::max({std::abs(c.r - seed.r), std::abs(c.g - seed.g), std::abs(c.b - seed.b),
                        std::abs(c.a - seed.a)});
      // Suavizado: acepta hasta la tolerancia y desvanece en el borde.
      if (d > tol + 24.0f) continue;
      uint8_t a = d <= tol ? 255 : static_cast<uint8_t>(255.0f * (1.0f - (d - tol) / 24.0f));
      shape.set(p.x, p.y, Color{0, 0, 0, a});
      const int nx[4] = {1, -1, 0, 0};
      const int ny[4] = {0, 0, 1, -1};
      for (int k = 0; k < 4; ++k) {
        int qx = p.x + nx[k], qy = p.y + ny[k];
        if (qx < 0 || qy < 0 || qx >= doc.w || qy >= doc.h) continue;
        size_t i = static_cast<size_t>(qy) * doc.w + qx;
        if (seen[i]) continue;
        seen[i] = 1;
        queue.push_back(PointI{qx, qy});
      }
    }
  }
  combine(shape, mode, doc);
}

void Selection::setFromMask(const TileCanvas& mask) {
  ensureSize(mask.bounds());
  for (int y = 0; y < std::min(mask.height(), mask_.height()); ++y)
    for (int x = 0; x < std::min(mask.width(), mask_.width()); ++x) {
      uint8_t a = mask.get(x, y).a;
      mask_.set(x, y, Color{0, 0, 0, a});
    }
  recomputeBounds();
}

void Selection::selectAll(RectI document) {
  TileCanvas shape(std::max(1, document.w), std::max(1, document.h));
  for (int y = 0; y < shape.height(); ++y)
    for (int x = 0; x < shape.width(); ++x) shape.set(x, y, Color{0, 0, 0, 255});
  combine(shape, SelectMode::Replace, document);
}

void Selection::invert(RectI document) {
  ensureSize(document);
  if (!active_) {
    selectAll(document);
    return;
  }
  for (int y = 0; y < document.h; ++y)
    for (int x = 0; x < document.w; ++x) {
      uint8_t a = mask_.get(x, y).a;
      mask_.set(x, y, Color{0, 0, 0, static_cast<uint8_t>(255 - a)});
    }
  recomputeBounds();
}

void Selection::contract() {
  if (!active_) return;
  TileCanvas copy(mask_.width(), mask_.height());
  for (int y = 0; y < mask_.height(); ++y)
    for (int x = 0; x < mask_.width(); ++x) copy.set(x, y, mask_.get(x, y));
  for (int y = 0; y < mask_.height(); ++y)
    for (int x = 0; x < mask_.width(); ++x) {
      uint8_t a = copy.get(x, y).a;
      uint8_t n = 255;
      const int nx[4] = {1, -1, 0, 0};
      const int ny[4] = {0, 0, 1, -1};
      for (int k = 0; k < 4; ++k) {
        int qx = x + nx[k], qy = y + ny[k];
        uint8_t v = (qx < 0 || qy < 0 || qx >= mask_.width() || qy >= mask_.height())
                        ? 0
                        : copy.get(qx, qy).a;
        n = std::min(n, v);
      }
      mask_.set(x, y, Color{0, 0, 0, std::min(a, n)});
    }
  recomputeBounds();
}

void Selection::shift(int dx, int dy) {
  if (!active_) return;
  TileCanvas moved(mask_.width(), mask_.height());
  for (int y = 0; y < mask_.height(); ++y)
    for (int x = 0; x < mask_.width(); ++x) {
      int sx = x - dx, sy = y - dy;
      if (sx < 0 || sy < 0 || sx >= mask_.width() || sy >= mask_.height()) continue;
      Color c = mask_.get(sx, sy);
      if (c.a) moved.set(x, y, c);
    }
  mask_ = std::move(moved);
  recomputeBounds();
}

void Selection::resize(RectI document) {
  ensureSize(document);
  recomputeBounds();
}

std::vector<RectI> Selection::boundary(RectI region, int step) const {
  std::vector<RectI> out;
  if (!active_) return out;
  RectI area = region.intersected(RectI{0, 0, mask_.width(), mask_.height()}).intersected(bounds_);
  if (area.empty()) return out;
  step = std::max(1, step);
  const int nx[4] = {1, -1, 0, 0};
  const int ny[4] = {0, 0, 1, -1};
  for (int y = area.y; y < area.bottom(); y += step)
    for (int x = area.x; x < area.right(); x += step) {
      if (mask_.get(x, y).a < 128) continue;
      bool edge = false;
      for (int k = 0; k < 4 && !edge; ++k) {
        int qx = x + nx[k] * step, qy = y + ny[k] * step;
        if (qx < 0 || qy < 0 || qx >= mask_.width() || qy >= mask_.height())
          edge = true;
        else
          edge = mask_.get(qx, qy).a < 128;
      }
      if (edge) out.push_back(RectI{x, y, step, step});
    }
  return out;
}
