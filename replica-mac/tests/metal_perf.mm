// metal_perf.cpp — coste de composición GPU a 4000² con 8 capas.
// Mide la primera carga (subida completa) y el estado estable con una capa sucia.
#include <chrono>
#include <cstdio>
#include <vector>

#include "core/CanvasRenderer.h"
#include "core/Document.h"
#import "ui/MetalCompositor.h"

static double nowMs() {
  using clock = std::chrono::steady_clock;
  return std::chrono::duration<double, std::milli>(clock::now().time_since_epoch()).count();
}

int main() {
  @autoreleasepool {
    if (![MetalCompositor isSupported]) {
      std::printf("Metal no disponible: se omite\n");
      return 0;
    }
    MetalCompositor* compositor = [MetalCompositor shared];
    const int w = 4000, h = 4000, layers = 8;
    Document doc(w, h, false);
    for (int i = 0; i < layers; ++i) {
      Layer* l = doc.addLayer(LayerKind::Raster, "capa");
      l->props().opacity = 0.45f;
      l->props().blend = (Blend)(i % 5);
      for (int y = i * 40; y < h; y += 5)
        for (int x = i * 60; x < w; x += 7) l->pixels().set(x, y, Color{80, 120, 200, 160});
    }
    RenderOptions o;
    MetalStats stats;

    double t0 = nowMs();
    CGImageRef first = [compositor createImageForDocument:doc region:RectI{0, 0, w, h} outW:w
                                                     outH:h options:o stats:&stats];
    double cold = nowMs() - t0;
    if (!first) {
      std::printf("GPU no compuso\n");
      return 1;
    }
    CGImageRelease(first);

    Layer& active = doc.layer(3);
    double total = 0, worst = 0;
    const int frames = 20;
    for (int f = 0; f < frames; ++f) {
      for (int y = 500; y < 560; ++y)
        for (int x = 400 + f * 4; x < 500 + f * 4; ++x) active.pixels().set(x, y, Color{220, 60, 60, 255});
      double t = nowMs();
      CGImageRef img = [compositor createImageForDocument:doc region:RectI{0, 0, w, h} outW:w
                                                      outH:h options:o stats:&stats];
      double ms = nowMs() - t;
      if (img) CGImageRelease(img);
      total += ms;
      if (ms > worst) worst = ms;
    }
    double avg = total / frames;
    std::printf("metal_perf: primera %.1f ms · estable %.2f ms/frame (peor %.1f) · %d capas\n", cold,
                avg, worst, stats.layers);
    CGImageRef shot = [compositor createImageForDocument:doc region:RectI{0, 0, w, h} outW:w outH:h
                                                 options:o stats:&stats];
    if (shot) CGImageRelease(shot);
    return avg <= 16.6 ? 0 : 1;
  }
}
