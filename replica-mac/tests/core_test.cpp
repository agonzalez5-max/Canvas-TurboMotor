// core_test.cpp — pruebas del núcleo sin UI.
#include <cassert>
#include <cmath>
#include <fstream>
#include <iterator>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>

#include "core/BrushPresets.h"
#include "core/Filters.h"
#include "core/Transform.h"
#include "core/Selection.h"
#include "core/TextureAtlas.h"
#include "core/CanvasRenderer.h"
#include "core/Document.h"
#include "core/DocumentHistory.h"
#include "core/DocumentIO.h"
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
    buffer.dab(tip, b, 60.0f + i * 2.0f, 150.0f, 20.0f, 1.0f, 0.0f, b.alphaFor(1.0f), 7u);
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
  buffer.dab(tip, b, 120.0f, 120.0f, 40.0f, 0.3f, 0.0f, 1.0f, 7u);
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

// Rellena toda la capa con un color.
static void fillLayer(Layer& layer, Color c) {
  for (int y = 0; y < layer.height(); ++y)
    for (int x = 0; x < layer.width(); ++x) layer.pixels().set(x, y, c);
}

static Color composedAt(Document& doc, int x, int y) {
  uint8_t buf[4];
  doc.composite(RectI{x, y, 1, 1}, buf, 1, Color{255, 255, 255, 255});
  return Color{buf[0], buf[1], buf[2], buf[3]};
}

static void testDocumentOrder() {
  Document doc(32, 16);
  assert(doc.layerCount() == 1);
  fillLayer(doc.layer(0), Color{200, 40, 40, 255});

  Layer* top = doc.addLayer(LayerKind::Raster, "Encima");
  assert(top && doc.layerCount() == 2);
  fillLayer(*top, Color{20, 40, 200, 255});

  Color c = composedAt(doc, 4, 4);
  assert(c.r < 40 && c.b > 180);

  top->props().opacity = 0.5f;
  c = composedAt(doc, 4, 4);
  assert(c.r > 80 && c.b > 100);   // mezcla al 50 %

  top->props().visible = false;
  assert(composedAt(doc, 4, 4).r > 180);

  top->props().visible = true;
  top->props().opacity = 1.0f;
  top->props().blend = Blend::Multiply;
  fillLayer(*top, Color{128, 128, 128, 255});
  c = composedAt(doc, 4, 4);
  assert(c.r < 140 && c.r > 60);
}

static void testLayerMask() {
  Document doc(16, 16);
  fillLayer(doc.layer(0), Color{0, 0, 0, 255});
  doc.layer(0).ensureMask();
  for (int y = 0; y < 16; ++y) {
    for (int x = 0; x < 8; ++x) doc.layer(0).mask()->set(x, y, Color{0, 0, 0, 255});
    for (int x = 8; x < 16; ++x) doc.layer(0).mask()->set(x, y, Color{0, 0, 0, 0});
  }

  assert(composedAt(doc, 2, 2).r < 20);     // máscara visible
  assert(composedAt(doc, 12, 2).r == 255);  // máscara oculta
}

static void testDocumentHistory() {
  Document doc(24, 24);
  DocumentHistory history;
  fillLayer(doc.layer(0), Color{10, 10, 10, 255});

  auto red = std::make_unique<Layer>(24, 24, "Roja");
  fillLayer(*red, Color{220, 20, 20, 255});
  Layer* added = history.insertLayer(doc, 1, std::move(red));
  assert(added && doc.layerCount() == 2);
  assert(history.undo(doc) && doc.layerCount() == 1);
  assert(history.redo(doc) && doc.layerCount() == 2);

  assert(history.moveLayer(doc, 1, 0));
  assert(doc.activeIndex() == 0);
  assert(history.undo(doc));
  assert(doc.activeIndex() == 1);

  LayerProps props = doc.layer(1).props();
  props.opacity = 0.25f;
  assert(history.setProps(doc, 1, props));
  assert(doc.layer(1).props().opacity == 0.25f);
  assert(history.undo(doc));
  assert(doc.layer(1).props().opacity == 1.0f);

  assert(history.toggleMask(doc, 1, true));
  assert(doc.layer(1).hasMask());
  assert(history.undo(doc));
  assert(!doc.layer(1).hasMask());

  auto removed = history.removeLayer(doc, 1);
  assert(removed && doc.layerCount() == 1);
  assert(history.undo(doc) && doc.layerCount() == 2);

  doc.takeLayer(1);
  doc.takeLayer(0);
  assert(doc.layerCount() == 1);   // nunca queda vacío
  assert(doc.active() != nullptr);
}

static void testDuplicateLayer() {
  Document doc(8, 8);
  fillLayer(doc.layer(0), Color{90, 90, 90, 255});
  auto copy = doc.duplicateLayer(0);
  assert(copy && copy->pixels().get(3, 3).r == 90);
  assert(copy->pixels().get(3, 3).a == 255);
}

static std::vector<uint8_t> readFile(const std::string& path) {
  std::ifstream f(path, std::ios::binary);
  return std::vector<uint8_t>((std::istreambuf_iterator<char>(f)),
                              std::istreambuf_iterator<char>());
}

static Color compositeTransparent(Document& doc, int x, int y) {
  uint8_t buf[4] = {0, 0, 0, 0};
  doc.composite(RectI{x, y, 1, 1}, buf, 1, Color{0, 0, 0, 0});
  return Color{buf[0], buf[1], buf[2], buf[3]};
}

static Color blendPair(Blend mode, Color base, Color top) {
  Document doc(4, 4);
  fillLayer(doc.layer(0), base);
  Layer* upper = doc.addLayer(LayerKind::Raster, "Mezcla");
  fillLayer(*upper, top);
  upper->props().blend = mode;
  return compositeTransparent(doc, 1, 1);
}

