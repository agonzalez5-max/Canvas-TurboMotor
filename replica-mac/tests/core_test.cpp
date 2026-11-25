// core_test.cpp — pruebas del núcleo sin UI.
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "core/TileCanvas.h"
#include "core/UndoStack.h"

int main() {
  TileCanvas canvas(600, 400);
  Brush brush;
  brush.radius = 10;
  brush.hardness = 0.5f;
  brush.color = Color{255, 0, 0, 255};

  assert(canvas.tileCount() == 0);
  canvas.stamp(brush, 100.5f, 100.5f, 1.0f, 10.0f);
  assert(canvas.tileCount() == 1);
  Color c = canvas.get(100, 100);
  assert(c.a > 200 && c.r > 200 && c.g < 60);

  UndoStack undo;
  undo.snapshot(canvas, canvas.bounds());
  canvas.stamp(brush, 300.5f, 300.5f, 1.0f, 10.0f);
  assert(canvas.get(300, 300).a > 200);
  assert(undo.undo(canvas));
  assert(canvas.get(300, 300).a == 0);
  assert(undo.redo(canvas));
  assert(canvas.get(300, 300).a > 200);

  Brush eraser;
  eraser.radius = 12;
  eraser.mode = Blend::Erase;
  eraser.color = Color{0, 0, 0, 255};
  canvas.stamp(eraser, 100.5f, 100.5f, 1.0f, 12.0f);
  assert(canvas.get(100, 100).a < 40);

  std::vector<uint8_t> rgba(static_cast<size_t>(canvas.width()) * canvas.height() * 4);
  canvas.compositeInto(rgba.data(), Color{255, 255, 255, 255});
  assert(rgba[3] == 255);
  assert(rgba[(300 * canvas.width() + 300) * 4 + 3] == 255);

  canvas.clear();
  assert(canvas.tileCount() == 0);

  // Undo por baldosa: sólo debe revertir lo tocado en el trazo.
  canvas.stamp(brush, 50.5f, 50.5f, 1.0f, 10.0f);
  Color original = canvas.get(50, 50);
  undo.beginStroke(canvas);
  for (int i = 0; i < 40; ++i) canvas.stamp(brush, 60.0f + i * 8.0f, 200.0f, 1.0f, 10.0f);
  undo.endStroke();
  assert(canvas.get(200, 200).a > 100);
  assert(undo.undo(canvas));
  assert(canvas.get(200, 200).a == 0);
  assert(canvas.get(50, 50).a == original.a);

  std::puts("core_test: OK");
  return 0;
}
