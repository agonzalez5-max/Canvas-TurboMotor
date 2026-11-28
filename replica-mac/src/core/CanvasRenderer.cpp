#include "CanvasRenderer.h"

#include "Document.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "ColorMath.h"

namespace {

struct CanvasSource {
  const TileCanvas& canvas;
  // Compone la capa sobre el fondo ya opaco.
  Color pixelOver(int x, int y, Color bg) const {
    return colormath::blendOver(bg, canvas.get(x, y), 1.0f, Blend::Normal);
  }
  RectI bounds() const { return canvas.bounds(); }
};

struct DocumentSource {
  const Document& doc;
  RectI document{};
  int first = 0;
  int last = 1 << 30;
  // Compone toda la pila sobre el fondo: los modos se aplican contra el papel,
  // no contra el negro transparente.
  Color pixelOver(int x, int y, Color bg) const {
    int a = std::max(0, first);
    int z = std::min(last, static_cast<int>(doc.layerCount()));
    Color acc = bg;
    for (int i = a; i < z; ++i) acc = doc.layer(i).composePixel(x, y, acc);
    return acc;
  }
  RectI bounds() const { return document; }
};

inline void put(uint8_t* d, uint8_t r, uint8_t g, uint8_t b) {
  d[0] = r; d[1] = g; d[2] = b; d[3] = 255;
}

}  // namespace

template <class Source>
void renderImpl(const Source& src, RectI region, int outW, int outH, uint8_t* dst,
                const RenderOptions& o) {
  if (outW <= 0 || outH <= 0 || region.empty()) return;
  const float scale = static_cast<float>(outH) / region.h;
  const int samplesPerAxis = scale < 0.5f ? 2 : 1;
  const float footprint = 1.0f / std::max(scale, 0.0001f);
  RectI bounds = src.bounds();

  for (int oy = 0; oy < outH; ++oy) {
    float cy = region.y + (oy + 0.5f) / scale;
    for (int ox = 0; ox < outW; ++ox) {
      float cx = region.x + (ox + 0.5f) / scale;
      uint8_t* d = dst + (static_cast<size_t>(oy) * outW + ox) * 4;

      int ix = static_cast<int>(std::floor(cx));
      int iy = static_cast<int>(std::floor(cy));
      if (ix < bounds.x || iy < bounds.y || ix >= bounds.right() || iy >= bounds.bottom()) {
        if (o.workspaceDots && o.dotSpacing > 1.0f) {
          float sx = std::fmod(static_cast<float>(ix) + 65536.0f, o.dotSpacing);
          float sy = std::fmod(static_cast<float>(iy) + 65536.0f, o.dotSpacing);
          if (sx < o.dotRadius && sy < o.dotRadius) {
            put(d, o.dot.r, o.dot.g, o.dot.b);
            continue;
          }
        }
        put(d, o.workspace.r, o.workspace.g, o.workspace.b);
        continue;
      }

      Color bg = o.paper;
      if (o.checkerboard) {
        int cell = std::max(2, o.checkerSize);
        bool odd = ((ix / cell) + (iy / cell)) & 1;
        bg = odd ? o.checkerDark : o.checkerLight;
      }

      float sr = 0, sg = 0, sb = 0;
      int n = 0;
      for (int sy = 0; sy < samplesPerAxis; ++sy) {
        int py = iy + static_cast<int>((sy + 0.5f) * footprint / samplesPerAxis);
        for (int sx = 0; sx < samplesPerAxis; ++sx) {
          int px = ix + static_cast<int>((sx + 0.5f) * footprint / samplesPerAxis);
          Color c = src.pixelOver(px, py, bg);
          sr += c.r;
          sg += c.g;
          sb += c.b;
          ++n;
        }
      }
      float inv = n > 0 ? 1.0f / n : 0.0f;
      put(d, static_cast<uint8_t>(std::lround(std::min(255.0f, sr * inv))),
          static_cast<uint8_t>(std::lround(std::min(255.0f, sg * inv))),
          static_cast<uint8_t>(std::lround(std::min(255.0f, sb * inv))));
    }
  }

  // Borde interior de 1 px de dispositivo.
  if (o.drawBorder) {
    for (int ox = 0; ox < outW; ++ox) {
      for (int oy : {0, outH - 1}) {
        uint8_t* d = dst + (static_cast<size_t>(oy) * outW + ox) * 4;
        d[0] = static_cast<uint8_t>((d[0] * (255 - o.border.a) + o.border.r * o.border.a) / 255);
        d[1] = static_cast<uint8_t>((d[1] * (255 - o.border.a) + o.border.g * o.border.a) / 255);
        d[2] = static_cast<uint8_t>((d[2] * (255 - o.border.a) + o.border.b * o.border.a) / 255);
      }
    }
    for (int oy = 0; oy < outH; ++oy) {
      for (int ox : {0, outW - 1}) {
        uint8_t* d = dst + (static_cast<size_t>(oy) * outW + ox) * 4;
        d[0] = static_cast<uint8_t>((d[0] * (255 - o.border.a) + o.border.r * o.border.a) / 255);
        d[1] = static_cast<uint8_t>((d[1] * (255 - o.border.a) + o.border.g * o.border.a) / 255);
        d[2] = static_cast<uint8_t>((d[2] * (255 - o.border.a) + o.border.b * o.border.a) / 255);
      }
    }
  }
}

void renderCanvasRegion(const TileCanvas& canvas, RectI region, int outW, int outH, uint8_t* dst,
                        const RenderOptions& o) {
  renderImpl(CanvasSource{canvas}, region, outW, outH, dst, o);
}

void renderThumbnail(const TileCanvas& canvas, int maxW, int maxH, uint8_t* dst,
                     const RenderOptions& options, int* outW, int* outH) {
  int w = canvas.width(), h = canvas.height();
  float k = std::min(static_cast<float>(maxW) / w, static_cast<float>(maxH) / h);
  k = std::min(1.0f, k);
  *outW = std::max(1, static_cast<int>(w * k));
  *outH = std::max(1, static_cast<int>(h * k));

  RenderOptions o = options;
  o.checkerSize = 8;
  o.drawBorder = true;
  renderCanvasRegion(canvas, canvas.bounds(), *outW, *outH, dst, o);
}

void renderDocumentRegion(const Document& doc, RectI region, int outW, int outH, uint8_t* dst,
                          const RenderOptions& o) {
  renderImpl(DocumentSource{doc, doc.bounds()}, region, outW, outH, dst, o);
}

void renderDocumentRangeRegion(const Document& doc, int first, int last, RectI region, int outW,
                               int outH, uint8_t* dst, const RenderOptions& o) {
  renderImpl(DocumentSource{doc, doc.bounds(), first, last}, region, outW, outH, dst, o);
}

void renderDocumentThumbnail(const Document& doc, int maxW, int maxH, uint8_t* dst,
                             const RenderOptions& options, int* outW, int* outH) {
  int w = doc.width(), h = doc.height();
  float k = std::min(static_cast<float>(maxW) / w, static_cast<float>(maxH) / h);
  k = std::min(1.0f, k);
  *outW = std::max(1, static_cast<int>(w * k));
  *outH = std::max(1, static_cast<int>(h * k));

  RenderOptions o = options;
  o.checkerSize = 8;
  o.drawBorder = true;
  renderImpl(DocumentSource{doc, doc.bounds()}, doc.bounds(), *outW, *outH, dst, o);
}