static void testCurveEval() {
  Curve c;
  assert(!c.active());
  c.reset();
  assert(c.active() && c.eval(0.0f) == 0.0f && c.eval(1.0f) == 1.0f);
  c.setPoint(0, 0.0f, 1.0f);
  c.setPoint(1, 0.5f, 0.25f);
  c.setPoint(2, 1.0f, 0.9f);
  assert(std::abs(c.eval(0.25f) - 0.625f) < 0.001f);
  assert(std::abs(c.eval(0.75f) - 0.575f) < 0.001f);
  assert(c.eval(-1.0f) == 1.0f && c.eval(2.0f) == 0.9f);
  c.setPoint(3, 0.2f, 0.2f);  // reordena
  assert(c.x(1) == 0.2f);
}

static void testBrushPresets() {
  const auto& list = brushPresets();
  assert(list.size() >= 9);
  for (size_t i = 0; i < list.size(); ++i) {
    const BrushPreset& p = list[i];
    assert(!p.id.empty() && !p.name.empty() && p.brush.radius > 0.0f);
    assert(brushPresetByIndex(static_cast<int>(i)) == &p);
    assert(brushPresetById(p.id) == &p);
    for (size_t j = 0; j < i; ++j) assert(list[j].id != p.id);
  }
  assert(brushPresetById("borrador-duro")->brush.mode == Blend::Erase);
  assert(brushPresetById("rociado")->brush.tip == TipShape::Spray);
  assert(brushPresetById("acuarela")->brush.wetness > 0.0f);
  assert(brushPresetById("dedo")->brush.mode == Blend::Smudge);
  assert(brushPresetById("no-existe") == nullptr);
  assert(brushPresetByIndex(-1) == nullptr);
}

static void testUserPaperTexture() {
  std::vector<uint8_t> ramp(64 * 64);
  for (int y = 0; y < 64; ++y)
    for (int x = 0; x < 64; ++x) ramp[static_cast<size_t>(y) * 64 + x] = (uint8_t)(x * 4);
  assert(!TextureAtlas::hasUser());
  std::string error;
  assert(TextureAtlas::setUser(ramp, 64, 64, &error));
  assert(TextureAtlas::hasUser());
  const TextureAtlas& atlas = TextureAtlas::shared();
  float left = atlas.paper(2, 10), right = atlas.paper(250, 10);
  assert(right > left);
  assert(atlas.paper(2, 10) == atlas.paper(2 + TextureAtlas::kSize, 10));
  TextureAtlas::setUserPath("/tmp/papel.png");
  assert(TextureAtlas::userPath() == "/tmp/papel.png");
  TextureAtlas::clearUser();
  assert(!TextureAtlas::hasUser());
  assert(TextureAtlas::userPath().empty());
  assert(!TextureAtlas::setUser({}, 0, 0, &error));
}

static void testPaperGrain() {
  const TextureAtlas& atlas = TextureAtlas::shared();
  for (int i = 0; i < 200; ++i) {
    int x = i * 37, y = i * 91;
    assert(atlas.paper(x, y) == atlas.paper(x + TextureAtlas::kSize, y + TextureAtlas::kSize));
    assert(atlas.paper(x, y) >= 0.0f && atlas.paper(x, y) <= 1.0f);
  }
  assert(std::abs(atlas.modulate(1.0f, 10, 10, 0.0f) - 1.0f) < 0.0001f);
  assert(atlas.modulate(1.0f, 10, 10, 1.0f) <= 1.0f);

  auto covered = [](float grain) {
    TileCanvas canvas(120, 120);
    Brush b;
    b.radius = 24.0f;
    b.hardness = 0.9f;
    b.color = Color{40, 60, 90, 255};
    b.grain = grain;
    TipProfile tip;
    tip.build(b.hardness);
    StrokeBuffer buffer;
    buffer.begin(canvas);
    buffer.dab(tip, b, 60.0f, 60.0f, 24.0f, 1.0f, 0.0f, 1.0f, 5u);
    size_t count = 0;
    for (int y = 0; y < 120; ++y)
      for (int x = 0; x < 120; ++x) {
        uint8_t c = buffer.coverageAt(x, y);
        if (c > 0 && c < 250) ++count;  // píxeles roturados por el grano
      }
    return count;
  };
  assert(covered(0.6f) > covered(0.0f) + 500);
}

static void testWatercolorSpread() {
  auto stamp = [](float wetness) {
    TileCanvas canvas(160, 160);
    Brush b;
    b.radius = 22.0f;
    b.hardness = 0.9f;
    b.flow = 0.6f;
    b.wetness = wetness;
    b.tip = TipShape::Chalk;
    b.tipTexture = 0.4f;
    b.color = Color{40, 110, 190, 255};
    TipProfile tip;
    tip.build(b.hardness);
    StrokeBuffer buffer;
    buffer.begin(canvas);
    buffer.dab(tip, b, 80.0f, 80.0f, 22.0f, 1.0f, 0.0f, 1.0f, 11u);
    buffer.flush(canvas, b);
    size_t covered = 0;
    for (int y = 0; y < 160; ++y)
      for (int x = 0; x < 160; ++x) covered += buffer.coverageAt(x, y) > 0 ? 1 : 0;
    return covered;
  };
  // Sin diluir el pigmento no se sale de la punta; con acuarela se difunde.
  size_t dry = stamp(0.0f), wet = stamp(0.9f);
  assert(wet > dry);
}

