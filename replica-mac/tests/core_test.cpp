// core_test.cpp — pruebas del núcleo sin UI.
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "core/CanvasRenderer.h"
#include "core/Shapes.h"
#include "core/StrokeBuffer.h"
#include "core/StrokeEngine.h"
#include "core/TileCanvas.h"
#include "core/UndoStack.h"

static void testStampAndUndo() {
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
  canvas.stamp(eraser, 100.5f, 100.5f, 1.0f, 12.0f);
  assert(canvas.get(100, 100).a < 40);

  // Undo por baldosa: sólo debe revertir lo tocado en el trazo.
  canvas.clear();
  canvas.stamp(brush, 50.5f, 50.5f, 1.0f, 10.0f);
  Color original = canvas.get(50, 50);
  undo.beginStroke(canvas);
  for (int i = 0; i < 40; ++i) canvas.stamp(brush, 60.0f + i * 8.0f, 200.0f, 1.0f, 10.0f);
  undo.endStroke();
  assert(canvas.get(200, 200).a > 100);
  assert(undo.undo(canvas));
  assert(canvas.get(200, 200).a == 0);
  assert(canvas.get(50, 50).a == original.a);
}

static void testTipProfile() {
  TipProfile tip;
  tip.build(0.5f);
  assert(std::fabs(tip.alpha(0.0f) - 1.0f) < 0.001f);
  assert(tip.alpha(1.0f) == 0.0f);
  float prev = 2.0f;
  for (int i = 0; i <= 100; ++i) {
    float a = tip.alpha(i / 100.0f);
    assert(a <= prev + 0.002f);
    prev = a;
  }
  TipProfile hard;
  hard.build(0.99f);
  assert(hard.alpha(0.98f) > 0.5f);
}

// La cobertura por máximo debe dar opacidad uniforme aunque los dabs se solapen mucho.
static void testUniformStroke() {
  TileCanvas canvas(400, 300);
  UndoStack undo;
  Brush b;
  b.radius = 20;
  b.opacity = 0.4f;
  b.hardness = 0.7f;
  b.color = Color{0, 0, 0, 255};
  TipProfile tip;
  tip.build(b.hardness);

  undo.beginStroke(canvas);
  StrokeBuffer buffer;
  buffer.begin(canvas);
  for (int i = 0; i < 90; ++i) {
    buffer.dab(tip, b, 60.0f + i * 2.0f, 150.0f, 20.0f, 1.0f, 0.0f, b.alphaFor(1.0f));
  }
  buffer.flush(canvas, b);
  buffer.finish(canvas, b);
  undo.endStroke();

  int expected = static_cast<int>(std::lround(0.4f * 255.0f));
  for (int x = 80; x < 220; x += 20) {
    int a = canvas.get(x, 150).a;
    assert(std::abs(a - expected) <= 3);
  }
  assert(canvas.get(150, 150).a == canvas.get(100, 150).a);

  assert(undo.undo(canvas));
  assert(canvas.get(150, 150).a == 0);
}

static void testEllipseTip() {
  TileCanvas canvas(240, 240);
  Brush b;
  b.color = Color{0, 128, 0, 255};
  b.hardness = 0.9f;
  TipProfile tip;
  tip.build(b.hardness);
  StrokeBuffer buffer;
  buffer.begin(canvas);
  buffer.dab(tip, b, 120.0f, 120.0f, 40.0f, 0.3f, 0.0f, 1.0f);
  buffer.finish(canvas, b);

  assert(canvas.get(130, 120).a > 20);
  assert(canvas.get(155, 120).a == 0);
  assert(canvas.get(120, 155).a > 20);
  assert(canvas.get(120, 161).a == 0);
  assert(canvas.get(120, 120).a > 250);
}

static void testFloodFill() {
  TileCanvas canvas(300, 200);
  UndoStack undo;
  undo.beginStroke(canvas);
  for (int x = 50; x <= 150; ++x) {
    canvas.set(x, 50, Color{0, 0, 0, 255});
    canvas.set(x, 150, Color{0, 0, 0, 255});
  }
  for (int y = 50; y <= 150; ++y) {
    canvas.set(50, y, Color{0, 0, 0, 255});
    canvas.set(150, y, Color{0, 0, 0, 255});
  }
  undo.endStroke();

  undo.beginStroke(canvas);
  size_t changed = canvas.floodFill(100, 100, Color{220, 30, 30, 255}, 0.0f, Blend::Normal, 1.0f);
  undo.endStroke();
  assert(changed > 8000);
  assert(canvas.get(100, 100).r > 200);
  assert(canvas.get(40, 40).a == 0);
  assert(undo.undo(canvas));
  assert(canvas.get(100, 100).a == 0);
  assert(canvas.get(50, 50).a == 255);
  assert(canvas.get(40, 40).a == 0);
}

static void testResize() {
  TileCanvas canvas(100, 100);
  canvas.set(10, 10, Color{1, 2, 3, 255});
  canvas.resize(50, 200);
  assert(canvas.width() == 50 && canvas.height() == 200);
  assert(canvas.get(10, 10).r == 1);
  canvas.resize(120, 120);
  assert(canvas.get(10, 10).b == 3);
  assert(canvas.get(110, 110).a == 0);
}

