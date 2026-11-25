// perf_stamp.cpp — presupuesto del motor de trazo y del undo sobre lienzo grande.
#include <chrono>
#include <cstdio>
#include <vector>

#include "core/StrokeEngine.h"
#include "core/TileCanvas.h"
#include "core/UndoStack.h"

using Clock = std::chrono::steady_clock;
static double msSince(Clock::time_point t) {
  return std::chrono::duration<double, std::milli>(Clock::now() - t).count();
}

int main() {
  TileCanvas canvas(8000, 8000);
  Brush brush;
  brush.radius = 32;
  brush.hardness = 0.5f;
  brush.color = Color{20, 120, 220, 255};
  UndoStack undo;
  StrokeEngine engine;

  undo.beginStroke(canvas);
  engine.begin(canvas, brush, 7);
  auto t0 = Clock::now();
  for (int i = 0; i < 500; ++i) {
    engine.feedPoint(200.0f + (i % 100) * 30.0f, 200.0f + (i / 100) * 40.0f, 0.8f);
    if (i % 8 == 0) engine.flush(canvas);
  }
  engine.end(canvas);
  double feedMs = msSince(t0);
  undo.endStroke();
  size_t tiles = canvas.tileCount();

  t0 = Clock::now();
  bool undone = undo.undo(canvas);
  double undoMs = msSince(t0);

  std::printf("500 muestras r=32: %.1f ms (%.2f ms/muestra)\n", feedMs, feedMs / 500.0);
  std::printf("undo del trazo: %.1f ms, baldosas=%zu\n", undoMs, tiles);

  bool ok = undone && feedMs < 2000.0 && undoMs < 300.0;
  std::printf("perf_stamp: %s\n", ok ? "OK" : "FUERA DE PRESUPUESTO");
  return ok ? 0 : 1;
}