static void testStabilizeHysteresis() {
  auto height = [](float hold) {
    TileCanvas canvas(400, 200);
    Brush b;
    b.radius = 12.0f;
    b.hardness = 1.0f;
    b.spacing = 0.1f;
    b.smoothing = 0.4f;
    b.stabilizeHold = hold;
    StrokeEngine engine;
    engine.begin(canvas, b, 4);
    for (int i = 0; i <= 80; ++i) {
      StrokeSample s;
      s.x = 40.0f + i * 4.0f;
      s.y = 100.0f + (i % 2 ? 1.3f : -1.3f);
      s.timeNs = 1 + (int64_t)i * 8000000;
      engine.feed(s);
    }
    engine.end(canvas);
    int minY = 200, maxY = 0;
    for (int y = 0; y < 200; ++y)
      for (int x = 150; x < 250; ++x)
        if (canvas.get(x, y).a > 0) { minY = std::min(minY, y); maxY = std::max(maxY, y); }
    return maxY - minY;
  };
  assert(height(0.9f) <= height(0.0f));
}

static void testSmudgeDragsColor() {
  auto run = [](bool smudge) {
    TileCanvas canvas(240, 120);
    for (int y = 0; y < 120; ++y)
      for (int x = 0; x < 100; ++x) canvas.set(x, y, Color{220, 40, 40, 255});
    Brush b;
    b.radius = 14.0f;
    b.hardness = 1.0f;
    b.spacing = 0.1f;
    if (smudge) b.mode = Blend::Smudge;
    StrokeEngine engine;
    engine.begin(canvas, b, 21);
    for (int i = 0; i <= 60; ++i) engine.feedPoint(90.0f + i * 2.0f, 60.0f, 1.0f);
    engine.end(canvas);
    return canvas.get(200, 60);
  };
  Color plain = run(false), dragged = run(true);
  assert(plain.b > plain.r);            // el pincel normal usa su color
  assert(dragged.a > 0);
  assert(dragged.r > 160 && dragged.r > dragged.b + 60);  // el dedo arrastra el rojo
}

static void testAirbrushBuildup() {
  auto alphaAfterIdle = [](bool flowTime) {
    TileCanvas canvas(120, 120);
    Brush b;
    b.radius = 20.0f;
    b.hardness = 1.0f;
    b.flow = 0.1f;
    b.buildup = true;
    b.flowTime = flowTime;
    b.flowRate = 60.0f;
    StrokeEngine engine;
    engine.begin(canvas, b, 3);
    StrokeSample s;
    s.x = 60.0f;
    s.y = 60.0f;
    s.pressure = 1.0f;
    engine.feed(s);
    engine.flush(canvas);
    engine.idle(canvas, 0.5f);
    engine.flush(canvas);
    return canvas.get(60, 60).a;
  };
  assert(alphaAfterIdle(false) < 40);
  assert(alphaAfterIdle(true) > 180);
}

static void testBrushSerialization() {
  Brush b = brushPresetById("acuarela")->brush;
  b.pressureSize.set({{0.0f, 0.1f}, {0.4f, 0.9f}, {1.0f, 0.2f}});
  std::string text = serializeBrush(b);
  Brush copy;
  assert(deserializeBrush(text, &copy));
  assert(std::abs(copy.radius - b.radius) < 0.001f);
  assert(copy.mode == b.mode && copy.tip == b.tip);
  assert(std::abs(copy.wetness - b.wetness) < 0.001f);
  assert(std::abs(copy.grain - b.grain) < 0.001f);
  assert(copy.pressureSize.count() == 3);
  assert(std::abs(copy.pressureSize.y(1) - 0.9f) < 0.001f);
  assert(copy.color.r == b.color.r && copy.color.a == 255);

  Brush clamped;
  assert(deserializeBrush("radius 100000\nhardness 5\nspacing 0\nmode 9\ntip -3\n", &clamped));
  assert(clamped.radius == 4000.0f && clamped.hardness == 1.0f);
  assert(clamped.spacing >= 0.01f && clamped.mode == Blend::Smudge && (int)clamped.tip == 0);
  assert(!deserializeBrush("", &clamped));

  Brush partial;
  assert(deserializeBrush("radius 12.5\ncomentario 3\n", &partial));
  assert(std::abs(partial.radius - 12.5f) < 0.001f);
}

static void testPresetStore() {
  std::string path = "build/test_presets.txt";
  std::remove(path.c_str());
  BrushPresetStore store(path);
  std::string error;
  assert(store.load(&error));
  assert(store.user().empty());

  Brush b = brushPresetById("tiza")->brush;
  b.radius = 44.0f;
  int index = store.add("Mi tiza", b);
  assert(index == 0 && store.user().size() == 1);
  assert(store.user()[0].id == "u1" && store.user()[0].user);
  assert(store.findUser("u1") != nullptr);
  assert(store.add("Otra", b) == 1);
  assert(store.user()[1].id == "u2");
  assert(store.all().size() == brushPresets().size() + 2);
  assert(store.save(&error));

  BrushPresetStore loaded(path);
  assert(loaded.load(&error));
  assert(loaded.user().size() == 2);
  assert(loaded.user()[0].name == "Mi tiza");
  assert(std::abs(loaded.user()[0].brush.radius - 44.0f) < 0.001f);
  assert(loaded.user()[0].brush.tip == TipShape::Chalk);
  assert(loaded.all().back()->user);

  assert(loaded.removeAt(0));
  assert(loaded.user().size() == 1);
  assert(!loaded.removeAt(5));
  assert(loaded.save(&error));

  BrushPresetStore empty(path + ".vacio");
  assert(empty.load(&error));
  assert(empty.user().empty());
  assert(empty.all().size() == brushPresets().size());

  // Límite duro de presets.
  BrushPresetStore full(path + ".lleno");
  full.load(nullptr);
  for (size_t i = 0; i < BrushPresetStore::kMax; ++i) assert(full.add("p", b) >= 0);
  assert(full.add("extra", b) == -1);
  std::remove(path.c_str());
  std::remove((path + ".vacio").c_str());
  std::remove((path + ".lleno").c_str());
}

