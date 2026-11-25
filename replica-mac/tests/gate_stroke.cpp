// gate_stroke.cpp — inspección de G3 a 800 %: trazo largo (10 s) con espaciado mínimo.
// Dibuja en tamaño de documento y amplía por vecino más cercano para ver "rosarios".
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

#include "core/BrushPresets.h"
#include "core/StrokeEngine.h"
#include "core/TileCanvas.h"

namespace {
constexpr int kW = 420;
constexpr int kH = 120;
constexpr int kZoom = 8;

void run(TileCanvas& canvas, const char* id, int row, uint32_t seed) {
  const BrushPreset* preset = brushPresetById(id);
  if (!preset) return;
  Brush b = preset->brush;
  b.color = Color{26, 58, 132, 255};
  b.spacing = 0.01f;
  b.scatter = 0.0f;
  b.angleJitter = 0.0f;
  StrokeEngine engine;
  engine.begin(canvas, b, seed);
  // 600 muestras = 10 s a 60 Hz.
  for (int i = 0; i < 600; ++i) {
    float t = i / 599.0f;
    engine.feedPoint(24.0f + t * (kW - 48.0f),
                     row * kH * 0.5f + kH * 0.32f + std::sin(t * 12.0f) * kH * 0.16f,
                     0.55f + 0.45f * std::sin(t * 3.0f));
  }
  engine.end(canvas);
}
}  // namespace

int main() {
  TileCanvas canvas(kW, (int)(sizeof(void*) ? 3 : 3) * kH);
  for (int y = 0; y < canvas.height(); ++y)
    for (int x = 0; x < canvas.width(); ++x) canvas.set(x, y, Color{226, 231, 238, 255});
  run(canvas, "pincel", 0, 71);
  run(canvas, "lapiz", 1, 72);
  run(canvas, "tiza", 2, 73);

  const int ow = kW * kZoom, oh = canvas.height() * kZoom;
  FILE* f = std::fopen("build/gate_stroke.ppm", "wb");
  if (!f) return 1;
  std::fprintf(f, "P6\n%d %d\n255\n", ow, oh);
  std::vector<uint8_t> row(static_cast<size_t>(ow) * 3);
  for (int y = 0; y < oh; ++y) {
    for (int x = 0; x < ow; ++x) {
      Color c = canvas.get(x / kZoom, y / kZoom);
      row[x * 3 + 0] = c.r;
      row[x * 3 + 1] = c.g;
      row[x * 3 + 2] = c.b;
    }
    std::fwrite(row.data(), 1, row.size(), f);
  }
  std::fclose(f);
  return 0;
}