static void testEngine() {
  TileCanvas canvas(900, 400);
  UndoStack undo;
  Brush b;
  b.radius = 16;
  b.opacity = 0.5f;
  b.smoothing = 0.5f;
  b.taperIn = 40;
  b.taperOut = 40;
  b.color = Color{20, 20, 200, 255};

  undo.beginStroke(canvas);
  StrokeEngine engine;
  engine.begin(canvas, b, 1234);
  for (int i = 0; i < 60; ++i) {
    StrokeSample s;
    s.x = 100.0f + i * 10.0f;
    s.y = 200.0f;
    s.pressure = 1.0f;
    engine.feed(s);
    engine.flush(canvas);
  }
  engine.end(canvas);
  undo.endStroke();

  assert(canvas.get(500, 200).a > 90);
  // El remate deja las puntas más claras que el centro.
  assert(canvas.get(103, 200).a < canvas.get(400, 200).a);
  assert(undo.undo(canvas));
  assert(canvas.get(400, 200).a == 0);
}

static void testRenderer() {
  TileCanvas canvas(64, 64);
  RenderOptions o;
  std::vector<uint8_t> dst(16 * 16 * 4);
  renderCanvasRegion(canvas, canvas.bounds(), 16, 16, dst.data(), o);
  bool light = false, dark = false;
  for (int i = 0; i < 16 * 16; ++i) {
    if (dst[i * 4] > 245 && dst[i * 4 + 1] > 245) light = true;
    if (dst[i * 4] < 240) dark = true;
  }
  assert(light && dark);

  canvas.set(32, 32, Color{255, 0, 0, 255});
  std::vector<uint8_t> one(64 * 64 * 4);
  RenderOptions flat;
  flat.checkerboard = false;
  flat.drawBorder = false;
  renderCanvasRegion(canvas, canvas.bounds(), 64, 64, one.data(), flat);
  assert(one[(32 * 64 + 32) * 4] > 240 && one[(32 * 64 + 32) * 4 + 1] < 20);

  int tw = 0, th = 0;
  std::vector<uint8_t> thumb(40 * 40 * 4);
  renderThumbnail(canvas, 40, 40, thumb.data(), o, &tw, &th);
  assert(tw > 0 && th > 0 && tw <= 40 && th <= 40);
}

static void testShapes() {
  TileCanvas canvas(320, 220);
  UndoStack undo;
  Brush b;
  b.radius = 5;
  b.hardness = 0.9f;
  b.color = Color{200, 20, 20, 255};

  undo.beginStroke(canvas);
  StrokeEngine engine;
  engine.begin(canvas, b, 9);
  traceShape(engine, ShapeKind::Rectangle, 40, 40, 280, 180, 1.0f);
  engine.end(canvas);
  undo.endStroke();
  assert(canvas.get(160, 40).a > 20);
  assert(canvas.get(40, 110).a > 20);
  assert(canvas.get(160, 110).a == 0);
  assert(undo.undo(canvas));
  assert(canvas.get(160, 40).a == 0);

  StrokeEngine ellipse;
  ellipse.begin(canvas, b, 11);
  traceShape(ellipse, ShapeKind::Ellipse, 60, 40, 260, 180, 1.0f);
  ellipse.end(canvas);
  assert(canvas.get(160, 40).a > 20);
  assert(canvas.get(160, 110).a == 0);
}

static void testFillTolerance() {
  TileCanvas canvas(80, 40);
  UndoStack undo;
  undo.beginStroke(canvas);
  for (int y = 0; y < 40; ++y) {
    for (int x = 0; x < 40; ++x) canvas.set(x, y, Color{200, 200, 200, 255});
    for (int x = 40; x < 80; ++x) canvas.set(x, y, Color{206, 206, 206, 255});
  }
  undo.endStroke();

  undo.beginStroke(canvas);
  size_t strict = canvas.floodFill(5, 5, Color{10, 10, 10, 255}, 0.0f, Blend::Normal, 1.0f);
  undo.endStroke();
  assert(strict == 40 * 40);
  assert(canvas.get(60, 5).r == 206);

  canvas.clear();
  for (int y = 0; y < 40; ++y) {
    for (int x = 0; x < 40; ++x) canvas.set(x, y, Color{200, 200, 200, 255});
    for (int x = 40; x < 80; ++x) canvas.set(x, y, Color{206, 206, 206, 255});
  }
  undo.beginStroke(canvas);
  size_t loose = canvas.floodFill(5, 5, Color{10, 10, 10, 255}, 0.06f, Blend::Normal, 1.0f);
  undo.endStroke();
  assert(loose == 40 * 80);
  assert(canvas.get(60, 5).r < 20);
}

static void testFillUnderEdge() {
  TileCanvas canvas(64, 32);
  // Borde antialias: columna semitransparente que separa dos zonas vacías.
  for (int y = 0; y < 32; ++y) canvas.set(32, y, Color{10, 10, 10, 40});
  uint64_t before = canvas.revision();

  UndoStack undo;
  undo.beginStroke(canvas);
  size_t filled = canvas.floodFill(8, 8, Color{220, 40, 40, 255}, 0.0f, Blend::Normal, 0.5f);
  undo.endStroke();

  assert(filled >= 32 * 31);                    // no atraviesa la columna
  assert(canvas.revision() > before);           // la caché de pantalla se invalida
  assert(canvas.get(40, 8).a == 0);             // el otro lado sigue vacío
  Color edge = canvas.get(32, 8);               // la columna se completa por debajo
  assert(edge.a > 100);
  assert(edge.r > 60);                          // y toma el rojo del relleno

  assert(undo.undo(canvas));
  assert(canvas.get(32, 8).a == 40);
  assert(canvas.get(8, 8).a == 0);
}

int main() {
  testStampAndUndo();
  testTipProfile();
  testUniformStroke();
  testEllipseTip();
  testFloodFill();
  testResize();
  testEngine();
  testRenderer();
  testShapes();
  testFillTolerance();
  testFillUnderEdge();
  std::puts("core_test: OK");
  return 0;
}