static void testBrushCurves() {
  Brush b;
  b.radius = 10.0f;
  b.minRadius = 0.0f;
  b.opacity = 0.8f;
  b.pressureSize.set({{0.0f, 1.0f}, {1.0f, 0.0f}});
  assert(std::abs(b.radiusFor(0.0f) - 10.0f) < 0.001f);
  assert(std::abs(b.radiusFor(0.5f) - 5.0f) < 0.001f);
  assert(b.radiusFor(1.0f) == 0.0f);

  b.pressureOpacity.set({{0.0f, 0.2f}, {1.0f, 1.0f}});
  assert(std::abs(b.alphaFor(0.0f) - 0.16f) < 0.001f);
  assert(std::abs(b.alphaFor(1.0f) - 0.8f) < 0.001f);
}

static void testTipShapes() {
  TipProfile tip;
  tip.build(0.6f);
  Brush b;
  b.radius = 20.0f;
  b.color = Color{255, 255, 255, 255};

  auto stampArea = [&](TipShape shape, float texture, uint32_t seed) {
    TileCanvas canvas(120, 120);
    StrokeBuffer buffer;
    buffer.begin(canvas);
    b.tip = shape;
    b.tipTexture = texture;
    buffer.dab(tip, b, 60.0f, 60.0f, 20.0f, 1.0f, 0.0f, 1.0f, seed);
    buffer.flush(canvas, b);
    size_t count = 0;
    for (int y = 0; y < 120; ++y)
      for (int x = 0; x < 120; ++x) count += canvas.get(x, y).a > 0 ? 1 : 0;
    return count;
  };

  size_t round = stampArea(TipShape::Round, 0.0f, 1);
  size_t square = stampArea(TipShape::Square, 0.0f, 1);
  size_t chalk = stampArea(TipShape::Chalk, 0.7f, 1);
  size_t chalkAgain = stampArea(TipShape::Chalk, 0.7f, 1);
  size_t spray = stampArea(TipShape::Spray, 0.7f, 1);
  size_t sprayOther = stampArea(TipShape::Spray, 0.7f, 2);

  assert(round > 900 && round < 1300);
  assert(square > round);            // ocupa las esquinas del cuadro
  assert(chalk < round);             // borde roto
  assert(chalk == chalkAgain);       // misma semilla, mismo patrón
  assert(spray < round);
  assert(spray != sprayOther);
}

static void testVelocityDynamics() {
  auto heightAt = [](bool fast) {
    TileCanvas canvas(400, 200);
    Brush b;
    b.radius = 18.0f;
    b.hardness = 1.0f;
    b.spacing = 0.05f;
    b.velocitySize = 0.85f;
    StrokeEngine engine;
    engine.begin(canvas, b, 9);
    uint64_t t = 1;
    for (int i = 0; i <= 40; ++i) {
      StrokeSample s;
      s.x = 40.0f + i * 8.0f;
      s.y = 100.0f;
      s.pressure = 1.0f;
      s.timeNs = t;
      t += fast ? 4'000'000ull : 40'000'000ull;
      engine.feed(s);
    }
    engine.end(canvas);
    int minY = 200, maxY = 0;
    for (int y = 0; y < 200; ++y)
      for (int x = 200; x < 260; ++x)
        if (canvas.get(x, y).a > 0) { minY = std::min(minY, y); maxY = std::max(maxY, y); }
    return maxY - minY;
  };
  assert(heightAt(true) < heightAt(false));
}

static void testScatterDeterministic() {
  auto render = [](uint32_t seed) {
    TileCanvas canvas(200, 200);
    Brush b;
    b.radius = 6.0f;
    b.spacing = 0.2f;
    b.scatter = 1.0f;
    b.angleJitter = 0.8f;
    StrokeEngine engine;
    engine.begin(canvas, b, seed);
    for (int i = 0; i < 60; ++i) engine.feedPoint(50.0f + i * 1.5f, 100.0f, 1.0f);
    engine.end(canvas);
    uint64_t h = 1469598103934665603ull;
    for (int y = 0; y < 200; ++y)
      for (int x = 0; x < 200; ++x) h = (h ^ canvas.get(x, y).a) * 1099511628211ull;
    return h;
  };
  assert(render(5) == render(5));
  assert(render(5) != render(6));
}

static void testBlendModes() {
  Color base{60, 120, 180, 255};
  Color white{255, 255, 255, 255};
  Color black{0, 0, 0, 255};

  Color c = blendPair(Blend::Normal, base, Color{200, 40, 20, 255});
  assert(c.r == 200 && c.g == 40 && c.b == 20 && c.a == 255);

  c = blendPair(Blend::Multiply, base, white);
  assert(std::abs(c.r - 60) <= 1 && std::abs(c.b - 180) <= 1);
  c = blendPair(Blend::Multiply, base, black);
  assert(c.r <= 1 && c.g <= 1 && c.b <= 1);

  c = blendPair(Blend::Screen, base, black);
  assert(std::abs(c.r - 60) <= 1 && std::abs(c.b - 180) <= 1);
  c = blendPair(Blend::Screen, base, white);
  assert(c.r >= 254 && c.g >= 254 && c.b >= 254);

  c = blendPair(Blend::Grayscale, base, Color{255, 0, 0, 255});
  assert(std::abs((int)c.r - (int)c.g) <= 1 && std::abs((int)c.g - (int)c.b) <= 1);

  c = blendPair(Blend::Erase, base, Color{0, 0, 0, 255});
  assert(c.a == 0);
}

