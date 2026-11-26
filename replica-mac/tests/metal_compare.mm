// metal_compare.mm — oráculo GPU vs CPU de la composición (gate F4).
// Compara los mismos 8 modos de mezcla en ambos caminos y cuenta píxeles fuera de tolerancia.
// Los escenarios corren sobre el mismo compositor para ejercitar la caché de texturas.
#import <Foundation/Foundation.h>

#include <cstdio>
#include <cmath>
#include <vector>

#include "core/CanvasRenderer.h"
#include "core/Document.h"
#import "ui/MetalCompositor.h"

static int g_failures = 0;

static void fill(Layer& layer, int x0, int y0, int w, int h, Color c) {
  for (int y = y0; y < y0 + h && y < (int)layer.pixels().bounds().h; ++y)
    for (int x = x0; x < x0 + w && x < (int)layer.pixels().bounds().w; ++x) layer.pixels().set(x, y, c);
}

static void paint(Document& doc) {
  const Color colors[8] = {{220, 40, 40, 255}, {40, 200, 90, 255}, {40, 80, 230, 255},
                           {240, 210, 40, 255}, {210, 50, 210, 255}, {30, 200, 220, 255},
                           {250, 140, 30, 255}, {160, 160, 160, 255}};
  doc.addLayer(LayerKind::Raster, "fondo");
  Layer& base = doc.layer(0);
  for (int y = 0; y < doc.height(); ++y)
    for (int x = 0; x < doc.width(); ++x) {
      float t = x / (float)doc.width();
      base.pixels().set(x, y, Color{uint8_t(40 + 150 * t), uint8_t(90 + 60 * (1 - t)),
                                    uint8_t(200 - 120 * t), 255});
    }
  const Blend modes[7] = {Blend::Multiply, Blend::Screen, Blend::Grayscale, Blend::Erase,
                          Blend::Normal,   Blend::Normal, Blend::Multiply};
  for (int i = 0; i < 7; ++i) {
    Layer* layer = doc.addLayer(LayerKind::Raster, "capa");
    layer->props().blend = modes[i];
    layer->props().opacity = 0.35f + 0.09f * i;
    Color c = colors[i];
    for (int y = 15 + (i % 3) * 90; y < 125 + (i % 3) * 90; y += 2)
      for (int x = 20 + i * 60; x < 150 + i * 60; ++x)
        if (x < doc.width()) layer->pixels().set(x, y, Color{c.r, c.g, c.b, uint8_t(120 + i * 15)});
  }
}

// Compone con ambas rutas sobre el mismo documento y estado de caché.
static void compare(MetalCompositor* compositor, Document& doc, RectI region, int outW, int outH,
                    const char* name) {
  std::vector<uint8_t> cpu(static_cast<size_t>(outW) * outH * 4);
  RenderOptions o;
  o.checkerSize = 12;
  renderDocumentRegion(doc, region, outW, outH, cpu.data(), o);

  MetalStats stats;
  CGImageRef gpuImage = [compositor createImageForDocument:doc region:region outW:outW outH:outH
                                                   options:o stats:&stats];
  if (!gpuImage) {
    std::printf("  %-22s GPU no compuso\n", name);
    ++g_failures;
    return;
  }
  std::vector<uint8_t> gpu(static_cast<size_t>(outW) * outH * 4);
  CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
  CGContextRef ctx = CGBitmapContextCreate(gpu.data(), outW, outH, 8, (size_t)outW * 4, space,
                                           kCGImageAlphaNoneSkipLast | kCGBitmapByteOrder32Big);
  CGContextDrawImage(ctx, CGRectMake(0, 0, outW, outH), gpuImage);
  CGContextRelease(ctx);
  CGColorSpaceRelease(space);
  CGImageRelease(gpuImage);

  size_t total = static_cast<size_t>(outW) * outH;
  size_t over = 0;
  int worst = 0;
  for (size_t i = 0; i < total; ++i) {
    int diff = 0;
    for (int c = 0; c < 3; ++c) {
      int d = std::abs((int)cpu[i * 4 + c] - (int)gpu[i * 4 + c]);
      if (d > diff) diff = d;
    }
    if (diff > worst) worst = diff;
    if (diff > 1) ++over;
  }
  double ratio = 1.0 - over / (double)total;
  std::printf("  %-22s %.4f%% dentro de 1/255 (peor %d, %zu fuera)\n", name, ratio * 100.0, worst,
              over);
  if (ratio < 0.999 || worst > 3) {
    ++g_failures;
    if (getenv("CSP_CMP_DUMP")) {
      for (size_t i = 0; i < total && i < 8; ++i)
        std::printf("    %zu cpu=%d,%d,%d gpu=%d,%d,%d\n", i, cpu[i * 4], cpu[i * 4 + 1],
                    cpu[i * 4 + 2], gpu[i * 4], gpu[i * 4 + 1], gpu[i * 4 + 2]);
    }
  }
}

int main() {
  @autoreleasepool {
    if (![MetalCompositor isSupported]) {
      std::printf("Metal no disponible: se omite\n");
      return 0;
    }
    MetalCompositor* compositor = [MetalCompositor shared];
    if (!compositor) {
      std::printf("Metal no inicializable: se omite\n");
      return 0;
    }
    const int w = 640, h = 420;
    Document doc(w, h, false);
    paint(doc);

    compare(compositor, doc, RectI{0, 0, w, h}, w, h, "8 modos");
    // Cache caliente: sólo cambia una capa.
    fill(doc.layer(4), 300, 200, 90, 60, Color{20, 20, 20, 200});
    compare(compositor, doc, RectI{0, 0, w, h}, w, h, "cache caliente");
    // Región parcial y reescalada (zoom 62 % aproximado).
    compare(compositor, doc, RectI{120, 60, 300, 220}, 186, 137, "region parcial");

    // Pila: quitar una capa y añadir otra puede reciclar la dirección.
    doc.takeLayer(3);
    Layer* fresh = doc.addLayer(LayerKind::Raster, "nueva");
    fresh->props().opacity = 0.7f;
    fill(*fresh, 40, 40, 200, 160, Color{10, 240, 160, 220});
    compare(compositor, doc, RectI{0, 0, w, h}, w, h, "capa reciclada");

    // Capas ocultas, vacías y opacidad cero no deben aportar.
    doc.layer(1).props().visible = false;
    doc.addLayer(LayerKind::Raster, "vacia");
    doc.addLayer(LayerKind::Raster, "invisible")->props().opacity = 0.0f;
    compare(compositor, doc, RectI{0, 0, w, h}, w, h, "ocultas y vacias");

    // Arriba del límite el compositor debe ceder el paso a la CPU.
    while ((int)doc.layerCount() <= MetalCompositorMaxLayers) doc.addLayer(LayerKind::Raster, "x");
    MetalStats stats;
    CGImageRef overflow = [compositor createImageForDocument:doc region:RectI{0, 0, w, h} outW:w
                                                         outH:h options:RenderOptions() stats:&stats];
    std::printf("  %-22s %s\n", "exceso de capas", overflow ? "compuso (se esperaba nil)" : "nil");
    if (overflow) {
      CGImageRelease(overflow);
      ++g_failures;
    }

    std::printf(g_failures ? "metal_compare: %d fallos\n" : "metal_compare: OK\n", g_failures);
    return g_failures ? 1 : 0;
  }
}
