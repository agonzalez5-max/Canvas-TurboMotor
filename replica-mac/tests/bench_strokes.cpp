// bench_strokes.cpp — banco comparativo de presets (revisión visual de F3).
// Genera una rejilla PPM con un trazo por preset, presión variable y remates.
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

#include "core/BrushPresets.h"
#include "core/StrokeEngine.h"
#include "core/TileCanvas.h"

namespace {
constexpr int kCell = 320;
constexpr int kCols = 3;
constexpr int kRows = 3;

void stroke(TileCanvas& canvas, const Brush& brush, float ox, float oy, int seed) {
  StrokeEngine engine;
  engine.begin(canvas, brush, static_cast<uint32_t>(seed));
  int steps = 90;
  for (int i = 0; i < steps; ++i) {
    float t = i / static_cast<float>(steps - 1);
    float pressure = 0.25f + 0.75f * std::sin(t * 3.14159f);
    engine.feedPoint(ox + 18.0f + t * (kCell - 36.0f),
                     oy + kCell * 0.5f + std::sin(t * 6.28318f * 1.5f) * kCell * 0.22f,
                     pressure);
  }
  engine.end(canvas);
}
}  // namespace

int main() {
  const auto& presets = brushPresets();
  int rows = static_cast<int>((presets.size() + kCols - 1) / kCols);
  rows = rows > kRows ? rows : kRows;
  TileCanvas canvas(kCols * kCell, rows * kCell);
  // Fondo tenue para que los borradores se vean.
  for (int y = 0; y < canvas.height(); ++y)
    for (int x = 0; x < canvas.width(); ++x) canvas.set(x, y, Color{226, 231, 238, 255});

  for (size_t i = 0; i < presets.size(); ++i) {
    int col = static_cast<int>(i) % kCols;
    int row = static_cast<int>(i) / kCols;
    Brush b = presets[i].brush;
    b.color = Color{30, 60, 140, 255};
    if (b.mode == Blend::Smudge) b.color = Color{200, 60, 40, 255};
    stroke(canvas, b, static_cast<float>(col * kCell), static_cast<float>(row * kCell),
           static_cast<int>(i) + 1);
    Color mid = canvas.get(col * kCell + kCell / 2, row * kCell + kCell / 2);
    std::printf("%zu %s -> %d,%d,%d,%d\n", i, presets[i].id.c_str(), mid.r, mid.g, mid.b, mid.a);
  }

  FILE* f = std::fopen("build/bench_strokes.ppm", "wb");
  if (!f) return 1;
  std::fprintf(f, "P6\n%d %d\n255\n", canvas.width(), canvas.height());
  std::vector<uint8_t> row(static_cast<size_t>(canvas.width()) * 3);
  for (int y = 0; y < canvas.height(); ++y) {
    for (int x = 0; x < canvas.width(); ++x) {
      Color c = canvas.get(x, y);
      float a = c.a / 255.0f;
      // Sobre papel blanco, sin canal alfa en PPM.
      row[x * 3 + 0] = static_cast<uint8_t>(c.r * a + 250 * (1 - a));
      row[x * 3 + 1] = static_cast<uint8_t>(c.g * a + 250 * (1 - a));
      row[x * 3 + 2] = static_cast<uint8_t>(c.b * a + 250 * (1 - a));
    }
    std::fwrite(row.data(), 1, row.size(), f);
  }
  std::fclose(f);
  std::printf("banco: build/bench_strokes.ppm (%zu presets)\n", presets.size());
  return 0;
}