static void testEightLayersDeterministic() {
  Document doc(320, 320);
  for (int i = 0; i < 8; ++i) {
    Layer* layer = i == 0 ? doc.active() : doc.addLayer(LayerKind::Raster, "Capa");
    for (int y = 0; y < 320; y += 4)
      for (int x = 0; x < 320; x += 4)
        layer->pixels().set(x + (i % 3), y, Color{(uint8_t)(20 * i + 40), 90, 160, 120});
    layer->props().opacity = 0.3f + 0.08f * i;
    layer->props().blend = static_cast<Blend>(i % 5);
  }
  assert(doc.layerCount() == 8);

  RectI r{16, 16, 96, 96};
  std::vector<uint8_t> a((size_t)r.w * r.h * 4), b((size_t)r.w * r.h * 4);
  doc.composite(r, a.data(), r.w, Color{0, 0, 0, 0});
  doc.composite(r, b.data(), r.w, Color{0, 0, 0, 0});
  assert(a == b);

  Layer& top = doc.layer(7);
  Color before = top.pixels().get(100, 100);
  top.pixels().set(100, 100, Color{250, 10, 10, 255});
  doc.bumpRevision();
  std::vector<uint8_t> c((size_t)r.w * r.h * 4);
  doc.composite(r, c.data(), r.w, Color{0, 0, 0, 0});
  assert(c != a);
  top.pixels().set(100, 100, before);
}

static void testHistoryCoalesce() {
  Document doc(8, 8);
  DocumentHistory history;
  LayerProps props = doc.layer(0).props();
  for (int i = 1; i <= 10; ++i) {
    props.opacity = i / 10.0f;
    assert(history.setProps(doc, 0, props));
  }
  assert(history.undoSize() == 1);
  assert(std::abs(doc.layer(0).props().opacity - 1.0f) < 0.001f);
  assert(history.undo(doc));
  assert(doc.layer(0).props().opacity == 1.0f);
  assert(history.undoSize() == 0);
}

static void testCompositeRegionOffset() {
  Document doc(200, 160);
  fillLayer(doc.layer(0), Color{20, 40, 60, 255});
  Layer* top = doc.addLayer(LayerKind::Raster, "Arriba");
  for (int y = 40; y < 60; ++y)
    for (int x = 30; x < 50; ++x) top->pixels().set(x, y, Color{250, 250, 250, 255});

  RectI region{10, 20, 120, 100};
  std::vector<uint8_t> buf((size_t)region.w * region.h * 4, 0);
  doc.composite(region, buf.data(), region.w, Color{0, 0, 0, 0});

  auto at = [&](int x, int y) { return buf[((size_t)y * region.w + x) * 4]; };
  assert(at(5, 5) == 20);        // fondo de la capa 0, desplazado
  assert(at(25, 25) == 250);     // la capa superior cae en (30,40) del documento
  assert(at(25, 5) == 20);       // una fila más arriba sigue el fondo
  assert(at(5, 25) == 20);
  assert(buf[((size_t)25 * region.w + 25) * 4 + 3] == 255);  // opaco
}

static void testDocumentRoundTripBattery() {
  // 100 documentos variados: cada uno debe volver byte a byte tras cargar.
  const std::string a = "/tmp/crea_bat_a.crea", b = "/tmp/crea_bat_b.crea";
  uint32_t seed = 0x12345678u;
  auto rnd = [&]() { seed = seed * 1664525u + 1013904223u; return seed >> 8; };
  std::string error;

  for (int n = 0; n < 100; ++n) {
    Document doc(24 + static_cast<int>(rnd() % 40), 20 + static_cast<int>(rnd() % 40));
    int layers = 1 + static_cast<int>(rnd() % 4);
    for (int i = 1; i < layers; ++i) {
      std::string name = "Capa " + std::to_string(n) + "/" + std::to_string(i);
      Layer* layer = doc.addLayer(static_cast<LayerKind>(rnd() % 2), name);
      assert(layer);
    }
    for (int i = 0; i < layers; ++i) {
      Layer& layer = doc.layer(i);
      layer.props().visible = rnd() % 5 != 0;
      layer.props().locked = rnd() % 4 == 0;
      layer.props().opacity = static_cast<float>(rnd() % 101) / 100.0f;
      layer.props().blend = static_cast<Blend>(rnd() % 5);
      int marks = static_cast<int>(rnd() % 30);
      for (int m = 0; m < marks; ++m) {
        Color c{static_cast<uint8_t>(rnd()), static_cast<uint8_t>(rnd()),
                static_cast<uint8_t>(rnd()), static_cast<uint8_t>(rnd())};
        layer.pixels().set(static_cast<int>(rnd() % doc.width()),
                           static_cast<int>(rnd() % doc.height()), c);
      }
      if (rnd() % 3 == 0) {
        layer.ensureMask();
        for (int m = 0; m < 8; ++m)
          layer.mask()->set(static_cast<int>(rnd() % doc.width()),
                            static_cast<int>(rnd() % doc.height()),
                            Color{0, 0, 0, static_cast<uint8_t>(rnd() % 256)});
      }
    }

    assert(saveDocument(doc, a, {}, &error));
    auto loaded = loadDocument(a, &error);
    if (!loaded) std::printf("batería %d: %s\n", n, error.c_str());
    assert(loaded && loaded->layerCount() == doc.layerCount());
    assert(loaded->width() == doc.width() && loaded->height() == doc.height());
    assert(saveDocument(*loaded, b, {}, &error));
    assert(readFile(a) == readFile(b));
    std::remove(a.c_str());
    std::remove(b.c_str());
  }
}

static void testLargeCompositeDeterministic() {
  // 8 capas a 4000²: dos composiciones seguidas deben coincidir.
  Document doc(4000, 4000);
  for (int i = 0; i < 8; ++i) {
    Layer* layer = i == 0 ? doc.active() : doc.addLayer(LayerKind::Raster, "Capa");
    for (int y = i * 7; y < 4000; y += 97)
      for (int x = i * 11; x < 4000; x += 89)
        layer->pixels().set(x, y, Color{(uint8_t)(24 * i + 20), 90, 170, 90});
    layer->props().opacity = 0.2f + 0.09f * i;
    layer->props().blend = static_cast<Blend>(i % 5);
  }

  RectI r{100, 100, 1024, 1024};
  std::vector<uint8_t> a((size_t)r.w * r.h * 4), b((size_t)r.w * r.h * 4);
  doc.composite(r, a.data(), r.w, Color{0, 0, 0, 0});
  doc.composite(r, b.data(), r.w, Color{0, 0, 0, 0});
  assert(a == b);
  int maxA = 0;
  for (size_t i = 3; i < a.size(); i += 4) maxA = std::max(maxA, (int)a[i]);
  assert(maxA > 20);
}

static void testDocumentRoundTrip() {
  const std::string a = "/tmp/crea_a.crea", b = "/tmp/crea_b.crea";
  Document doc(600, 400);
  fillLayer(doc.layer(0), Color{30, 60, 90, 255});
  Layer* top = doc.addLayer(LayerKind::Raster, "Tinta ñ");
  Brush brush;
  brush.color = Color{240, 30, 80, 255};
  brush.radius = 9;
  StrokeEngine engine;
  engine.begin(top->pixels(), brush, 3);
  for (int i = 0; i < 40; ++i) engine.feedPoint(60.0f + i * 10.0f, 200.0f, 0.9f);
  engine.end(top->pixels());
  top->props().opacity = 0.6f;
  top->props().blend = Blend::Multiply;
  top->ensureMask();
  top->mask()->set(10, 10, Color{0, 0, 0, 0});

  std::string error;
  assert(saveDocument(doc, a, {}, &error));
  auto loaded = loadDocument(a, &error);
  if (!loaded) std::printf("carga: %s\n", error.c_str());
  assert(loaded && loaded->layerCount() == doc.layerCount());
  assert(loaded->width() == 600 && loaded->height() == 400);
  assert(loaded->layer(1).props().name == "Tinta ñ");
  assert(loaded->layer(1).props().blend == Blend::Multiply);
  assert(std::abs(loaded->layer(1).props().opacity - 0.6f) < 0.001f);
  assert(loaded->layer(1).hasMask());
  assert(loaded->layer(1).mask()->get(10, 10).a == 0);
  assert(loaded->layer(1).pixels().get(100, 200).a > 100);
  assert(loaded->layer(0).pixels().get(5, 5).r == 30);

  // Segundo guardado byte a byte idéntico.
  assert(saveDocument(*loaded, b, {}, &error));
  assert(readFile(a) == readFile(b));

  // Corrupción detectada.
  auto bytes = readFile(a);
  bytes[bytes.size() / 2] ^= 0xff;
  { std::ofstream f("/tmp/crea_bad.crea", std::ios::binary); f.write((const char*)bytes.data(), bytes.size()); }
  assert(!loadDocument("/tmp/crea_bad.crea", &error));

  // Archivo ajeno.
  { std::ofstream f("/tmp/crea_txt.crea"); f << "hola"; }
  assert(!loadDocument("/tmp/crea_txt.crea", &error));
  std::remove(a.c_str());
  std::remove(b.c_str());
  std::remove("/tmp/crea_bad.crea");
  std::remove("/tmp/crea_txt.crea");
}

static void testSelectionRect() {
  Selection sel;
  sel.resize(RectI{0, 0, 128, 128});
  assert(!sel.active());
  sel.setRect(RectI{10, 20, 40, 30}, SelectMode::Replace);
  assert(sel.active());
  assert(sel.alphaAt(20, 30) == 255);
  assert(sel.alphaAt(60, 30) == 0);
  assert(sel.bounds().x == 10 && sel.bounds().w == 40 && sel.bounds().h == 30);

  sel.setRect(RectI{60, 20, 20, 30}, SelectMode::Add);
  assert(sel.alphaAt(65, 30) == 255 && sel.bounds().w == 70);

  sel.setRect(RectI{0, 0, 30, 128}, SelectMode::Subtract);
  assert(sel.alphaAt(20, 30) == 0 && sel.alphaAt(65, 30) == 255);

  sel.setRect(RectI{0, 0, 128, 128}, SelectMode::Intersect);
  assert(sel.alphaAt(20, 30) == 0 && sel.alphaAt(65, 30) == 255);

  sel.invert(RectI{0, 0, 128, 128});
  assert(sel.alphaAt(20, 30) == 255 && sel.alphaAt(65, 30) == 0);
  sel.clear();
  assert(!sel.active() && sel.alphaAt(20, 30) == 0);
}

static void testSelectionPolygonAndWand() {
  Selection sel;
  sel.resize(RectI{0, 0, 64, 64});
  std::vector<PointI> tri = {{4, 4}, {60, 4}, {4, 60}};
  sel.setPolygon(tri, SelectMode::Replace);
  assert(sel.alphaAt(8, 8) == 255);
  assert(sel.alphaAt(58, 58) == 0);
  // La hipotenusa queda suavizada: algún píxel con alfa parcial en su columna.
  bool partial = false;
  for (int y = 4; y < 60 && !partial; ++y) {
    uint8_t a = sel.alphaAt(59 - (y - 4), y);
    if (a > 0 && a < 255) partial = true;
  }
  assert(partial);

  TileCanvas source(64, 64);
  for (int y = 0; y < 32; ++y)
    for (int x = 0; x < 32; ++x) source.set(x, y, Color{10, 200, 40, 255});
  Selection wand;
  wand.resize(RectI{0, 0, 64, 64});
  wand.setWand(source, 5, 5, 0.05f, SelectMode::Replace);
  assert(wand.alphaAt(20, 20) == 255);
  assert(wand.alphaAt(40, 40) == 0);
  assert(wand.bounds().w <= 34 && wand.bounds().h <= 34);
}

static void testSelectionClipsPaint() {
  TileCanvas canvas(64, 64);
  Selection sel;
  sel.resize(canvas.bounds());
  sel.setRect(RectI{16, 16, 16, 16}, SelectMode::Replace);

  Brush b;
  b.radius = 20.0f;
  b.hardness = 1.0f;
  b.color = Color{20, 20, 200, 255};
  UndoStack undo;
  undo.beginStroke(canvas);
  StrokeEngine engine;
  engine.begin(canvas, b, 7, &sel.mask());
  traceShape(engine, ShapeKind::Line, 8, 32, 56, 32, 1.0f);
  engine.end(canvas);
  assert(undo.endStroke());

  // Dentro del rectángulo hay tinta; justo fuera, nada.
  assert(canvas.get(20, 20).a > 200);
  assert(canvas.get(30, 24).a > 200);
  assert(canvas.get(6, 32).a == 0);
  assert(canvas.get(50, 32).a == 0);
  assert(canvas.get(36, 32).a == 0);

  // El relleno también obedece al recorte.
  TileCanvas other(64, 64);
  other.floodFill(20, 20, Color{200, 20, 20, 255}, 0.1f, Blend::Normal, 1.0f, &sel.mask());
  assert(other.get(20, 20).a > 200);
  assert(other.get(6, 32).a == 0);
  assert(other.get(31, 31).a > 200);
}

static void testTransform() {
  TileCanvas canvas(64, 64);
  for (int y = 8; y < 24; ++y)
    for (int x = 8; x < 24; ++x) canvas.set(x, y, Color{200, 30, 30, 255});

  // Mover es exacto y no deja resto.
  RectI dst = transformRegion(canvas, RectI{8, 8, 16, 16}, TransformKind::Move, 10, 5);
  assert(dst.x == 18 && dst.y == 13);
  assert(canvas.get(8, 8).a == 0);
  assert(canvas.get(18, 13).a == 255);

  // Voltear horizontal lleva la esquina izquierda a la derecha.
  canvas.set(18, 13, Color{20, 20, 250, 255});
  transformRegion(canvas, dst, TransformKind::FlipH, 0, 0);
  assert(canvas.get(33, 13).b > 200 && canvas.get(18, 13).b < 100);

  // Escalar al 200 % duplica el área ocupada.
  RectI scaled = transformRegion(canvas, RectI{18, 13, 16, 16}, TransformKind::Scale, 2, 2);
  assert(scaled.w == 32 && scaled.h == 32);
  int opaque = 0;
  for (int y = scaled.y; y < scaled.bottom(); ++y)
    for (int x = scaled.x; x < scaled.right(); ++x)
      if (canvas.get(x, y).a > 128) ++opaque;
  assert(opaque > 700);

  // Rotar 180 no cambia los bounds.
  RectI rot = transformBounds(RectI{10, 10, 20, 10}, TransformKind::Rotate, 90, 0);
  assert(rot.w == 10 && rot.h == 20);
}

static void testTransformUndoExact() {
  TileCanvas canvas(64, 64);
  for (int y = 10; y < 26; ++y)
    for (int x = 10; x < 26; ++x)
      canvas.set(x, y, Color{(uint8_t)(x * 4), (uint8_t)(y * 4), 90, 255});

  std::vector<std::array<uint8_t, 4>> before;
  for (int y = 0; y < 64; ++y)
    for (int x = 0; x < 64; ++x) {
      Color c = canvas.get(x, y);
      before.push_back({c.r, c.g, c.b, c.a});
    }

  UndoStack undo;
  undo.beginStroke(canvas);
  // Extrae y limpia, como la sesión de transformación.
  TileCanvas floated(16, 16);
  for (int y = 0; y < 16; ++y)
    for (int x = 0; x < 16; ++x) {
      Color c = canvas.get(10 + x, 10 + y);
      floated.set(x, y, c);
      canvas.set(10 + x, 10 + y, Color{0, 0, 0, 0});
    }
  for (int y = 0; y < 16; ++y)
    for (int x = 0; x < 16; ++x) {
      Color c = floated.get(x, y);
      if (c.a) canvas.set(30 + x, 34 + y, c);
    }
  assert(undo.endStroke());
  assert(canvas.get(10, 10).a == 0 && canvas.get(30, 34).a == 255);

  assert(undo.undo(canvas));
  size_t i = 0;
  for (int y = 0; y < 64; ++y)
    for (int x = 0; x < 64; ++x, ++i) {
      Color c = canvas.get(x, y);
      assert(c.r == before[i][0] && c.g == before[i][1] && c.b == before[i][2] &&
             c.a == before[i][3]);
    }
}

static void testFillReference() {
  // La referencia manda: el relleno no cruza su marco aunque el destino esté vacío.
  TileCanvas target(80, 60);
  TileCanvas reference(80, 60);
  for (int y = 20; y < 40; ++y) {
    for (int x = 20; x < 60; ++x) {
      bool edge = x == 20 || x == 59 || y == 20 || y == 39;
      reference.set(x, y, edge ? Color{30, 60, 220, 255} : Color{0, 0, 0, 0});
    }
  }
  size_t changed = target.floodFill(40, 30, Color{240, 200, 40, 255}, 0.1f, Blend::Normal,
                                    1.0f, nullptr, &reference);
  assert(changed > 600);
  assert(target.get(40, 30).a == 255);
  assert(target.get(10, 30).a == 0);
  assert(target.get(59, 30).a == 0);   // el borde de la referencia no se pinta
  assert(target.get(58, 30).a == 255);

  // Un borde casi negro no se cruza aunque la tolerancia sea alta: sobre una zona
  // vacía cualquier tinta es borde, no un color parecido al blanco.
  TileCanvas dark(80, 60);
  for (int y = 20; y < 40; ++y)
    for (int x = 20; x < 60; ++x) {
      bool edge = x == 20 || x == 59 || y == 20 || y == 39;
      dark.set(x, y, edge ? Color{22, 22, 26, 255} : Color{0, 0, 0, 0});
    }
  assert(dark.floodFill(40, 30, Color{240, 200, 40, 255}, 0.5f, Blend::Normal, 1.0f, nullptr,
                        &dark) < 60 * 30);
  assert(dark.get(10, 30).a == 0);
  assert(dark.get(58, 30).a == 255);
}

static void testFilters() {
  TileCanvas canvas(32, 32);
  for (int y = 0; y < 16; ++y)
    for (int x = 0; x < 32; ++x) canvas.set(x, y, Color{20, 60, 200, 255});

  // Umbral: la mitad de arriba ya es oscura, se vuelve blanca arriba.
  canvas.set(4, 20, Color{30, 30, 30, 255});
  canvas.set(5, 20, Color{240, 240, 240, 255});
  FilterParams tp;
  tp.a = 128;
  applyFilter(canvas, RectI{4, 20, 2, 1}, FilterKind::Threshold, tp);
  assert(canvas.get(4, 20).r == 0 && canvas.get(5, 20).r == 255);

  // Sepia deja la relación cálida (rojo > azul).
  Color before = canvas.get(10, 4);
  applyFilter(canvas, RectI{10, 4, 1, 1}, FilterKind::Sepia, FilterParams{});
  Color after = canvas.get(10, 4);
  assert(after.r > after.b && after.a == before.a);

  // Desenfoque: el borde horizontal deja de ser duro.
  FilterParams bp;
  bp.a = 3;
  applyFilter(canvas, RectI{0, 0, 32, 32}, FilterKind::Blur, bp);
  Color edge = canvas.get(20, 16);
  assert(edge.a > 0 && edge.a < 255);

  // Pixelado: bloque uniforme.
  TileCanvas blocks(16, 16);
  for (int y = 0; y < 16; ++y)
    for (int x = 0; x < 16; ++x) blocks.set(x, y, Color{(uint8_t)(x * 16), 40, 90, 255});
  FilterParams pp;
  pp.a = 4;
  applyFilter(blocks, blocks.bounds(), FilterKind::Pixelate, pp);
  assert(blocks.get(0, 0).r == blocks.get(3, 3).r);
  assert(blocks.get(4, 0).r == blocks.get(7, 3).r);
  assert(blocks.get(0, 0).r != blocks.get(4, 0).r);

  // Ruido determinista con la misma semilla.
  TileCanvas n1(8, 8), n2(8, 8);
  for (int y = 0; y < 8; ++y)
    for (int x = 0; x < 8; ++x) n1.set(x, y, Color{120, 120, 120, 255});
  for (int y = 0; y < 8; ++y)
    for (int x = 0; x < 8; ++x) n2.set(x, y, Color{120, 120, 120, 255});
  FilterParams np;
  np.a = 40;
  np.seed = 7;
  applyFilter(n1, n1.bounds(), FilterKind::Noise, np);
  applyFilter(n2, n2.bounds(), FilterKind::Noise, np);
  assert(n1.get(3, 3).r == n2.get(3, 3).r);
  assert(n1.get(3, 3).r != 120);

  // El recorte deja intacto lo de fuera.
  TileCanvas clipCanvas(16, 16);
  Selection sel;
  sel.resize(clipCanvas.bounds());
  sel.setRect(RectI{0, 0, 8, 16}, SelectMode::Replace);
  FilterParams sp;
  sp.a = 60;
  applyFilter(clipCanvas, clipCanvas.bounds(), FilterKind::Noise, sp, &sel.mask());
  assert(clipCanvas.get(2, 2).a == 0);
  assert(clipCanvas.get(10, 2).a == 0);
}

static void testUndoRestoresSize() {
  TileCanvas canvas(64, 48);
  canvas.set(10, 10, Color{200, 20, 20, 255});
  UndoStack undo;
  undo.snapshot(canvas, canvas.bounds(), canvas.width(), canvas.height());
  canvas.resize(32, 24);
  canvas.shiftOrigin(-8, -8);
  assert(canvas.width() == 32 && canvas.get(2, 2).a == 255);

  int w = 0, h = 0;
  assert(undo.undo(canvas, &w, &h));
  assert(w == 64 && h == 48);
  assert(canvas.width() == 64 && canvas.get(10, 10).a == 255);
  assert(undo.redo(canvas, &w, &h));
  assert(w == 32 && canvas.width() == 32 && canvas.get(2, 2).a == 255);
}

static void testSelectionBoundary() {
  Selection sel;
  sel.resize(RectI{0, 0, 64, 64});
  sel.setRect(RectI{8, 8, 16, 16}, SelectMode::Replace);
  std::vector<RectI> edge = sel.boundary(RectI{0, 0, 64, 64}, 1);
  assert(!edge.empty());
  for (const RectI& r : edge) {
    assert(r.x >= 7 && r.right() <= 25 && r.y >= 7 && r.bottom() <= 25);
  }
  // El recorte desplaza la máscara con el contenido.
  sel.shift(-8, -8);
  assert(sel.alphaAt(0, 0) == 255 && sel.alphaAt(16, 16) == 0);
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
  testDocumentOrder();
  testLayerMask();
  testDocumentHistory();
  testDuplicateLayer();
  testCurveEval();
  testBrushPresets();
  testUserPaperTexture();
  testPaperGrain();
  testWatercolorSpread();
  testStabilizeHysteresis();
  testSmudgeDragsColor();
  testAirbrushBuildup();
  testBrushSerialization();
  testPresetStore();
  testBrushCurves();
  testTipShapes();
  testVelocityDynamics();
  testScatterDeterministic();
  testBlendModes();
  testEightLayersDeterministic();
  testHistoryCoalesce();
  testCompositeRegionOffset();
  testDocumentRoundTripBattery();
  testLargeCompositeDeterministic();
  testDocumentRoundTrip();
  testSelectionRect();
  testSelectionPolygonAndWand();
  testSelectionClipsPaint();
  testSelectionBoundary();
  testUndoRestoresSize();
  testFilters();
  testFillReference();
  testTransformUndoExact();
  testTransform();
  std::puts("core_test: OK");
  return 0;
}
