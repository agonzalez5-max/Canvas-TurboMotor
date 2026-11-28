#import "CanvasView.h"
#import "Theme.h"

#include <algorithm>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <vector>

#include "core/Brush.h"
#include "core/CanvasRenderer.h"
#include "core/Document.h"
#include "core/BrushPresets.h"
#include "core/Filters.h"
#include "core/Selection.h"
#include "core/TextureAtlas.h"
#include "core/Transform.h"
#import "Localize.h"
#import "KeyMap.h"
#import "MetalCompositor.h"
#include "core/DocumentHistory.h"
#include "core/DocumentIO.h"
#include "core/Shapes.h"
#include "core/StrokeEngine.h"
#include "core/TileCanvas.h"
#include "core/UndoStack.h"
#include "core/base/Stats.h"
#include "core/input/SampleQueue.h"
#include "core/input/StrokeSample.h"

static const CGFloat kMinZoom = 0.02;
static const CGFloat kMaxZoom = 32.0;
static const int kDefaultW = 1920;
static const int kDefaultH = 1080;

static void releasePixels(void* info, const void* data, size_t size) {
  (void)info; (void)size;
  free(const_cast<void*>(data));
}

static void rotatePoint(float& x, float& y, float angle) {
  float c = std::cos(angle), s = std::sin(angle);
  float nx = x * c - y * s;
  float ny = x * s + y * c;
  x = nx; y = ny;
}

static NSColor* colorFromColor(Color c) {
  return [NSColor colorWithSRGBRed:c.r / 255.0 green:c.g / 255.0 blue:c.b / 255.0 alpha:1.0];
}

@interface CanvasView () {
  std::unique_ptr<Document> _doc;
  std::unique_ptr<UndoStack> _undo;
  std::unique_ptr<DocumentHistory> _layerHistory;
  std::vector<char> _history;          // 'p' píxel, 'l' capa
  std::vector<Layer*> _pixelLayers;    // capa de cada paso de píxel
  std::vector<char> _redoHistory;
  std::vector<Layer*> _redoPixelLayers;
  std::vector<uint8_t> _pixelIsMask;
  std::vector<uint8_t> _redoIsMask;
  std::unique_ptr<SampleQueue> _queue;
  std::unique_ptr<StrokeEngine> _engine;
  std::vector<std::string> _historyLabels;
  std::vector<std::string> _redoLabels;
  std::unique_ptr<BrushPresetStore> _presetStore;
  std::unique_ptr<Selection> _selection;
  std::vector<PointI> _lassoPoints;
  BOOL _selecting;
  NSPoint _selectStart;
  NSPoint _selectCurrent;
  int _selectMode;
  CGFloat _wandTolerance;
  int _antPhase;
  std::vector<RectI> _antsCache;
  uint64_t _antsKey;
  uint64_t _selectionRevision;
  BOOL _transforming;
  BOOL _quickMaskOn;
  std::unique_ptr<TileCanvas> _quickMask;
  GuideMode _guideMode;
  std::unique_ptr<StrokeEngine> _mirrorEngine;
  NSPoint _vanishing;
  float _guideAngle;
  BOOL _guideAngleSet;
  std::unique_ptr<TileCanvas> _floatSrc;
  RectI _floatRect;
  RectI _transformCover;
  NSPoint _transformDragStart;
  int _transformDX, _transformDY;
  std::vector<uint8_t> _coverPixels;
  NSTimer* _antTimer;
  Brush _toolBrushes[3];
  CGFloat _fillTolerance;
  Brush* _brush;
  CanvasTool _tool;
  NSPoint _cam;
  CGFloat _rotation;
  CGFloat _zoom;
  NSPoint _lastPoint;
  NSPoint _lastView;
  NSPoint _hover;
  NSPoint _panLast;
  NSPoint _shapeStart;
  NSPoint _shapeCurrent;
  BOOL _strokeActive;
  BOOL _shapeActive;
  BOOL _panning;
  BOOL _spaceDown;
  BOOL _tabletNear;
  BOOL _cursorHidden;
  NSTimer* _timer;
  NSTrackingArea* _tracking;
  Stats _stats;
  int _tickCount;
  CGImageRef _cacheImage;
  RectI _cacheRegion;
  CGFloat _cacheZoom, _cacheRotation, _cacheScale;
  NSPoint _cacheCam;
  uint64_t _cacheRevision;
  CGImageRef _bgImage;
  uint64_t _bgRevision;
  CGImageRef _fgImage;
  uint64_t _fgRevision;
  MetalCompositor* _metal;
  BOOL _forceCpu;
  int _gpuLayers;
  int _gpuTiles;
  BOOL _gpu;
  double _gpuMs;
  BOOL _dirty;
}

- (void)pushHistory:(char)kind layer:(Layer*)layer label:(NSString*)label mask:(BOOL)mask;
@end

@implementation CanvasView

- (instancetype)initWithFrame:(NSRect)frame {
  if ((self = [super initWithFrame:frame])) {
    self.wantsLayer = YES;
    self.layer.masksToBounds = YES;
    _doc = std::make_unique<Document>(kDefaultW, kDefaultH);
    _undo = std::make_unique<UndoStack>(300);
    _layerHistory = std::make_unique<DocumentHistory>(120);
    _queue = std::make_unique<SampleQueue>(8192);
    _engine = std::make_unique<StrokeEngine>();
  _vanishing = NSMakePoint(1200, 700);

    _forceCpu = getenv("CSP_CPU") != nullptr;
    _metal = [MetalCompositor shared];
    _selection = std::make_unique<Selection>();
    _selection->resize(_doc->bounds());
    _wandTolerance = 0.12;
    _presetStore = std::make_unique<BrushPresetStore>();
    _presetStore->load(nullptr);
    NSString* savedPaper = [NSUserDefaults.standardUserDefaults stringForKey:@"paperTexture"];
    if (savedPaper.length > 0) [self loadPaperGrayFromPath:savedPaper error:nullptr];
    if (const BrushPreset* preset = brushPresetById("pincel")) _toolBrushes[0] = preset->brush;
    if (const BrushPreset* preset = brushPresetById("lapiz")) _toolBrushes[1] = preset->brush;
    if (const BrushPreset* preset = brushPresetById("borrador-suave"))
      _toolBrushes[2] = preset->brush;

    _brush = &_toolBrushes[0];
    _fillTolerance = 0.12;
    _tool = CanvasToolBrush;
    _zoom = 0.3;
    _cam = NSMakePoint(_doc->width() / 2.0, _doc->height() / 2.0);
    _hover = NSMakePoint(-1000, -1000);

    _timer = [NSTimer timerWithTimeInterval:1.0 / 120.0
                                     target:self
                                   selector:@selector(tick:)
                                   userInfo:nil
                                    repeats:YES];
    _timer.tolerance = 0.001;
    [[NSRunLoop mainRunLoop] addTimer:_timer forMode:NSRunLoopCommonModes];
  }
  return self;
}

- (void)dealloc {
  [_timer invalidate];
  [_antTimer invalidate];
  if (_cacheImage) CGImageRelease(_cacheImage);
  if (_bgImage) CGImageRelease(_bgImage);
  if (_fgImage) CGImageRelease(_fgImage);
}

- (BOOL)isFlipped { return YES; }
- (BOOL)acceptsFirstResponder { return YES; }
- (BOOL)acceptsFirstMouse:(NSEvent*)event { (void)event; return YES; }

// El lienzo es un único elemento accesible: se anuncia su tamaño, el zoom y la
// herramienta activa, y las teclas de dibujo siguen funcionando con él enfocado.
- (BOOL)isAccessibilityElement { return YES; }
- (NSString*)accessibilityRole { return NSAccessibilityGroupRole; }
- (NSString*)accessibilityLabel { return L(@"Lienzo"); }
- (NSString*)accessibilityValue {
  return [NSString stringWithFormat:@"%d × %d, %d %%, %@", self.canvasWidth, self.canvasHeight,
                                    (int)llround(self.zoom * 100), self.toolName];
}
- (NSString*)accessibilityHelp {
  return L(@"Dibuja aquí; flechas y Tab siguen disponibles.");
}
- (void)notifyAccessibilityValue {
  if (!NSApp.isActive) return;
  NSAccessibilityPostNotification(self, NSAccessibilityValueChangedNotification);
}

- (void)updateTrackingAreas {
  [super updateTrackingAreas];
  if (_tracking) [self removeTrackingArea:_tracking];
  _tracking = [[NSTrackingArea alloc]
      initWithRect:self.bounds
           options:NSTrackingMouseMoved | NSTrackingMouseEnteredAndExited |
                   NSTrackingActiveInKeyWindow | NSTrackingInVisibleRect
             owner:self
          userInfo:nil];
  [self addTrackingArea:_tracking];
}

#pragma mark - Propiedades

- (int)canvasWidth { return _doc->width(); }
- (int)canvasHeight { return _doc->height(); }

- (TileCanvas*)layerCanvas {
  Layer* layer = _doc->active();
  if (!layer) layer = _doc->addLayer();
  return &layer->pixels();
}

- (int)layerCount { return (int)_doc->layerCount(); }
- (int)activeLayerIndex { return _doc->activeIndex(); }
- (BOOL)activeLayerLocked { return _doc->active() ? _doc->active()->props().locked : NO; }

- (size_t)tileCount {
  size_t total = 0;
  for (size_t i = 0; i < _doc->layerCount(); ++i) total += _doc->layer((int)i).pixels().tileCount();
  return total;
}

- (uint64_t)documentRevision { return _doc->revision(); }

// Con una sola capa visible y opaca la composición es la propia capa: se evita
// recorrer la pila por píxel.
- (void)forceCpu:(BOOL)value {
  _forceCpu = value;
}

- (BOOL)anyMask {
  for (int i = 0; i < (int)_doc->layerCount(); ++i)
    if (_doc->layer(i).hasMask()) return YES;
  return NO;
}

- (BOOL)singleLayerFlatten {
  if (_doc->layerCount() != 1) return NO;
  const Layer& layer = _doc->layer(0);
  return layer.props().visible && layer.props().opacity >= 0.999f &&
         layer.props().blend == Blend::Normal && !layer.hasMask();
}

- (Color)compositeColorAtX:(int)x y:(int)y {
  uint8_t pixel[4] = {0, 0, 0, 0};
  _doc->composite(RectI{x, y, 1, 1}, pixel, 1, Color{0, 0, 0, 0});
  return Color{pixel[0], pixel[1], pixel[2], pixel[3]};
}

- (void)resizeDocumentToWidth:(int)width height:(int)height {
  for (size_t i = 0; i < _doc->layerCount(); ++i) {
    Layer& layer = _doc->layer((int)i);
    layer.pixels().resize(width, height);
    if (layer.hasMask()) layer.mask()->resize(width, height);
  }
  _doc->bumpRevision();
  _selection->resize(_doc->bounds());
  if (_quickMaskOn) _quickMask = std::make_unique<TileCanvas>(width, height);
  _dirty = YES;
  _cam = NSMakePoint(width / 2.0, height / 2.0);
}

- (BOOL)dirty { return _dirty; }

+ (NSString*)recoveryPath {
  NSArray* dirs = NSSearchPathForDirectoriesInDomains(NSApplicationSupportDirectory,
                                                     NSUserDomainMask, YES);
  NSString* base = dirs.firstObject;
  if (!base) base = NSTemporaryDirectory();
  NSString* dir = [base stringByAppendingPathComponent:@"ReplicaCSP"];
  [[NSFileManager defaultManager] createDirectoryAtPath:dir
                            withIntermediateDirectories:YES
                                             attributes:nil
                                                  error:nil];
  return [dir stringByAppendingPathComponent:@"recuperacion.crea"];
}

- (BOOL)autosaveNow {
  if (!_dirty || _engine->active()) return YES;
  std::string message;
  if (!saveDocument(*_doc, CanvasView.recoveryPath.fileSystemRepresentation, {}, &message)) return NO;
  _dirty = NO;
  return YES;
}

- (BOOL)restoreFromRecovery {
  NSFileManager* fm = [NSFileManager defaultManager];
  NSString* path = CanvasView.recoveryPath;
  if (![fm fileExistsAtPath:path]) return NO;
  NSError* error = nil;
  if (![self loadFromURL:[NSURL fileURLWithPath:path] error:&error]) return NO;
  _dirty = YES;
  return YES;
}

- (void)pushHistory:(char)kind layer:(Layer*)layer {
  [self pushHistory:kind layer:layer label:(kind == 'p' ? L(@"Píxeles") : L(@"Capa")) mask:NO];
}

- (void)pushHistory:(char)kind layer:(Layer*)layer label:(NSString*)label {
  [self pushHistory:kind layer:layer label:label mask:NO];
}

- (void)pushHistory:(char)kind layer:(Layer*)layer label:(NSString*)label mask:(BOOL)mask {
  _dirty = YES;
  _history.push_back(kind);
  _historyLabels.push_back(label ? label.UTF8String : "");
  _redoLabels.clear();
  if (kind == 'p') {
    _pixelLayers.push_back(layer);
    _pixelIsMask.push_back(mask ? 1 : 0);
  }
  _redoHistory.clear();
  _redoPixelLayers.clear();
  _redoIsMask.clear();
  while (_history.size() > 300) {
    if (_history.front() == 'p' && !_pixelLayers.empty()) {
      _pixelLayers.erase(_pixelLayers.begin());
      if (!_pixelIsMask.empty()) _pixelIsMask.erase(_pixelIsMask.begin());
    }
    _history.erase(_history.begin());
    if (!_historyLabels.empty()) _historyLabels.erase(_historyLabels.begin());
  }
  if (self.onHistoryChanged) self.onHistoryChanged();
}

#pragma mark - Historial

- (NSInteger)historyCount { return (NSInteger)_historyLabels.size(); }

- (NSString*)historyTitleAtIndex:(NSInteger)index {
  if (index < 0 || index >= (NSInteger)_historyLabels.size()) return @"";
  return [NSString stringWithUTF8String:_historyLabels[(size_t)index].c_str()];
}

- (NSInteger)redoCount { return (NSInteger)_redoLabels.size(); }

- (NSString*)redoTitleAtIndex:(NSInteger)index {
  if (index < 0 || index >= (NSInteger)_redoLabels.size()) return @"";
  const std::string& t = _redoLabels[_redoLabels.size() - 1 - (size_t)index];
  return [NSString stringWithUTF8String:t.c_str()];
}

- (void)jumpToHistory:(NSInteger)index {
  // index = pasos que deben quedar aplicados (0 = estado inicial).
  while ((NSInteger)_history.size() > index && !_history.empty()) [self undo];
  while ((NSInteger)_history.size() < index && !_redoHistory.empty()) [self redo];
}

- (NSString*)layerNameAtIndex:(int)index {
  if (index < 0 || index >= [self layerCount]) return @"";
  return [NSString stringWithUTF8String:_doc->layer(index).props().name.c_str()];
}

- (BOOL)layerVisibleAtIndex:(int)index {
  if (index < 0 || index >= [self layerCount]) return NO;
  return _doc->layer(index).props().visible;
}

- (CGFloat)layerOpacityAtIndex:(int)index {
  if (index < 0 || index >= [self layerCount]) return 1.0;
  return _doc->layer(index).props().opacity;
}

- (void)selectLayer:(int)index {
  if (_engine->active()) return;
  if (_doc->setActive(index)) {
    [self setNeedsDisplay:YES];
    [self notify];
  }
}

- (void)addLayer {
  if (_engine->active()) return;
  _doc->addLayer();
  [self pushHistory:'l' layer:nullptr];
  [self setNeedsDisplay:YES];
  [self notify];
}

- (void)deleteActiveLayer {
  if (_engine->active()) return;
  if (_doc->layerCount() <= 1) return;
  _layerHistory->removeLayer(*_doc, _doc->activeIndex());
  [self pushHistory:'l' layer:nullptr];
  [self setNeedsDisplay:YES];
  [self notify];
}

- (void)duplicateActiveLayer {
  if (_engine->active()) return;
  auto copy = _doc->duplicateLayer(_doc->activeIndex());
  if (!copy) return;
  _layerHistory->insertLayer(*_doc, _doc->activeIndex() + 1, std::move(copy));
  [self pushHistory:'l' layer:nullptr];
  [self setNeedsDisplay:YES];
  [self notify];
}

- (void)moveActiveLayerBy:(int)delta {
  if (_engine->active()) return;
  int index = _doc->activeIndex();
  int to = std::min([self layerCount] - 1, std::max(0, index + delta));
  if (to == index) return;
  if (_layerHistory->moveLayer(*_doc, index, to)) {
    [self pushHistory:'l' layer:nullptr];
    [self setNeedsDisplay:YES];
    [self notify];
  }
}

- (BOOL)moveLayerFrom:(int)from to:(int)to {
  if (_engine->active()) return NO;
  if (from == to || from < 0 || to < 0 || from >= [self layerCount] || to >= [self layerCount])
    return NO;
  if (!_layerHistory->moveLayer(*_doc, from, to)) return NO;
  [self pushHistory:'l' layer:nullptr];
  [self setNeedsDisplay:YES];
  [self notify];
  return YES;
}

- (void)setLayerVisible:(BOOL)visible atIndex:(int)index {
  if (index < 0 || index >= [self layerCount]) return;
  LayerProps props = _doc->layer(index).props();
  props.visible = visible;
  if (_layerHistory->setProps(*_doc, index, props)) {
    [self pushHistory:'l' layer:nullptr];
    [self setNeedsDisplay:YES];
  }
}

- (void)setLayerOpacity:(CGFloat)opacity atIndex:(int)index {
  if (index < 0 || index >= [self layerCount]) return;
  LayerProps props = _doc->layer(index).props();
  props.opacity = std::min(1.0f, std::max(0.0f, (float)opacity));
  if (_layerHistory->setProps(*_doc, index, props)) {
    [self pushHistory:'l' layer:nullptr];
    [self setNeedsDisplay:YES];
  }
}

- (int)layerBlendAtIndex:(int)index {
  if (index < 0 || index >= [self layerCount]) return 0;
  return (int)_doc->layer(index).props().blend;
}

- (void)setLayerBlend:(int)blend atIndex:(int)index {
  if (index < 0 || index >= [self layerCount]) return;
  LayerProps props = _doc->layer(index).props();
  props.blend = static_cast<Blend>(std::min(4, std::max(0, blend)));
  if (_layerHistory->setProps(*_doc, index, props)) {
    [self pushHistory:'l' layer:nullptr];
    [self setNeedsDisplay:YES];
  }
}

- (BOOL)layerHasMaskAtIndex:(int)index {
  if (index < 0 || index >= [self layerCount]) return NO;
  return _doc->layer(index).hasMask();
}

- (void)toggleLayerMaskAtIndex:(int)index {
  if (index < 0 || index >= [self layerCount]) return;
  if (_layerHistory->toggleMask(*_doc, index, ![self layerHasMaskAtIndex:index])) {
    [self pushHistory:'l' layer:nullptr];
    [self setNeedsDisplay:YES];
  }
}

- (void)renameLayerAtIndex:(int)index to:(NSString*)name {
  if (index < 0 || index >= [self layerCount]) return;
  LayerProps props = _doc->layer(index).props();
  props.name = name.UTF8String;
  if (_layerHistory->setProps(*_doc, index, props)) {
    [self pushHistory:'l' layer:nullptr];
    [self notify];
  }
}

- (int)brushPresetCount { return (int)_presetStore->all().size(); }

- (NSString*)brushPresetNameAtIndex:(int)index {
  auto list = _presetStore->all();
  if (index < 0 || index >= (int)list.size()) return @"";
  return [NSString stringWithUTF8String:list[(size_t)index]->name.c_str()];
}

- (BOOL)brushPresetIsUserAtIndex:(int)index {
  auto list = _presetStore->all();
  if (index < 0 || index >= (int)list.size()) return NO;
  return list[(size_t)index]->user ? YES : NO;
}

- (BOOL)saveCurrentPresetNamed:(NSString*)name error:(NSError**)error {
  if (!_brush) return NO;
  int index = _presetStore->add(name.UTF8String ?: "", *_brush);
  if (index < 0) {
    if (error) *error = [NSError errorWithDomain:@"ReplicaCSP" code:6
                                          userInfo:@{NSLocalizedDescriptionKey :
                                                         @"Llegaste al máximo de pinceles guardados."}];
    return NO;
  }
  std::string message;
  if (!_presetStore->save(&message)) {
    _presetStore->removeAt((size_t)index);
    if (error) *error = [NSError errorWithDomain:@"ReplicaCSP" code:7
                                          userInfo:@{NSLocalizedDescriptionKey :
                                                         [NSString stringWithUTF8String:message.c_str()]}];
    return NO;
  }
  return YES;
}

- (BOOL)deleteBrushPresetAtIndex:(int)index error:(NSError**)error {
  (void)error;
  auto list = _presetStore->all();
  if (index < 0 || index >= (int)list.size() || !list[(size_t)index]->user) return NO;
  size_t userIndex = (size_t)index - brushPresets().size();
  if (!_presetStore->removeAt(userIndex)) return NO;
  _presetStore->save(nullptr);
  return YES;
}

- (void)applyBrushPresetAtIndex:(int)index {
  auto list = _presetStore->all();
  if (index < 0 || index >= (int)list.size() || !_brush) return;
  const BrushPreset* preset = list[(size_t)index];
  Brush b = preset->brush;
  if (b.mode == Blend::Erase || b.mode == Blend::Smudge) b.color = _brush->color;
  b.opacity = _brush->opacity;
  *_brush = b;
  if (self.onBrushChanged) self.onBrushChanged();
  [self setNeedsDisplay:YES];
  [self notify];
}

- (BOOL)loadPaperGrayFromPath:(NSString*)path error:(NSError**)error {
  CGImageSourceRef source = CGImageSourceCreateWithURL(
      (__bridge CFURLRef)[NSURL fileURLWithPath:path], nullptr);
  if (!source) {
    if (error) *error = [NSError errorWithDomain:@"ReplicaCSP" code:8
                                          userInfo:@{NSLocalizedDescriptionKey :
                                                         @"No se pudo leer la textura."}];
    return NO;
  }
  CGImageRef image = CGImageSourceCreateImageAtIndex(source, 0, nullptr);
  CFRelease(source);
  if (!image) {
    if (error) *error = [NSError errorWithDomain:@"ReplicaCSP" code:9
                                          userInfo:@{NSLocalizedDescriptionKey :
                                                         @"La imagen de textura no es válida."}];
    return NO;
  }
  const size_t w = 256, h = 256;
  std::vector<uint8_t> gray(w * h);
  CGColorSpaceRef space = CGColorSpaceCreateDeviceGray();
  CGContextRef ctx = CGBitmapContextCreate(gray.data(), w, h, 8, w, space,
                                           kCGImageAlphaNone);
  CGColorSpaceRelease(space);
  if (!ctx) {
    CGImageRelease(image);
    return NO;
  }
  CGContextSetInterpolationQuality(ctx, kCGInterpolationHigh);
  CGContextDrawImage(ctx, CGRectMake(0, 0, (CGFloat)w, (CGFloat)h), image);
  CGImageRelease(image);
  CGContextRelease(ctx);

  std::string message;
  bool ok = TextureAtlas::setUser(std::move(gray), (int)w, (int)h, &message);
  if (!ok) {
    if (error) *error = [NSError errorWithDomain:@"ReplicaCSP" code:10
                                          userInfo:@{NSLocalizedDescriptionKey :
                                                         [NSString stringWithUTF8String:message.c_str()]}];
    return NO;
  }
  TextureAtlas::setUserPath(path.fileSystemRepresentation);
  [NSUserDefaults.standardUserDefaults setObject:path forKey:@"paperTexture"];
  return YES;
}

- (BOOL)setPaperTextureFromURL:(NSURL*)url error:(NSError**)error {
  if (!url.path) return NO;
  return [self loadPaperGrayFromPath:url.path error:error];
}

- (void)clearPaperTexture {
  TextureAtlas::clearUser();
  [NSUserDefaults.standardUserDefaults removeObjectForKey:@"paperTexture"];
}

- (BOOL)hasPaperTexture { return TextureAtlas::hasUser() ? YES : NO; }

- (CGFloat)brushGrain { return _brush ? _brush->grain : 0.0f; }
- (void)setBrushGrain:(CGFloat)value {
  if (!_brush) return;
  _brush->grain = std::min(1.0f, std::max(0.0f, (float)value));
  [self brushChanged];
}

- (Curve*)curveFor:(int)which {
  if (!_brush) return nullptr;
  switch (which) {
    case 0: return &_brush->pressureSize;
    case 1: return &_brush->pressureOpacity;
    case 2: return &_brush->pressureFlow;
  }
  return nullptr;
}

- (int)pressureCurvePointCount:(int)which {
  Curve* c = [self curveFor:which];
  return c ? c->count() : 0;
}

- (NSPoint)pressureCurvePoint:(int)index of:(int)which {
  Curve* c = [self curveFor:which];
  if (!c || index < 0 || index >= c->count()) return NSZeroPoint;
  return NSMakePoint(c->x(index), c->y(index));
}

- (void)setPressureCurvePoint:(int)index of:(int)which to:(NSPoint)point {
  Curve* c = [self curveFor:which];
  if (!c) return;
  if (index >= c->count()) c->reset();
  c->setPoint(index, point.x, point.y);
  if (self.onBrushChanged) self.onBrushChanged();
  [self setNeedsDisplay:YES];
}

- (void)resetPressureCurve:(int)which {
  Curve* c = [self curveFor:which];
  if (!c) return;
  c->set({{0.0f, 0.0f}, {1.0f, 1.0f}});
  if (self.onBrushChanged) self.onBrushChanged();
  [self setNeedsDisplay:YES];
}

- (void)setTool:(CanvasTool)tool {
  if (tool == _tool) return;
  if (_transforming) [self commitTransform];
  _tool = tool;
  [self notifyAccessibilityValue];
  switch (tool) {
    case CanvasToolBrush:
    case CanvasToolLine:
    case CanvasToolRect:
    case CanvasToolEllipse:
    case CanvasToolFill:
    case CanvasToolPicker:
      _brush = &_toolBrushes[0];
      break;
    case CanvasToolPencil: _brush = &_toolBrushes[1]; break;
    case CanvasToolEraser: _brush = &_toolBrushes[2]; break;
    case CanvasToolHand:
    case CanvasToolSelectRect:
    case CanvasToolLasso:
    case CanvasToolWand:
    case CanvasToolTransform:
      break;
  }
  if (self.onToolChanged) self.onToolChanged();
  if (self.onBrushChanged) self.onBrushChanged();
  [self.window invalidateCursorRectsForView:self];
  [self setNeedsDisplay:YES];
  [self notify];
}

- (NSString*)toolName {
  switch (_tool) {
    case CanvasToolBrush: return L(@"Pincel");
    case CanvasToolPencil: return L(@"Lápiz");
    case CanvasToolEraser: return L(@"Borrador");
    case CanvasToolFill: return L(@"Relleno");
    case CanvasToolLine: return L(@"Línea");
    case CanvasToolRect: return L(@"Rectángulo");
    case CanvasToolEllipse: return L(@"Elipse");
    case CanvasToolPicker: return L(@"Cuentagotas");
    case CanvasToolHand: return L(@"Mano");
    case CanvasToolSelectRect: return L(@"Marco");
    case CanvasToolLasso: return L(@"Lazo");
    case CanvasToolWand: return L(@"Varita");
    case CanvasToolTransform: return L(@"Transformar");
  }
  return @"";
}

- (CGFloat)zoom { return _zoom; }
- (void)setZoom:(CGFloat)zoom { [self zoomTo:zoom around:NSMakePoint(NSMidX(self.bounds), NSMidY(self.bounds))]; }

- (CGFloat)rotation { return _rotation; }
- (void)setRotation:(CGFloat)rotation {
  _rotation = std::remainder(rotation, 2.0 * M_PI);
  [self setNeedsDisplay:YES];
  if (self.onViewChanged) self.onViewChanged();
  [self notify];
}

- (CGFloat)brushRadius { return _brush->radius; }
- (CGFloat)brushHardness { return _brush->hardness; }
- (CGFloat)brushOpacity { return _brush->opacity; }
- (CGFloat)brushFlow { return _brush->flow; }
- (CGFloat)brushSpacing { return _brush->spacing; }
- (CGFloat)brushSmoothing { return _brush->smoothing; }
- (CGFloat)pressureSize { return _brush->sizePressure; }
- (CGFloat)pressureOpacity { return _brush->opacityPressure; }
- (CGFloat)brushRoundness { return _brush->roundness; }
- (CGFloat)brushAngle { return _brush->angle * 180.0 / M_PI; }
- (CGFloat)tiltSize { return _brush->tiltSize; }
- (CGFloat)taperIn { return _brush->taperIn; }
- (CGFloat)taperOut { return _brush->taperOut; }
- (NSColor*)currentColor { return colorFromColor(_brush->color); }

#pragma mark - Métricas

- (void)notify {
  if (!self.onStatus) return;
  double mb = (double)[self tileCount] * 256.0 * 256.0 * 4.0 / (1024.0 * 1024.0);
  (void)mb;
  self.onStatus([NSString stringWithFormat:@"%@ · %.0f%%", [self toolName], _zoom * 100.0]);
}

#pragma mark - API de pincel

- (void)brushChanged {
  if (self.onBrushChanged) self.onBrushChanged();
  [self setNeedsDisplay:YES];
  [self notify];
}

- (void)setColor:(NSColor*)color {
  NSColor* rgb = [color colorUsingColorSpace:[NSColorSpace sRGBColorSpace]];
  _brush->color = Color{(uint8_t)std::lround(rgb.redComponent * 255.0),
                        (uint8_t)std::lround(rgb.greenComponent * 255.0),
                        (uint8_t)std::lround(rgb.blueComponent * 255.0), 255};
  if (self.onBrushChanged) self.onBrushChanged();
}

- (void)setRadius:(CGFloat)radius {
  _brush->radius = std::max(0.5f, (float)radius);
  [self brushChanged];
}
- (void)setHardness:(CGFloat)value {
  _brush->hardness = std::min(0.995f, std::max(0.0f, (float)value));
  [self brushChanged];
}
- (void)setOpacity:(CGFloat)value {
  _brush->opacity = std::min(1.0f, std::max(0.01f, (float)value));
  [self brushChanged];
}
- (void)setFlow:(CGFloat)value {
  _brush->flow = std::min(1.0f, std::max(0.02f, (float)value));
  [self brushChanged];
}
- (void)setSpacing:(CGFloat)value {
  _brush->spacing = std::min(2.0f, std::max(0.02f, (float)value));
  [self brushChanged];
}
- (void)setSmoothing:(CGFloat)value {
  _brush->smoothing = std::min(0.95f, std::max(0.0f, (float)value));
  [self brushChanged];
}
- (void)setPressureSize:(CGFloat)value {
  _brush->sizePressure = std::min(1.0f, std::max(0.0f, (float)value));
  [self brushChanged];
}
- (void)setPressureOpacity:(CGFloat)value {
  _brush->opacityPressure = std::min(1.0f, std::max(0.0f, (float)value));
  [self brushChanged];
}
- (void)setRoundness:(CGFloat)value {
  _brush->roundness = std::min(1.0f, std::max(0.05f, (float)value));
  [self brushChanged];
}
- (void)setAngleDegrees:(CGFloat)degrees {
  _brush->angle = (float)(degrees * M_PI / 180.0);
  [self brushChanged];
}
- (void)setTiltSize:(CGFloat)value {
  _brush->tiltSize = std::min(1.0f, std::max(0.0f, (float)value));
  [self brushChanged];
}
- (void)setTaperIn:(CGFloat)value {
  _brush->taperIn = std::max(0.0f, (float)value);
  [self brushChanged];
}
- (void)setTaperOut:(CGFloat)value {
  _brush->taperOut = std::max(0.0f, (float)value);
  [self brushChanged];
}
- (CGFloat)stabilizeHold { return _brush->stabilizeHold; }
- (void)setStabilizeHold:(CGFloat)value {
  _brush->stabilizeHold = std::min(1.0f, std::max(0.0f, (float)value));
  [self brushChanged];
}

- (void)setAngleFollowsDirection:(BOOL)value {
  _brush->angleFollowsDirection = value;
  [self brushChanged];
}

- (BOOL)angleFollowsDirection { return _brush->angleFollowsDirection; }

- (void)setFillTolerance:(CGFloat)value {
  _fillTolerance = std::min(1.0f, std::max(0.0f, (float)value));
  [self notify];
}

- (CGFloat)fillTolerance { return _fillTolerance; }

#pragma mark - Acciones

- (BOOL)canUndo { return !_engine->active() && !_history.empty(); }
- (BOOL)canRedo { return !_engine->active() && !_redoHistory.empty(); }

- (void)undo {
  if (_engine->active() || _history.empty()) return;
  char kind = _history.back();
  _history.pop_back();
  BOOL wasMask = _pixelIsMask.empty() ? NO : _pixelIsMask.back() == 1;
  if (!_pixelIsMask.empty()) _pixelIsMask.pop_back();
  if (kind == 'p') {
    Layer* layer = _pixelLayers.back();
    _pixelLayers.pop_back();
    if (wasMask && _quickMask) {
      int w = 0, h = 0;
      _undo->undo(*_quickMask, &w, &h);
      _selection->setFromMask(*_quickMask);
      [self selectionChanged];
    } else if (layer) {
      int w = 0, h = 0;
      if (getenv("CSP_TRACE")) fprintf(stderr, "undo kind=p layer=%p\n", (void*)layer);
      _undo->undo(layer->pixels(), &w, &h);
      if (w > 0) [self resizeAllLayersToWidth:w height:h];
      if (getenv("CSP_TRACE")) fprintf(stderr, "undo done %dx%d\n", w, h);
    }
  } else {
    _layerHistory->undo(*_doc);
  }
  _redoHistory.push_back(kind);
  if (kind == 'p') {
    _redoPixelLayers.push_back(wasMask ? nullptr : _doc->active());
    _redoIsMask.push_back(wasMask ? 1 : 0);
  }
  _redoLabels.push_back(_historyLabels.empty() ? "" : _historyLabels.back());
  if (!_historyLabels.empty()) _historyLabels.pop_back();
  _dirty = YES;
  _cacheRevision = 0;
  [self setNeedsDisplay:YES];
  [self notify];
  if (self.onHistoryChanged) self.onHistoryChanged();
}

- (void)redo {
  if (_engine->active() || _redoHistory.empty()) return;
  char kind = _redoHistory.back();
  _redoHistory.pop_back();
  BOOL isMask = _redoIsMask.empty() ? NO : _redoIsMask.back() == 1;
  if (!_redoIsMask.empty()) _redoIsMask.pop_back();
  if (kind == 'p') {
    Layer* layer = _redoPixelLayers.back();
    _redoPixelLayers.pop_back();
    if (isMask && _quickMask) {
      int w = 0, h = 0;
      _undo->redo(*_quickMask, &w, &h);
      _selection->setFromMask(*_quickMask);
      [self selectionChanged];
    } else if (layer) {
      int w = 0, h = 0;
      _undo->redo(layer->pixels(), &w, &h);
      if (w > 0) [self resizeAllLayersToWidth:w height:h];
    }
  } else {
    _layerHistory->redo(*_doc);
  }
  _history.push_back(kind);
  if (kind == 'p') {
    _pixelLayers.push_back(nullptr);
    _pixelIsMask.push_back(isMask ? 1 : 0);
  }
  if (!_redoLabels.empty()) {
    _historyLabels.push_back(_redoLabels.back());
    _redoLabels.pop_back();
  } else {
    _historyLabels.emplace_back();
  }
  _dirty = YES;
  _cacheRevision = 0;
  [self setNeedsDisplay:YES];
  [self notify];
  if (self.onHistoryChanged) self.onHistoryChanged();
}

- (void)clearCanvas {
  if (_engine->active()) return;
  _undo->beginStroke(*[self layerCanvas]);
  if (_selection && _selection->active()) {
    RectI r = _selection->bounds().intersected(_doc->bounds());
    _undo->snapshot(*[self layerCanvas], r);
    const TileCanvas& mask = _selection->mask();
    for (int y = r.y; y < r.bottom(); ++y)
      for (int x = r.x; x < r.right(); ++x) {
        uint8_t a = mask.get(x, y).a;
        if (a == 0) continue;
        TileCanvas& c = *[self layerCanvas];
        Color px = c.get(x, y);
        if (a == 255)
          px = Color{0, 0, 0, 0};
        else if (px.a)
          px.a = (uint8_t)(px.a * (255 - a) / 255);
        c.set(x, y, px);
      }
  } else {
    [self layerCanvas]->clear();
  }
  if (_undo->endStroke()) [self pushHistory:'p' layer:_doc->active() label:@"Limpiar"];
  [self setNeedsDisplay:YES];
  [self notify];
}

#pragma mark - Selección

- (GuideMode)guideMode { return _guideMode; }

- (void)setGuideMode:(GuideMode)mode {
  if (mode == _guideMode) return;
  _guideMode = mode;
  if (mode == GuidePerspective) _vanishing = NSMakePoint(_doc->width() / 2, _doc->height() * 0.35);
  [self setNeedsDisplay:YES];
}

- (StrokeSample)guidedSample:(StrokeSample)s {
  float cx = _doc->width() * 0.5f, cy = _doc->height() * 0.5f;
  if (_guideMode == GuideSymmetryV) {
    s.x = 2 * cx - s.x;
  } else if (_guideMode == GuideSymmetryH) {
    s.y = 2 * cy - s.y;
  } else if (_guideMode == GuidePerspective) {
    // Una sola fuga por trazo: evita saltar de rayo al temblar.
    if (!_guideAngleSet) [self latchRayAt:s.x y:s.y];
    float dx = std::cos(_guideAngle), dy = std::sin(_guideAngle);
    float t = (s.x - _vanishing.x) * dx + (s.y - _vanishing.y) * dy;
    s.x = _vanishing.x + dx * t;
    s.y = _vanishing.y + dy * t;
  }
  return s;
}

- (void)latchRayAt:(float)x y:(float)y {
  float best = 1e30f;
  for (int i = -4; i <= 4; ++i) {
    float ang = i * (float)M_PI / 9.0f;
    float dx = std::cos(ang), dy = std::sin(ang);
    float t = (x - _vanishing.x) * dx + (y - _vanishing.y) * dy;
    float px = _vanishing.x + dx * t, py = _vanishing.y + dy * t;
    float d = (px - x) * (px - x) + (py - y) * (py - y);
    if (d < best) {
      best = d;
      _guideAngle = ang;
    }
  }
  _guideAngleSet = YES;
}

- (void)beginMirror:(const StrokeSample&)s clip:(const TileCanvas*)clip {
  _mirrorEngine = std::make_unique<StrokeEngine>();
  _mirrorEngine->begin(*[self layerCanvas], *_brush, (uint32_t)Stats::nowNs() + 17, clip);
  _mirrorEngine->feed([self guidedSample:s]);
}

- (void)endMirror {
  if (!_mirrorEngine) return;
  _mirrorEngine->end(*[self layerCanvas]);
  _mirrorEngine.reset();
}

- (BOOL)quickMask { return _quickMaskOn; }

- (void)toggleQuickMask {
  if (_engine->active()) return;
  if (!_quickMaskOn) {
    _quickMask = std::make_unique<TileCanvas>(_doc->width(), _doc->height());
    if (_selection->active()) {
      RectI b = _selection->bounds().intersected(_doc->bounds());
      for (int y = b.y; y < b.bottom(); ++y)
        for (int x = b.x; x < b.right(); ++x) {
          uint8_t a = _selection->alphaAt(x, y);
          if (a) _quickMask->set(x, y, Color{255, 255, 255, a});
        }
    }
    _quickMaskOn = YES;
    self.tool = CanvasToolBrush;
  } else {
    // Al salir se vuelca como selección; una máscara vacía deselecciona.
    _selection->setFromMask(*_quickMask);
    _quickMask.reset();
    _quickMaskOn = NO;
    [self selectionChanged];
  }
  [self setNeedsDisplay:YES];
}

- (void)demoSelection {
  RectI r = RectI{_doc->width() / 6, _doc->height() / 6, _doc->width() / 3,
                  _doc->height() / 3};
  _selection->setRect(r, SelectMode::Replace);
  [self selectionChanged];

  // Trazo horizontal que cruza la selección: sólo debe quedar dentro.
  Brush b = _toolBrushes[0];
  b.radius = 18.0f;
  b.color = Color{220, 40, 40, 255};
  b.opacity = 1.0f;
  _undo->beginStroke(*[self layerCanvas]);
  _engine->begin(*[self layerCanvas], b, 99, [self clipMask]);
  traceShape(*_engine, ShapeKind::Line, 20.0f, _doc->height() / 2.0f,
             _doc->width() - 20.0f, _doc->height() / 2.0f, 1.0f);
  _engine->end(*[self layerCanvas]);
  if (_undo->endStroke()) [self pushHistory:'p' layer:_doc->active()];
  [self setNeedsDisplay:YES];
}

- (const TileCanvas*)clipMask {
  return _selection && _selection->active() ? &_selection->mask() : nullptr;
}

- (int)selectMode { return _selectMode; }
- (void)setSelectMode:(int)mode { _selectMode = std::min(3, std::max(0, mode)); }
- (BOOL)hasSelection { return _selection && _selection->active(); }
- (CGFloat)wandTolerance { return _wandTolerance; }
- (void)setWandTolerance:(CGFloat)value { _wandTolerance = std::min(1.0, std::max(0.0, value)); }

- (void)selectionChanged {
  _selecting = NO;
  ++_selectionRevision;
  _antsCache.clear();
  if (!_antTimer) {
    __weak CanvasView* weak = self;
    _antTimer = [NSTimer scheduledTimerWithTimeInterval:0.12
                                                repeats:YES
                                                  block:^(NSTimer* t) {
                                                    [weak antTick:t];
                                                  }];
  }
  [self setNeedsDisplay:YES];
  [self notify];
  if (self.onSelectionChanged) self.onSelectionChanged();
}

- (void)selectAll {
  _selection->selectAll(_doc->bounds());
  [self selectionChanged];
}

- (void)deselect {
  _selection->clear();
  [self selectionChanged];
}

- (void)invertSelection {
  _selection->invert(_doc->bounds());
  [self selectionChanged];
}

- (void)contractSelection {
  _selection->contract();
  [self selectionChanged];
}

- (void)cropToSelection {
  if (!_selection->active() || _engine->active()) return;
  RectI r = _selection->bounds().intersected(_doc->bounds());
  if (r.empty()) return;
  _undo->snapshot(*[self layerCanvas], _doc->bounds(), _doc->width(), _doc->height());
  for (size_t i = 0; i < _doc->layerCount(); ++i) {
    Layer& layer = _doc->layer((int)i);
    layer.pixels().resize(r.w, r.h);
    layer.pixels().shiftOrigin(-r.x, -r.y);
    if (layer.hasMask()) {
      layer.mask()->resize(r.w, r.h);
      layer.mask()->shiftOrigin(-r.x, -r.y);
    }
  }
  _doc->resizeCanvas(r.w, r.h);
  [self pushHistory:'p' layer:_doc->active() label:@"Recortar"];
  _selection->resize(_doc->bounds());
  _selection->clear();
  _cacheRevision = 0;
  _dirty = YES;
  [self fitToWindow];
  [self selectionChanged];
}

- (void)applyFilter:(int)kind a:(CGFloat)a b:(CGFloat)b c:(CGFloat)c {
  if (_engine->active()) return;
  Layer* layer = _doc->active();
  if (!layer || layer->kind() != LayerKind::Raster) return;
  RectI r = (_selection && _selection->active()) ? _selection->bounds() : _doc->bounds();
  r = r.intersected(_doc->bounds());
  if (r.empty()) return;
  CFTimeInterval f0 = CACurrentMediaTime();
  _undo->snapshot(layer->pixels(), r);
  FilterParams p;
  p.a = (float)a;
  p.b = (float)b;
  p.c = (float)c;
  p.seed = (uint32_t)Stats::nowNs();
  applyFilter(layer->pixels(), r, static_cast<FilterKind>(kind), p, [self clipMask]);
  if (getenv("CSP_KEYTRACE"))
    fprintf(stderr, "filtro: %.0f ms (%d x %d)\n", (CACurrentMediaTime() - f0) * 1000, r.w, r.h);
  _cacheRevision = 0;
  CFTimeInterval f1 = CACurrentMediaTime();
  [self pushHistory:'p' layer:layer label:@"Filtro"];
  if (getenv("CSP_KEYTRACE"))
    fprintf(stderr, "historial empuje: %.0f ms\n", (CACurrentMediaTime() - f1) * 1000);
  [self setNeedsDisplay:YES];
  [self notify];
}

#pragma mark - Transformación de la selección

- (BOOL)transforming { return _transforming; }

- (void)clearFloatAt:(RectI)placed {
  RectI area = placed.intersected(_doc->bounds());
  for (int y = area.y; y < area.bottom(); ++y)
    for (int x = area.x; x < area.right(); ++x)
      if (_floatSrc->get(x - placed.x, y - placed.y).a) [self layerCanvas]->set(x, y, Color{0, 0, 0, 0});
}

- (void)blitFloatAt:(RectI)placed {
  RectI area = placed.intersected(_doc->bounds());
  for (int y = area.y; y < area.bottom(); ++y)
    for (int x = area.x; x < area.right(); ++x) {
      Color c = _floatSrc->get(x - placed.x, y - placed.y);
      if (c.a) [self layerCanvas]->set(x, y, c);
    }
}

- (RectI)placedRect { return RectI{_floatRect.x + _transformDX, _floatRect.y + _transformDY,
                                   _floatRect.w, _floatRect.h}; }

- (void)refreshFloat {
  [self clearFloatAt:[self placedRect]];
  [self blitFloatAt:[self placedRect]];
  _cacheRevision = 0;
  [self setNeedsDisplay:YES];
}

- (void)beginTransform {
  if (_engine->active() || _transforming || !_selection->active()) return;
  Layer* layer = _doc->active();
  if (!layer) return;
  _floatRect = _selection->bounds().intersected(_doc->bounds());
  if (_floatRect.empty()) return;

  // Margen para poder mover sin tocar el borde del documento.
  _transformCover = RectI{_floatRect.x - _floatRect.w, _floatRect.y - _floatRect.h,
                          _floatRect.w * 3, _floatRect.h * 3}
                        .intersected(_doc->bounds());
  [self recaptureCover];

  _undo->beginStroke(layer->pixels());

  _floatSrc = std::make_unique<TileCanvas>(_floatRect.w, _floatRect.h);
  for (int y = 0; y < _floatRect.h; ++y)
    for (int x = 0; x < _floatRect.w; ++x) {
      Color c = layer->pixels().get(_floatRect.x + x, _floatRect.y + y);
      if (c.a) {
        _floatSrc->set(x, y, c);
        layer->pixels().set(_floatRect.x + x, _floatRect.y + y, Color{0, 0, 0, 0});
      }
    }

  _transforming = YES;
  _transformDX = _transformDY = 0;
  _transformDragStart = NSMakePoint(-1, -1);
  [self setNeedsDisplay:YES];
}

- (void)recaptureCover {
  Layer* layer = _doc->active();
  if (!layer) return;
  _coverPixels.clear();
  _coverPixels.reserve(static_cast<size_t>(_transformCover.w) * _transformCover.h * 4);
  for (int y = _transformCover.y; y < _transformCover.bottom(); ++y)
    for (int x = _transformCover.x; x < _transformCover.right(); ++x) {
      Color c = layer->pixels().get(x, y);
      _coverPixels.push_back(c.r);
      _coverPixels.push_back(c.g);
      _coverPixels.push_back(c.b);
      _coverPixels.push_back(c.a);
    }
}

- (void)restoreCover {
  if (_coverPixels.size() <
      static_cast<size_t>(_transformCover.w) * _transformCover.h * 4)
    return;
  if (_coverPixels.empty()) return;
  Layer* layer = _doc->active();
  size_t i = 0;
  for (int y = _transformCover.y; y < _transformCover.bottom(); ++y)
    for (int x = _transformCover.x; x < _transformCover.right(); ++x) {
      layer->pixels().set(x, y,
                          Color{_coverPixels[i], _coverPixels[i + 1], _coverPixels[i + 2],
                                _coverPixels[i + 3]});
      i += 4;
    }
}

- (void)commitTransform {
  if (!_transforming) return;
  _transforming = NO;
  Layer* layer = _doc->active();
  if (_undo->endStroke()) [self pushHistory:'p' layer:layer label:@"Transformar"];
  RectI placed = [self placedRect];
  _selection->setRect(placed, SelectMode::Replace);
  _floatSrc.reset();
  _coverPixels.clear();
  _cacheRevision = 0;
  [self selectionChanged];
}

- (void)cancelTransform {
  if (!_transforming) return;
  _transforming = NO;
  [self restoreCover];
  _undo->discardStroke();
  _floatSrc.reset();
  _coverPixels.clear();
  _cacheRevision = 0;
  [self setNeedsDisplay:YES];
}

- (void)applyFloatKind:(TransformKind)kind a:(float)a b:(float)b {
  if (!_transforming || !_floatSrc) return;
  RectI before = [self placedRect];
  [self clearFloatAt:before];
  RectI inner = _floatSrc->bounds();
  RectI dst = transformBounds(inner, kind, a, b);

  // Lienzo flotante nuevo con hueco para el destino si se sale por la izquierda/arriba.
  int offx = dst.x < 0 ? -dst.x : 0;
  int offy = dst.y < 0 ? -dst.y : 0;
  TileCanvas grown(dst.w + offx, dst.h + offy);
  for (int y = 0; y < inner.h; ++y)
    for (int x = 0; x < inner.w; ++x) {
      Color c = _floatSrc->get(x, y);
      if (c.a) grown.set(x + offx, y + offy, c);
    }
  RectI got = transformRegion(grown, RectI{offx, offy, inner.w, inner.h}, kind, a, b);
  _floatSrc = std::make_unique<TileCanvas>(std::move(grown));
  _floatRect = RectI{before.x + (got.x - offx - inner.x), before.y + (got.y - offy - inner.y),
                     got.w, got.h};
  _transformDX = _transformDY = 0;

  // La cobertura de restauración debe incluir el nuevo destino.
  RectI want = _transformCover.united(_floatRect);
  if (want.w != _transformCover.w || want.h != _transformCover.h) {
    _transformCover = want;
    [self recaptureCover];
  }
  [self refreshFloat];
}

- (void)demoGuide {
  Brush b = _toolBrushes[0];
  b.radius = 26.0f;
  b.hardness = 0.85f;
  b.mode = Blend::Normal;
  b.color = Color{220, 60, 90, 255};
  _undo->beginStroke(*[self layerCanvas]);
  _engine->begin(*[self layerCanvas], b, 9);
  BOOL mirror = _guideMode == GuideSymmetryV || _guideMode == GuideSymmetryH;
  _guideAngleSet = NO;
  if (!mirror) [self latchRayAt:1900.0f y:900.0f];
  for (int i = 0; i <= 24; ++i) {
    StrokeSample s;
    float t = i / 24.0f;
    s.x = 1900.0f + 150.0f * t + 60.0f * std::sin(t * 6.0f);
    s.y = 900.0f + 360.0f * t;
    if (mirror && i == 0) {
      _mirrorEngine = std::make_unique<StrokeEngine>();
      _mirrorEngine->begin(*[self layerCanvas], b, 26);
    }
    _engine->feed(mirror ? s : [self guidedSample:s]);
    if (_mirrorEngine) _mirrorEngine->feed([self guidedSample:s]);
  }
  _engine->end(*[self layerCanvas]);
  [self endMirror];
  _undo->endStroke();
  [self pushHistory:'p' layer:_doc->active() label:@"Regla"];
  [self setNeedsDisplay:YES];
}

- (void)demoFillReference {
  // Escenario: lineart arriba y color debajo, como al entintar sobre una base.
  Layer* color = _doc->addLayer(LayerKind::Raster, "Color");
  Layer* ink = _doc->addLayer(LayerKind::Raster, "Tinta");
  if (!color || !ink) return;
  Brush line = _toolBrushes[1];
  line.radius = 9.0f;
  line.color = Color{24, 24, 28, 255};
  line.mode = Blend::Normal;
  _undo->beginStroke(ink->pixels());
  _engine->begin(ink->pixels(), line, 61);
  traceShape(*_engine, ShapeKind::Ellipse, 380, 380, 1560, 1240, 1.0f);
  traceShape(*_engine, ShapeKind::Line, 380, 810, 1560, 810, 1.0f);
  traceShape(*_engine, ShapeKind::Ellipse, 700, 560, 900, 740, 1.0f);
  _engine->end(ink->pixels());
  if (_undo->endStroke()) [self pushHistory:'p' layer:ink label:L(@"Trazos")];

  _doc->setActive((int)_doc->layerCount() - 2);  // la capa de color queda debajo
  _fillReference = YES;
  Color paint = _brush ? _brush->color : Color{232, 126, 58, 255};
  _undo->beginStroke(color->pixels());
  auto put = [&](int x, int y) {
    color->pixels().floodFill(x, y, paint, (float)_fillTolerance, Blend::Normal, 1.0f,
                              [self clipMask], &ink->pixels());
  };
  put(600, 1020);
  put(1180, 1020);
  put(520, 640);
  put(1180, 480);
  if (_undo->endStroke()) [self pushHistory:'p' layer:color label:L(@"Relleno")];
  _dirty = YES;
  _cacheRevision = 0;
  [self setNeedsDisplay:YES];
  [self notify];
}

- (void)demoQuickMask {
  [self toggleQuickMask];
  if (!_quickMaskOn) return;
  Brush b = _toolBrushes[0];
  b.radius = 90.0f;
  b.hardness = 0.7f;
  b.mode = Blend::Normal;
  for (int pass = 0; pass < 2; ++pass) {
    b.color = Color{255, 255, 255, 255};
    b.mode = pass == 0 ? Blend::Normal : Blend::Erase;
    _undo->beginStroke(*_quickMask);
    _engine->begin(*_quickMask, b, 5 + pass);
    traceShape(*_engine, ShapeKind::Line, 300.0f, 500.0f + pass * 120.0f, 1500.0f,
               500.0f + pass * 120.0f, 1.0f);
    _engine->end(*_quickMask);
    if (_undo->endStroke())
      [self pushHistory:'p' layer:nullptr label:L(@"Máscara") mask:YES];
  }
  _selection->setFromMask(*_quickMask);
  [self setNeedsDisplay:YES];
}

- (void)demoTransform {
  [self beginTransform];
  if (!_transforming) return;
  [self clearFloatAt:[self placedRect]];
  _transformDX = 70;
  _transformDY = -40;
  [self blitFloatAt:[self placedRect]];
  [self setNeedsDisplay:YES];
}

- (void)flipSelectionHorizontal {
  if (!_transforming) [self beginTransform];
  [self applyFloatKind:TransformKind::FlipH a:0 b:0];
}

- (void)flipSelectionVertical {
  if (!_transforming) [self beginTransform];
  [self applyFloatKind:TransformKind::FlipV a:0 b:0];
}

- (void)rotateSelection:(int)degrees {
  if (!_transforming) [self beginTransform];
  [self applyFloatKind:TransformKind::Rotate a:(float)degrees b:0];
}

- (void)scaleSelection:(CGFloat)factor {
  if (!_transforming) [self beginTransform];
  [self applyFloatKind:TransformKind::Scale a:(float)factor b:(float)factor];
}

- (void)fitToWindow {
  CGFloat zx = (self.bounds.size.width - 96) / (CGFloat)_doc->width();
  CGFloat zy = (self.bounds.size.height - 96) / (CGFloat)_doc->height();
  _zoom = std::min(kMaxZoom, std::max(kMinZoom, std::min(zx, zy)));
  _cam = NSMakePoint(_doc->width() / 2.0, _doc->height() / 2.0);
  [self setNeedsDisplay:YES];
  if (self.onViewChanged) self.onViewChanged();
  [self notify];
}

- (void)actualSize {
  [self zoomTo:1.0 around:NSMakePoint(NSMidX(self.bounds), NSMidY(self.bounds))];
}

- (void)rotateBy:(CGFloat)radians {
  self.rotation = _rotation + radians;
}

- (void)resetRotation { self.rotation = 0; }

- (void)zoomBy:(CGFloat)factor {
  [self zoomTo:_zoom * factor around:NSMakePoint(NSMidX(self.bounds), NSMidY(self.bounds))];
}

- (void)zoomTo:(CGFloat)zoom around:(NSPoint)viewPoint {
  NSPoint before = [self canvasFromView:viewPoint];
  _zoom = std::min(kMaxZoom, std::max(kMinZoom, zoom));
  NSPoint after = [self canvasFromView:viewPoint];
  _cam.x += before.x - after.x;
  _cam.y += before.y - after.y;
  [self setNeedsDisplay:YES];
  [self clampCamera];
  if (self.onViewChanged) self.onViewChanged();
  [self notify];
  [self notifyAccessibilityValue];
}

- (void)clampCamera {
  // Deja al menos 40 pt de lienzo a la vista.
  CGFloat margin = 40.0 / _zoom;
  _cam.x = std::min((CGFloat)_doc->width() + margin, std::max(-margin, _cam.x));
  _cam.y = std::min((CGFloat)_doc->height() + margin, std::max(-margin, _cam.y));
}

- (void)newCanvasWithWidth:(int)width height:(int)height {
  if (_engine->active()) _engine->cancel(*[self layerCanvas]);
  _doc = std::make_unique<Document>(std::max(16, width), std::max(16, height));
  _cacheRevision = 0;
  _undo->clear();
  _layerHistory->clear();
  _history.clear();
  _pixelLayers.clear();
  _redoHistory.clear();
  _redoPixelLayers.clear();
  _queue->resetCounters();
  [self fitToWindow];
}

- (void)resizeAllLayersToWidth:(int)width height:(int)height {
  if (getenv("CSP_TRACE")) fprintf(stderr, "resizeAll %d %d\n", width, height);
  for (size_t i = 0; i < _doc->layerCount(); ++i) {
    Layer& layer = _doc->layer((int)i);
    layer.pixels().resize(width, height);
    if (layer.hasMask()) layer.mask()->resize(width, height);
  }
  _doc->resizeCanvas(width, height);
  _selection->resize(_doc->bounds());
  if (_quickMaskOn) _quickMask = std::make_unique<TileCanvas>(width, height);
  _cacheRevision = 0;
  [self fitToWindow];
  [self selectionChanged];
}

- (void)resizeCanvasToWidth:(int)width height:(int)height {
  if (_engine->active()) return;
  _undo->snapshot(*[self layerCanvas], _doc->bounds(), _doc->width(), _doc->height());
  [self pushHistory:'p' layer:_doc->active() label:@"Redimensionar"];
  [self resizeDocumentToWidth:std::max(16, width) height:std::max(16, height)];
  _cacheRevision = 0;
  [self fitToWindow];
}

- (void)centerOnCanvasPoint:(NSPoint)point {
  _cam = point;
  [self clampCamera];
  [self setNeedsDisplay:YES];
  if (self.onViewChanged) self.onViewChanged();
}

#pragma mark - Exportar y miniatura

- (BOOL)exportPNGTo:(NSURL*)url error:(NSError**)error {
  size_t bytes = (size_t)_doc->width() * _doc->height() * 4;
  uint8_t* buffer = static_cast<uint8_t*>(malloc(bytes));
  if (!buffer) {
    if (error) *error = [NSError errorWithDomain:@"ReplicaCSP" code:2
                                           userInfo:@{NSLocalizedDescriptionKey : @"Sin memoria"}];
    return NO;
  }
  _doc->composite(RectI{0, 0, _doc->width(), _doc->height()}, buffer, _doc->width(),
                  Color{255, 255, 255, 255});

  CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
  CGDataProviderRef provider = CGDataProviderCreateWithData(nullptr, buffer, bytes, releasePixels);
  CGImageRef image = CGImageCreate(_doc->width(), _doc->height(), 8, 32,
                                   (size_t)_doc->width() * 4, space,
                                   kCGImageAlphaPremultipliedLast | kCGBitmapByteOrder32Big, provider,
                                   nullptr, false, kCGRenderingIntentDefault);
  CGImageDestinationRef dest =
      CGImageDestinationCreateWithURL((__bridge CFURLRef)url, CFSTR("public.png"), 1, nullptr);
  BOOL ok = NO;
  if (dest && image) {
    CGImageDestinationAddImage(dest, image, nullptr);
    ok = CGImageDestinationFinalize(dest);
  }
  if (dest) CFRelease(dest);
  if (image) CGImageRelease(image);
  CGDataProviderRelease(provider);
  CGColorSpaceRelease(space);

  if (!ok && error) {
    *error = [NSError errorWithDomain:@"ReplicaCSP" code:1
                             userInfo:@{NSLocalizedDescriptionKey : @"No se pudo escribir el PNG"}];
  }
  return ok;
}

- (BOOL)saveToURL:(NSURL*)url error:(NSError**)error {
  if (_engine->active()) return NO;
  std::string path = url.fileSystemRepresentation;
  std::string message;
  if (!saveDocument(*_doc, path, {}, &message)) {
    if (error) *error = [NSError errorWithDomain:@"ReplicaCSP" code:3
                                           userInfo:@{NSLocalizedDescriptionKey :
                                                          [NSString stringWithUTF8String:message.c_str()]}];
    return NO;
  }
  _dirty = NO;
  return YES;
}

- (BOOL)loadFromURL:(NSURL*)url error:(NSError**)error {
  if (_engine->active()) return NO;
  std::string message;
  auto doc = loadDocument(url.fileSystemRepresentation, &message);
  if (!doc) {
    if (error) *error = [NSError errorWithDomain:@"ReplicaCSP" code:4
                                           userInfo:@{NSLocalizedDescriptionKey :
                                                          [NSString stringWithUTF8String:message.c_str()]}];
    return NO;
  }
  _doc = std::move(doc);
  _undo->clear();
  _layerHistory->clear();
  _history.clear();
  _pixelLayers.clear();
  _redoHistory.clear();
  _redoPixelLayers.clear();
  _cacheRevision = 0;
  _dirty = NO;
  [self fitToWindow];
  [self setNeedsDisplay:YES];
  [self notify];
  return YES;
}

- (void)renderThumbnailInto:(void*)rgba maxWidth:(int)maxW maxHeight:(int)maxH
                   outWidth:(int*)outW outHeight:(int*)outH {
  RenderOptions o;
  if ([self singleLayerFlatten])
    renderThumbnail(*[self layerCanvas], maxW, maxH, static_cast<uint8_t*>(rgba), o, outW, outH);
  else
    renderDocumentThumbnail(*_doc, maxW, maxH, static_cast<uint8_t*>(rgba), o, outW, outH);
}

- (void)getVisibleCanvasRect:(void*)rect {
  *static_cast<RectI*>(rect) = [self visibleCanvas];
}

#pragma mark - Autoprueba

- (void)selftestStart {
  self.tool = CanvasToolBrush;
  _cam = NSMakePoint(_doc->width() / 2.0, _doc->height() / 2.0);
  _zoom = 0.6;
  [self.window makeFirstResponder:self];
  _strokeActive = YES;
  _undo->beginStroke(*[self layerCanvas]);
  _engine->begin(*[self layerCanvas], *_brush, 7);
  _lastPoint = NSMakePoint(_doc->width() / 2.0, _doc->height() / 2.0);
  StrokeSample first;
  first.x = _lastPoint.x;
  first.y = _lastPoint.y;
  first.pressure = 0.9f;
  first.timeNs = Stats::nowNs();
  _engine->feed(first);
  _engine->flush(*[self layerCanvas]);
}

- (void)selftestPush {
  static float t = 0;
  t += 0.035f;
  StrokeSample s;
  s.x = _doc->width() / 2.0f + std::sin(t * 1.7f) * 260.0f;
  s.y = _doc->height() / 2.0f + t * 150.0f;
  s.pressure = 0.35f + 0.55f * (0.5f + 0.5f * std::sin(t * 0.7f));
  s.timeNs = Stats::nowNs() - 1'500'000;
  _queue->push(s);
}

- (void)selftestEnd {
  [self drainSamples];
  _engine->end(*[self layerCanvas]);
  _strokeActive = NO;
  Layer* layer = _doc->active();
  if (_undo->endStroke()) [self pushHistory:'p' layer:layer];
}

- (BOOL)loadArtworkNamed:(NSString*)name {
  NSString* path = [NSBundle.mainBundle pathForResource:name ofType:@"jpg" inDirectory:@"frames"];
  if (!path) return NO;
  NSImage* image = [[NSImage alloc] initWithContentsOfFile:path];
  CGImageRef cg = [image CGImageForProposedRect:NULL context:nil hints:nil];
  if (!cg) return NO;
  int w = _doc->width(), h = _doc->height();
  std::vector<uint8_t> buffer(static_cast<size_t>(w) * h * 4, 0);
  CGColorSpaceRef space = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
  CGContextRef ctx = CGBitmapContextCreate(buffer.data(), w, h, 8, w * 4, space,
                                           kCGImageAlphaPremultipliedLast);
  CGColorSpaceRelease(space);
  if (!ctx) return NO;
  CGContextSetInterpolationQuality(ctx, kCGInterpolationHigh);
  CGFloat iw = (CGFloat)CGImageGetWidth(cg), ih = (CGFloat)CGImageGetHeight(cg);
  CGFloat scale = MAX(w / iw, h / ih);
  CGFloat dw = iw * scale, dh = ih * scale;
  CGContextDrawImage(ctx, CGRectMake((w - dw) / 2, (h - dh) / 2, dw, dh), cg);
  CGContextRelease(ctx);
  Layer* base = _doc->addLayer(LayerKind::Raster, "Color");
  base->pixels().loadRGBA(buffer.data());
  base->pixels().resetDirty();
  [self setNeedsDisplay:YES];
  return YES;
}

- (void)runVisualDemo {
  CGFloat cx = _doc->width() / 2.0, cy = _doc->height() / 2.0;
  _cam = NSMakePoint(cx, cy);
  _zoom = 0.5;

  Layer* demoLayer = _doc->addLayer(LayerKind::Raster, "Demostración");
  Brush b = _toolBrushes[0];
  b.radius = 34;
  b.opacity = 0.8f;
  b.smoothing = 0.75f;
  b.taperIn = 50;
  b.taperOut = 110;
  b.sizePressure = 0.85f;
  _undo->beginStroke(demoLayer->pixels());
  _engine->begin(demoLayer->pixels(), b, 41);
  for (int i = 0; i < 110; ++i) {
    StrokeSample s;
    s.x = cx - 500 + i * 9.0f;
    s.y = cy + std::sin(i * 0.15f) * 190.0f;
    s.pressure = 0.55f + 0.45f * std::sin(i * 0.09f);
    _engine->feed(s);
    if (i % 5 == 0) _engine->flush(demoLayer->pixels());
  }
  _engine->end(demoLayer->pixels());
  if (_undo->endStroke()) [self pushHistory:'p' layer:demoLayer];

  Brush outline = _toolBrushes[1];
  outline.radius = 7;
  outline.color = Color{218, 42, 60, 255};
  _undo->beginStroke(demoLayer->pixels());
  _engine->begin(demoLayer->pixels(), outline, 42);
  traceShape(*_engine, ShapeKind::Ellipse, cx + 120, cy - 250, cx + 470, cy + 40, 1.0f);
  _engine->end(demoLayer->pixels());
  if (_undo->endStroke()) [self pushHistory:'p' layer:demoLayer];

  _undo->beginStroke(demoLayer->pixels());
  _engine->begin(demoLayer->pixels(), outline, 44);
  traceShape(*_engine, ShapeKind::Rectangle, cx - 450, cy - 280, cx - 120, cy - 120, 1.0f);
  _engine->end(demoLayer->pixels());
  if (_undo->endStroke()) [self pushHistory:'p' layer:demoLayer];

  _undo->beginStroke(demoLayer->pixels());
  demoLayer->pixels().floodFill((int)(cx - 285), (int)(cy - 200), Color{250, 198, 42, 255}, 0.08f,
                                Blend::Normal, 0.8f);
  if (_undo->endStroke()) [self pushHistory:'p' layer:demoLayer];

  Brush green = brushPresetById("tiza") ? brushPresetById("tiza")->brush : _toolBrushes[0];
  green.color = Color{24, 168, 112, 255};
  green.radius = 26;
  green.roundness = 0.35f;
  green.angle = 0.6f;
  green.spacing = 0.05f;
  green.taperIn = 30;
  green.taperOut = 30;
  green.smoothing = 0.5f;
  green.angleFollowsDirection = true;
  green.angleJitter = 0.08f;
  green.scatter = 0.03f;
  green.grain = 0.30f;
  _undo->beginStroke(demoLayer->pixels());
  _engine->begin(demoLayer->pixels(), green, 43);
  for (int i = 0; i < 70; ++i) {
    StrokeSample s;
    s.x = cx - 420 + i * 11.0f;
    s.y = cy + 180 + std::sin(i * 0.25f) * 60.0f;
    s.pressure = 1.0f;
    _engine->feed(s);
  }
  _engine->end(demoLayer->pixels());
  if (_undo->endStroke()) [self pushHistory:'p' layer:demoLayer];

  Brush spray = _toolBrushes[0];
  spray.color = Color{214, 62, 168, 255};
  spray.radius = 40;
  spray.hardness = 0.35f;
  spray.opacity = 0.85f;
  spray.flow = 0.8f;
  spray.spacing = 0.22f;
  spray.tip = TipShape::Spray;
  spray.tipTexture = 0.9f;
  spray.scatter = 0.5f;
  spray.taperIn = 20;
  spray.taperOut = 20;
  _undo->beginStroke(demoLayer->pixels());
  _engine->begin(demoLayer->pixels(), spray, 44);
  for (int i = 0; i < 55; ++i)
    _engine->feedPoint(cx + 250 + i * 5.0f, cy + 260 + std::sin(i * 0.12f) * 45.0f, 1.0f);
  _engine->end(demoLayer->pixels());
  if (_undo->endStroke()) [self pushHistory:'p' layer:demoLayer];

  if (const BrushPreset* waterPreset = brushPresetById("acuarela")) {
    Brush water = waterPreset->brush;
    water.radius = 42;
    water.color = Color{52, 168, 128, 255};
    _undo->beginStroke(demoLayer->pixels());
    _engine->begin(demoLayer->pixels(), water, 47);
    for (int i = 0; i < 46; ++i)
      _engine->feedPoint(cx - 520 + i * 11.0f, cy - 330 + std::sin(i * 0.16f) * 26.0f, 0.9f);
    _engine->end(demoLayer->pixels());
    if (_undo->endStroke()) [self pushHistory:'p' layer:demoLayer];
  }

  if (const BrushPreset* smudgePreset = brushPresetById("dedo")) {
    Brush finger = smudgePreset->brush;
    finger.radius = 24;
    finger.color = Color{52, 168, 128, 255};
    _undo->beginStroke(demoLayer->pixels());
    _engine->begin(demoLayer->pixels(), finger, 48);
    for (int i = 0; i < 30; ++i)
      _engine->feedPoint(cx - 420 + i * 8.0f, cy - 200 + i * 1.6f, 1.0f);
    _engine->end(demoLayer->pixels());
    if (_undo->endStroke()) [self pushHistory:'p' layer:demoLayer];
  }

  if (const BrushPreset* airPreset = brushPresetById("aerografo")) {
    Brush air = airPreset->brush;
    air.radius = 52;
    air.color = Color{36, 170, 214, 255};
    _undo->beginStroke(demoLayer->pixels());
    _engine->begin(demoLayer->pixels(), air, 46);
    for (int i = 0; i < 12; ++i) _engine->feedPoint(cx + 170 + i * 8.0f, cy - 350.0f, 1.0f);
    for (int i = 0; i < 45; ++i) _engine->idle(demoLayer->pixels(), 1.0f / 60.0f);
    _engine->end(demoLayer->pixels());
    if (_undo->endStroke()) [self pushHistory:'p' layer:demoLayer];
  }

  if (const BrushPreset* eraserPreset = brushPresetById("borrador-duro")) {
    Brush eraser = eraserPreset->brush;
    eraser.radius = 16;
    _undo->beginStroke(demoLayer->pixels());
    _engine->begin(demoLayer->pixels(), eraser, 45);
    for (int i = 0; i < 26; ++i)
      _engine->feedPoint(cx - 430 + i * 11.0f, cy - 150 + i * 1.4f, 1.0f);
    _engine->end(demoLayer->pixels());
    if (_undo->endStroke()) [self pushHistory:'p' layer:demoLayer];
  }

  [self setNeedsDisplay:YES];
  [self notify];
}

- (void)printMetrics {
  double mb = (double)[self tileCount] * 0.25;
  std::printf("selftest: { \"p95_ms\": %.2f, \"eventos_s\": %.0f, \"baldosas\": %zu, \"mb\": %.1f }\n",
              _stats.p95FrameMs(), _stats.eventsPerSecond(), [self tileCount], mb);
}

#pragma mark - Transformación

- (NSPoint)canvasFromView:(NSPoint)viewPoint {
  NSPoint c = NSMakePoint(NSMidX(self.bounds), NSMidY(self.bounds));
  float dx = (float)((viewPoint.x - c.x) / _zoom);
  float dy = (float)((viewPoint.y - c.y) / _zoom);
  rotatePoint(dx, dy, (float)-_rotation);
  return NSMakePoint(_cam.x + dx, _cam.y + dy);
}

- (NSPoint)viewFromCanvas:(NSPoint)p {
  NSPoint c = NSMakePoint(NSMidX(self.bounds), NSMidY(self.bounds));
  float dx = (float)(p.x - _cam.x), dy = (float)(p.y - _cam.y);
  rotatePoint(dx, dy, (float)_rotation);
  return NSMakePoint(c.x + dx * _zoom, c.y + dy * _zoom);
}

- (BOOL)canvasContainsViewPoint:(NSPoint)v {
  NSPoint p = [self canvasFromView:v];
  return p.x >= 0 && p.y >= 0 && p.x < _doc->width() && p.y < _doc->height();
}

- (RectI)visibleCanvas {
  NSPoint corners[4] = {{0, 0}, {self.bounds.size.width, 0},
                        {self.bounds.size.width, self.bounds.size.height},
                        {0, self.bounds.size.height}};
  int x0 = INT_MAX, y0 = INT_MAX, x1 = INT_MIN, y1 = INT_MIN;
  for (NSPoint v : corners) {
    NSPoint p = [self canvasFromView:v];
    x0 = std::min(x0, (int)std::floor(p.x)); y0 = std::min(y0, (int)std::floor(p.y));
    x1 = std::max(x1, (int)std::ceil(p.x)); y1 = std::max(y1, (int)std::ceil(p.y));
  }
  int margin = (int)std::ceil(24.0 / _zoom) + 4;
  return RectI::fromBounds(x0 - margin, y0 - margin, x1 + margin, y1 + margin)
      .intersected(_doc->bounds());
}

- (void)ensureImage:(CGImageRef*)slot revision:(uint64_t*)revSlot value:(uint64_t)value
             region:(RectI)r outW:(int)outW outH:(int)outH scale:(CGFloat)scale
            options:(const RenderOptions&)o render:(void (^)(uint8_t* buf))render {
  if (*slot && *revSlot == value) return;
  size_t bytes = (size_t)outW * outH * 4;
  uint8_t* buf = static_cast<uint8_t*>(malloc(bytes));
  if (!buf) return;
  render(buf);
  for (size_t i = 0; i < bytes; i += 4) {
    uint32_t a = buf[i + 3];
    if (a == 255) continue;
    buf[i] = (uint8_t)((buf[i] * a + 127) / 255);
    buf[i + 1] = (uint8_t)((buf[i + 1] * a + 127) / 255);
    buf[i + 2] = (uint8_t)((buf[i + 2] * a + 127) / 255);
  }
  CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
  CGDataProviderRef provider = CGDataProviderCreateWithData(nullptr, buf, bytes, releasePixels);
  CGImageRef image = CGImageCreate(outW, outH, 8, 32, (size_t)outW * 4, space,
                                   kCGImageAlphaPremultipliedLast | kCGBitmapByteOrder32Big,
                                   provider, nullptr, false, kCGRenderingIntentDefault);
  if (image) {
    if (*slot) CGImageRelease(*slot);
    *slot = image;
    *revSlot = value;
    _cacheRegion = r;
    _cacheZoom = _zoom;
    _cacheRotation = _rotation;
    _cacheScale = scale;
    _cacheCam = _cam;
  }
  CGDataProviderRelease(provider);
  CGColorSpaceRelease(space);
}

#pragma mark - Dibujo

- (void)drawRect:(NSRect)dirty {
  (void)dirty;
  NSTimeInterval start = [NSDate timeIntervalSinceReferenceDate];
  CGContextRef ctx = NSGraphicsContext.currentContext.CGContext;
  CGContextSaveGState(ctx);
  CGContextClipToRect(ctx, self.bounds);
  CGFloat scale = self.window ? self.window.backingScaleFactor : 1.0;

  CGContextSetFillColorWithColor(ctx, ThemeWorkspace().CGColor);
  CGContextFillRect(ctx, self.bounds);

  RectI r = [self visibleCanvas];
  if (!r.empty()) {
    CGContextSaveGState(ctx);
    // Durante un trazo se renderiza a 1× y el sistema escala: el preview sigue
    // el lápiz y al soltar se rehace a resolución de dispositivo.
    CGFloat renderScale = (_strokeActive || _shapeActive) ? 1.0 : scale;
    int outW = std::max(1, std::min(8192, (int)std::ceil(r.w * _zoom * renderScale)));
    int outH = std::max(1, std::min(8192, (int)std::ceil(r.h * _zoom * renderScale)));
    RenderOptions o;
    o.checkerSize = std::min(512, std::max(3, (int)std::lround(12 * scale / _zoom)));
    o.checkerboard = NO;
    o.workspaceDots = YES;
    o.dotSpacing = std::max(4.0f, static_cast<float>(16.0 * scale / _zoom));
    o.border = Color{207, 205, 196, 255};
    if (getenv("CSP_DIAG"))
      fprintf(stderr, "chk=%d scale=%.2f render=%.2f zoom=%.2f out=%dx%d region=%d,%d %dx%d\n",
              o.checkerSize, scale, renderScale, _zoom, outW, outH, r.x, r.y, r.w, r.h);

    BOOL cameraValid = _cacheZoom == _zoom && _cacheRotation == _rotation &&
                       _cacheScale == renderScale &&
                       NSEqualPoints(_cacheCam, _cam) && _cacheRegion.x == r.x &&
                       _cacheRegion.y == r.y && _cacheRegion.w == r.w && _cacheRegion.h == r.h;
    if (!cameraValid) {
      if (_cacheImage) {
        CGImageRelease(_cacheImage);
        _cacheImage = nullptr;
      }
      _cacheRevision = 0;
    }

    int active = _doc->activeIndex();
    BOOL flat = [self singleLayerFlatten];

    // GPU en reposo y a zoom suficiente. Durante un trazo manda la CPU: compone el
    // preview del búfer de trazo y el sistema escala a 1×.
    CGImageRef scene = nullptr;
    BOOL gpu = _metal != nullptr && _zoom >= 0.5 && !_forceCpu && !_strokeActive &&
               !_shapeActive && (int)_doc->layerCount() <= 16 && ![self anyMask];
    if (gpu) {
      MetalStats gpuStats;
      scene = [_metal createImageForDocument:*_doc region:r outW:outW outH:outH options:o
                                        stats:&gpuStats];
      if (scene) {
        _gpuLayers = gpuStats.layers;
        _gpuMs = gpuStats.gpuMs;
        _gpuTiles = gpuStats.uploadedTiles;
      }
    }
    if (!scene) {
      void (^renderScene)(uint8_t*) = ^(uint8_t* buf) {
        if (flat)
          renderCanvasRegion(*[self layerCanvas], r, outW, outH, buf, o);
        else
          renderDocumentRegion(*_doc, r, outW, outH, buf, o);
      };
      [self ensureImage:&_cacheImage revision:&_cacheRevision value:_doc->revision()
                 region:r outW:outW outH:outH scale:renderScale options:o render:renderScene];
      scene = _cacheImage;
    }
    _cacheRegion = r;
    _cacheZoom = _zoom;
    _cacheRotation = _rotation;
    _cacheScale = renderScale;
    _cacheCam = _cam;

    _gpu = gpu && scene != nullptr;
    if (scene) {
      CGContextSaveGState(ctx);
      CGContextTranslateCTM(ctx, NSMidX(self.bounds), NSMidY(self.bounds));
      CGContextRotateCTM(ctx, _rotation);
      CGContextScaleCTM(ctx, _zoom, _zoom);
      CGContextTranslateCTM(ctx, -_cam.x, -_cam.y);
      CGContextSetInterpolationQuality(ctx, kCGInterpolationNone);
      CGContextTranslateCTM(ctx, r.x, r.y + r.h);
      CGContextScaleCTM(ctx, 1, -1);
      CGContextDrawImage(ctx, CGRectMake(0, 0, r.w, r.h), scene);
      CGContextRestoreGState(ctx);
    }
    if (scene && scene != _cacheImage) CGImageRelease(scene);
    (void)active;
    CGContextRestoreGState(ctx);
  }

  [self drawGuidesInContext:ctx];
  [self drawQuickMaskInContext:ctx];
  [self drawSelectionInContext:ctx];
  [self drawBorderInContext:ctx];
  [self drawCursorInContext:ctx];
  [self drawHud];

  double ms = ([NSDate timeIntervalSinceReferenceDate] - start) * 1000.0;
  _stats.frame(ms);
  CGContextRestoreGState(ctx);
}

- (void)drawGuidesInContext:(CGContextRef)ctx {
  if (_guideMode == GuideNone) return;
  CGRect b = self.bounds;
  CGContextSaveGState(ctx);
  CGContextSetLineWidth(ctx, 1.0);
  if (_guideMode == GuideSymmetryV || _guideMode == GuideSymmetryH) {
    CGFloat dash[2] = {6, 5};
    CGContextSetLineDash(ctx, 0, dash, 2);
    CGColorRef magenta = CGColorCreateGenericRGB(0.85, 0.25, 0.85, 0.55);
    CGContextSetStrokeColorWithColor(ctx, magenta);
    CGColorRelease(magenta);
    NSPoint a = _guideMode == GuideSymmetryV
                    ? [self viewFromCanvas:NSMakePoint(_doc->width() * 0.5f, 0)]
                    : [self viewFromCanvas:NSMakePoint(0, _doc->height() * 0.5f)];
    NSPoint z = _guideMode == GuideSymmetryV
                    ? [self viewFromCanvas:NSMakePoint(_doc->width() * 0.5f, _doc->height())]
                    : [self viewFromCanvas:NSMakePoint(_doc->width(), _doc->height() * 0.5f)];
    CGContextMoveToPoint(ctx, a.x, a.y);
    CGContextAddLineToPoint(ctx, z.x, z.y);
    CGContextStrokePath(ctx);
    CGContextRestoreGState(ctx);
    return;
  }

  CGColorRef cyan = CGColorCreateGenericRGB(0.2, 0.75, 0.9, 0.35);
  CGContextSetStrokeColorWithColor(ctx, cyan);
  CGColorRelease(cyan);
  NSPoint vp = [self viewFromCanvas:_vanishing];
  for (int i = -4; i <= 4; ++i) {
    float ang = i * (float)M_PI / 9.0f;
    CGContextMoveToPoint(ctx, vp.x, vp.y);
    CGContextAddLineToPoint(ctx, vp.x + std::cos(ang) * b.size.width * 2,
                            vp.y + std::sin(ang) * b.size.width * 2);
    CGContextStrokePath(ctx);
  }
  CGFloat dash2[2] = {3, 4};
  CGContextSetLineDash(ctx, 0, dash2, 2);
  NSPoint h1 = [self viewFromCanvas:NSMakePoint(0, _vanishing.y)];
  NSPoint h2 = [self viewFromCanvas:NSMakePoint(_doc->width(), _vanishing.y)];
  CGContextMoveToPoint(ctx, h1.x, h1.y);
  CGContextAddLineToPoint(ctx, h2.x, h2.y);
  CGContextStrokePath(ctx);
  CGContextRestoreGState(ctx);
}

- (void)drawQuickMaskInContext:(CGContextRef)ctx {
  if (!_quickMaskOn || !_quickMask) return;
  RectI view = [self visibleCanvas].intersected(_doc->bounds());
  if (view.empty()) return;
  int step = std::max(1, (int)std::lround(4.0 / std::max(0.05, (double)_zoom)));
  CGContextSaveGState(ctx);
  CGColorRef red = CGColorCreateGenericRGB(0.95, 0.15, 0.2, 0.4);
  CGContextSetFillColorWithColor(ctx, red);
  CGColorRelease(red);
  // Tramos horizontales contiguos: menos rectángulos que píxel a píxel.
  for (int y = view.y; y < view.bottom(); y += step) {
    int runStart = -1;
    for (int x = view.x; x <= view.right(); x += step) {
      BOOL on = x < view.right() && _quickMask->get(x, y).a >= 96;
      if (on && runStart < 0) runStart = x;
      if (!on && runStart >= 0) {
        NSPoint a = [self viewFromCanvas:NSMakePoint(runStart, y)];
        NSPoint b = [self viewFromCanvas:NSMakePoint(x, y + step)];
        CGRect box = CGRectMake(std::min(a.x, b.x), std::min(a.y, b.y), std::fabs(b.x - a.x),
                                std::fabs(b.y - a.y));
        CGContextFillRect(ctx, box);
        runStart = -1;
      }
    }
  }
  CGContextRestoreGState(ctx);
}

- (void)drawSelectionInContext:(CGContextRef)ctx {
  if (_quickMaskOn) return;  // la máscara ya se ve; el contorno sólo estorba
  if (_transforming) {
    RectI placed = [self placedRect];
    NSPoint a = [self viewFromCanvas:NSMakePoint(placed.x, placed.y)];
    NSPoint b = [self viewFromCanvas:NSMakePoint(placed.right(), placed.bottom())];
    CGRect box = CGRectMake(std::min(a.x, b.x), std::min(a.y, b.y), std::fabs(b.x - a.x),
                            std::fabs(b.y - a.y));
    CGContextSaveGState(ctx);
    CGColorRef white = CGColorCreateGenericGray(1.0, 0.9);
    CGColorRef black = CGColorCreateGenericGray(0.0, 0.7);
    CGContextSetLineWidth(ctx, 1.0);
    CGContextSetStrokeColorWithColor(ctx, black);
    CGContextStrokeRect(ctx, box);
    CGContextSetStrokeColorWithColor(ctx, white);
    CGContextStrokeRect(ctx, CGRectInset(box, 1, 1));
    CGColorRelease(white);
    CGColorRelease(black);
    CGContextRestoreGState(ctx);
    return;
  }
  if (_selecting) {
    // Previsualización mientras se arrastra.
    CGContextSaveGState(ctx);
    CGColorRef white = CGColorCreateGenericGray(1.0, 0.9);
    CGColorRef black = CGColorCreateGenericGray(0.0, 0.7);
    CGContextSetLineWidth(ctx, 1.0);
    if (_tool == CanvasToolLasso && _lassoPoints.size() >= 2) {
      CGMutablePathRef path = CGPathCreateMutable();
      NSPoint first = [self viewFromCanvas:NSMakePoint(_lassoPoints[0].x, _lassoPoints[0].y)];
      CGPathMoveToPoint(path, nullptr, first.x, first.y);
      for (const PointI& p : _lassoPoints) {
        NSPoint v = [self viewFromCanvas:NSMakePoint(p.x, p.y)];
        CGPathAddLineToPoint(path, nullptr, v.x, v.y);
      }
      CGPathCloseSubpath(path);
      CGContextSetStrokeColorWithColor(ctx, black);
      CGContextAddPath(ctx, path);
      CGContextStrokePath(ctx);
      CGContextSetStrokeColorWithColor(ctx, white);
      CGContextSetLineDash(ctx, 4.0, (CGFloat[]){4.0, 4.0}, 2);
      CGContextAddPath(ctx, path);
      CGContextStrokePath(ctx);
      CGPathRelease(path);
    } else {
      NSPoint a = [self viewFromCanvas:_selectStart];
      NSPoint b = [self viewFromCanvas:_selectCurrent];
      CGRect r = CGRectMake(std::min(a.x, b.x), std::min(a.y, b.y), std::fabs(b.x - a.x),
                            std::fabs(b.y - a.y));
      CGContextSetStrokeColorWithColor(ctx, white);
      CGContextStrokeRect(ctx, r);
      CGContextSetStrokeColorWithColor(ctx, black);
      CGContextSetLineDash(ctx, 4.0, (CGFloat[]){4.0, 4.0}, 2);
      CGContextStrokeRect(ctx, r);
    }
    CGColorRelease(white);
    CGColorRelease(black);
    CGContextRestoreGState(ctx);
  }

  if (!_selection || !_selection->active()) return;
  RectI view = [self visibleCanvas];
  int step = std::max(1, (int)std::lround(3.0 / std::max(0.05, (double)_zoom)));
  // La lista de segmentos sólo cambia con la selección, la región o el paso.
  uint64_t key = _selectionRevision * 1099511628211ULL ^ (uint64_t)view.x ^
                 ((uint64_t)view.y << 16) ^ ((uint64_t)view.w << 32) ^ ((uint64_t)view.h << 48) ^
                 (uint64_t)step;
  if (key != _antsKey || _antsCache.empty()) {
    _antsKey = key;
    _antsCache = _selection->boundary(view, step);
  }
  const std::vector<RectI>& ants = _antsCache;
  if (ants.empty()) return;
  CGContextSaveGState(ctx);
  CGFloat block = std::max(1.0, (CGFloat)step * _zoom);
  for (size_t i = 0; i < ants.size(); ++i) {
    const RectI& seg = ants[i];
    BOOL light = ((seg.x / step + seg.y / step + _antPhase) & 1) == 0;
    CGColorRef c = CGColorCreateGenericGray(light ? 1.0 : 0.0, light ? 0.95 : 0.85);
    CGContextSetFillColorWithColor(ctx, c);
    CGColorRelease(c);
    NSPoint v = [self viewFromCanvas:NSMakePoint(seg.x, seg.y)];
    CGContextFillRect(ctx, CGRectMake(v.x, v.y, block, block));
  }
  CGContextRestoreGState(ctx);
}

- (void)antTick:(NSTimer*)timer {
  if (!_selection || !_selection->active()) return;
  _antPhase = (_antPhase + 1) % 2;
  [self setNeedsDisplay:YES];
}

- (void)drawBorderInContext:(CGContextRef)ctx {
  NSPoint corners[4] = {[self viewFromCanvas:NSMakePoint(0, 0)],
                        [self viewFromCanvas:NSMakePoint(_doc->width(), 0)],
                        [self viewFromCanvas:NSMakePoint(_doc->width(), _doc->height())],
                        [self viewFromCanvas:NSMakePoint(0, _doc->height())]};
  CGMutablePathRef path = CGPathCreateMutable();
  CGPathMoveToPoint(path, nullptr, corners[0].x, corners[0].y);
  for (int i = 1; i < 4; ++i) CGPathAddLineToPoint(path, nullptr, corners[i].x, corners[i].y);
  CGPathCloseSubpath(path);

  CGContextSaveGState(ctx);
  CGColorRef border = CGColorCreateGenericGray(0.0, 0.35);
  CGContextSetStrokeColorWithColor(ctx, border);
  CGColorRelease(border);
  CGContextSetLineWidth(ctx, 1.0);
  CGContextAddPath(ctx, path);
  CGContextStrokePath(ctx);
  CGContextRestoreGState(ctx);
  CGPathRelease(path);
}

- (void)drawCursorInContext:(CGContextRef)ctx {
  if (_hover.x < -100) return;
  CGContextSaveGState(ctx);
  CGColorRef dark = CGColorCreateGenericGray(0.0, 0.75);
  CGColorRef light = CGColorCreateGenericGray(1.0, 0.9);
  CGContextSetLineWidth(ctx, 1.0);

  if (_strokeActive || _shapeActive || _tool == CanvasToolBrush || _tool == CanvasToolPencil ||
      _tool == CanvasToolEraser || _tool == CanvasToolLine || _tool == CanvasToolRect ||
      _tool == CanvasToolEllipse) {
    CGFloat rad = std::max(1.0, _brush->radius * _zoom);
    CGFloat round = std::max(0.05, (double)_brush->roundness);
    CGRect rect = CGRectMake(_hover.x - rad * round, _hover.y - rad, rad * round * 2, rad * 2);
    CGContextSetStrokeColorWithColor(ctx, dark);
    CGContextStrokeEllipseInRect(ctx, CGRectInset(rect, -1, -1));
    CGContextSetStrokeColorWithColor(ctx, light);
    CGContextStrokeEllipseInRect(ctx, rect);
    if (rad < 3.0) {
      CGContextSetStrokeColorWithColor(ctx, dark);
      CGContextMoveToPoint(ctx, _hover.x - 3, _hover.y);
      CGContextAddLineToPoint(ctx, _hover.x + 3, _hover.y);
      CGContextMoveToPoint(ctx, _hover.x, _hover.y - 3);
      CGContextAddLineToPoint(ctx, _hover.x, _hover.y + 3);
      CGContextStrokePath(ctx);
    }
  } else if (_tool == CanvasToolHand) {
    CGContextSetStrokeColorWithColor(ctx, light);
    CGContextStrokeEllipseInRect(ctx, CGRectMake(_hover.x - 8, _hover.y - 8, 16, 16));
  } else {
    CGContextSetStrokeColorWithColor(ctx, dark);
    CGContextStrokeEllipseInRect(ctx, CGRectMake(_hover.x - 5, _hover.y - 5, 10, 10));
    CGContextSetStrokeColorWithColor(ctx, light);
    CGContextStrokeEllipseInRect(ctx, CGRectMake(_hover.x - 4, _hover.y - 4, 8, 8));
    if (_tool == CanvasToolFill || _tool == CanvasToolPicker) {
      CGContextSetStrokeColorWithColor(ctx, light);
      CGContextMoveToPoint(ctx, _hover.x - 9, _hover.y);
      CGContextAddLineToPoint(ctx, _hover.x + 9, _hover.y);
      CGContextStrokePath(ctx);
    }
  }
  CGContextRestoreGState(ctx);
  CGColorRelease(dark);
  CGColorRelease(light);
}

- (void)drawHud {
  CGContextRef ctx = NSGraphicsContext.currentContext.CGContext;
  NSString* text = [NSString stringWithFormat:@"%@   %.0f%%", [self toolName], _zoom * 100.0];
  NSString* metrics = [NSString
      stringWithFormat:@"p95 %.1f ms · %.0f evt/s · %.1f MB", _stats.p95FrameMs(),
                       _stats.eventsPerSecond(), [self tileCount] * 0.25];
  NSDictionary* attrs = @{
    NSFontAttributeName : [NSFont monospacedSystemFontOfSize:11 weight:NSFontWeightSemibold],
    NSForegroundColorAttributeName : ThemeInk(),
  };
  NSDictionary* metricsAttrs = @{
    NSFontAttributeName : [NSFont monospacedSystemFontOfSize:10 weight:NSFontWeightRegular],
    NSForegroundColorAttributeName : ThemeInkSoft(),
  };

  // El HUD va sobre la ilustración: una pastilla clara lo mantiene legible.
  CGFloat w = MAX([text sizeWithAttributes:attrs].width,
                  [metrics sizeWithAttributes:metricsAttrs].width) + 22;
  CGFloat bottom = self.bounds.size.height - 150;
  NSRect pill = NSMakeRect(12, bottom, w, 46);
  NSBezierPath* box = [NSBezierPath bezierPathWithRoundedRect:pill xRadius:11 yRadius:11];
  [[NSColor colorWithSRGBRed:0.984 green:0.976 blue:0.949 alpha:0.9] setFill];
  [box fill];
  [ThemeBorderSoft() setStroke];
  box.lineWidth = 1;
  [box stroke];

  [text drawAtPoint:NSMakePoint(23, bottom + 9) withAttributes:attrs];
  [metrics drawAtPoint:NSMakePoint(23, bottom + 25) withAttributes:metricsAttrs];

  if (getenv("CSP_DIAG")) {
    const char* mode = _gpu ? "GPU" : "CPU";
    NSString* diag = [NSString stringWithFormat:@"%s · %d cap · %.2f ms · %d baldosas subidas",
                                                mode, _gpuLayers, _gpuMs, _gpuTiles];
    NSDictionary* diagAttrs = @{
      NSFontAttributeName : [NSFont monospacedSystemFontOfSize:10 weight:NSFontWeightRegular],
      NSForegroundColorAttributeName : ThemeInkSoft(),
      NSBackgroundColorAttributeName : [NSColor colorWithWhite:1.0 alpha:0.82],
    };
    [diag drawAtPoint:NSMakePoint(14, bottom + 52) withAttributes:diagAttrs];
  }
  (void)ctx;
}

#pragma mark - Entrada

- (StrokeSample)sampleFor:(NSEvent*)event at:(NSPoint)viewPoint {
  NSPoint p = [self canvasFromView:viewPoint];
  StrokeSample s;
  s.x = (float)p.x;
  s.y = (float)p.y;
  s.timeNs = Stats::nowNs();
  BOOL tablet = _tabletNear || event.subtype == NSEventSubtypeTabletPoint;
  s.tablet = tablet;
  if (tablet && event.subtype == NSEventSubtypeTabletPoint) {
    s.pressure = std::min(1.0f, std::max(0.0f, (float)event.pressure));
    NSPoint tilt = event.tilt;
    s.tiltX = (float)tilt.x;
    s.tiltY = (float)tilt.y;
    s.rotation = (float)(event.rotation * M_PI / 180.0);
  } else {
    float dx = (float)(viewPoint.x - _lastView.x), dy = (float)(viewPoint.y - _lastView.y);
    float speed = std::sqrt(dx * dx + dy * dy);
    s.pressure = std::max(0.3f, 1.0f - std::min(1.0f, speed / 22.0f) * 0.65f);
  }
  _lastView = viewPoint;
  return s;
}

- (void)beginPan:(NSEvent*)event {
  _panning = YES;
  _panLast = [self convertPoint:event.locationInWindow fromView:nil];
}

- (void)rightMouseDown:(NSEvent*)event {
  if (self.onRadialMenu) self.onRadialMenu(event);
}

- (void)mouseDown:(NSEvent*)event {
  [self.window makeFirstResponder:self];
  NSPoint v = [self convertPoint:event.locationInWindow fromView:nil];
  _hover = v;
  _lastView = v;

  if (_spaceDown || _tool == CanvasToolHand ||
      (event.modifierFlags & NSEventModifierFlagOption)) {
    [self beginPan:event];
    [self setNeedsDisplay:YES];
    return;
  }

  NSPoint p = [self canvasFromView:v];
  if (p.x < 0 || p.y < 0 || p.x >= _doc->width() || p.y >= _doc->height()) return;

  if (_tool == CanvasToolTransform) {
    if (!_selection->active()) {
      [self beginTransform];
    }
    if (_transforming) {
      _transformDragStart = p;
      [self setNeedsDisplay:YES];
    }
    return;
  }

  if (_tool == CanvasToolWand) {
    TileCanvas flat(std::max(1, _doc->width()), std::max(1, _doc->height()));
    std::vector<uint8_t> buf(static_cast<size_t>(_doc->width()) * _doc->height() * 4);
    _doc->composite(_doc->bounds(), buf.data(), _doc->width(), Color{255, 255, 255, 255});
    flat.loadRGBA(buf.data());
    _selection->setWand(flat, (int)p.x, (int)p.y, (float)_wandTolerance,
                        static_cast<SelectMode>(_selectMode));
    _selection->contract();
    [self selectionChanged];
    return;
  }

  if (_tool == CanvasToolSelectRect || _tool == CanvasToolLasso) {
    _selecting = YES;
    _selectStart = p;
    _selectCurrent = p;
    _lassoPoints.clear();
    if (_tool == CanvasToolLasso) _lassoPoints.push_back(PointI{(int)p.x, (int)p.y});
    [self setNeedsDisplay:YES];
    return;
  }

  if (_tool == CanvasToolPicker) {
    Color c = [self compositeColorAtX:(int)p.x y:(int)p.y];
    if (c.a > 0) {
      if (self.onColorPicked) self.onColorPicked(colorFromColor(c));
    }
    return;
  }

  if (_tool == CanvasToolFill) {
    _undo->beginStroke(*[self layerCanvas]);
    const TileCanvas* reference = nullptr;
    int index = _doc->activeIndex();
    if (_fillReference)
      for (int i = index - 1; i >= 0; --i) {
        if (!_doc->layer(i).props().visible) continue;
        reference = &_doc->layer(i).pixels();
        break;
      }
    [self layerCanvas]->floodFill((int)p.x, (int)p.y, _brush->color, (float)_fillTolerance,
                                  Blend::Normal, _brush->opacity, [self clipMask], reference);
    if (_undo->endStroke()) [self pushHistory:'p' layer:_doc->active() label:@"Relleno"];
    [self setNeedsDisplay:YES];
    [self notify];
    return;
  }

  if (_tool == CanvasToolLine || _tool == CanvasToolRect || _tool == CanvasToolEllipse) {
    _shapeActive = YES;
    _shapeStart = p;
    _shapeCurrent = p;
    _undo->beginStroke(*[self layerCanvas]);
    [self restartShapeWithPressure:1.0f];
    return;
  }

  _guideAngleSet = NO;
  if (_quickMaskOn) {
    _strokeActive = YES;
    _lastPoint = p;
    Brush qb = *_brush;
    BOOL dark = (0.2126f * _brush->color.r + 0.7152f * _brush->color.g +
                 0.0722f * _brush->color.b) < 128.0f;
    // La máscara es de alfa: el negro no puede pintar, tiene que borrar.
    qb.color = Color{255, 255, 255, 255};
    qb.mode = dark ? Blend::Erase : Blend::Normal;
    _undo->beginStroke(*_quickMask);
    _engine->begin(*_quickMask, qb, (uint32_t)Stats::nowNs());
    StrokeSample s = [self sampleFor:event at:v];
    _engine->feed(s);
    _engine->flush(*_quickMask);
    [self setNeedsDisplay:YES];
    return;
  }

  // Pincel, lápiz y borrador.
  _strokeActive = YES;
  _lastPoint = p;
  _undo->beginStroke(*[self layerCanvas]);
  _engine->begin(*[self layerCanvas], *_brush, (uint32_t)Stats::nowNs(), [self clipMask]);
  StrokeSample s = [self sampleFor:event at:v];
  _engine->feed(s);
  if (_guideMode == GuideSymmetryV || _guideMode == GuideSymmetryH)
    [self beginMirror:s clip:[self clipMask]];
  _engine->flush(*[self layerCanvas]);
  [self setNeedsDisplay:YES];
  [self notify];
}

- (void)restartShapeWithPressure:(float)pressure {
  ShapeKind kind = ShapeKind::Line;
  if (_tool == CanvasToolRect) kind = ShapeKind::Rectangle;
  if (_tool == CanvasToolEllipse) kind = ShapeKind::Ellipse;
  if (_engine->active()) _engine->cancel(*[self layerCanvas]);
  _engine->begin(*[self layerCanvas], *_brush, (uint32_t)Stats::nowNs(), [self clipMask]);
  traceShape(*_engine, kind, (float)_shapeStart.x, (float)_shapeStart.y,
             (float)_shapeCurrent.x, (float)_shapeCurrent.y, pressure);
  _engine->flush(*[self layerCanvas]);
  [self setNeedsDisplay:YES];
}

- (void)mouseDragged:(NSEvent*)event {
  NSPoint v = [self convertPoint:event.locationInWindow fromView:nil];
  if (_panning) {
    NSPoint before = [self canvasFromView:_panLast];
    NSPoint after = [self canvasFromView:v];
    _cam.x += before.x - after.x;
    _cam.y += before.y - after.y;
    _panLast = v;
    [self clampCamera];
    [self setNeedsDisplay:YES];
    if (self.onViewChanged) self.onViewChanged();
    return;
  }

  if (_transforming) {
    NSPoint p = [self canvasFromView:v];
    if (_transformDragStart.x >= 0) {
      int dx = (int)std::lround(p.x - _transformDragStart.x);
      int dy = (int)std::lround(p.y - _transformDragStart.y);
      if (dx != _transformDX || dy != _transformDY) {
        [self clearFloatAt:[self placedRect]];
        _transformDX = dx;
        _transformDY = dy;
        [self blitFloatAt:[self placedRect]];
        _cacheRevision = 0;
      }
    }
    _hover = v;
    [self setNeedsDisplay:YES];
    return;
  }

  if (_selecting) {
    _hover = v;
    _selectCurrent = [self canvasFromView:v];
    if (_tool == CanvasToolLasso) {
      NSPoint c = [self canvasFromView:v];
      PointI last = _lassoPoints.empty() ? PointI{} : _lassoPoints.back();
      if (std::abs((int)c.x - last.x) >= 2 || std::abs((int)c.y - last.y) >= 2)
        _lassoPoints.push_back(PointI{(int)c.x, (int)c.y});
    }
    [self setNeedsDisplay:YES];
    return;
  }

  if (_shapeActive) {
    _shapeCurrent = [self canvasFromView:v];
    [self restartShapeWithPressure:1.0f];
    _hover = v;
    return;
  }
  if (!_strokeActive) return;
  _hover = v;
  _queue->push([self sampleFor:event at:v]);
}

- (void)mouseUp:(NSEvent*)event {
  NSPoint v = [self convertPoint:event.locationInWindow fromView:nil];
  _hover = v;
  if (_panning) {
    _panning = NO;
    [self setNeedsDisplay:YES];
    return;
  }
  if (_transforming) {
    [self commitTransform];
    return;
  }

  if (_selecting) {
    SelectMode mode = static_cast<SelectMode>(_selectMode);
    NSPoint a = _selectStart, b = _selectCurrent;
    RectI rect = RectI::fromBounds((int)std::min(a.x, b.x), (int)std::min(a.y, b.y),
                                   (int)std::max(a.x, b.x) + 1, (int)std::max(a.y, b.y) + 1)
                     .intersected(_doc->bounds());
    if (_tool == CanvasToolLasso && _lassoPoints.size() >= 3) {
      _selection->setPolygon(_lassoPoints, mode);
      _selection->contract();
    } else if (!rect.empty()) {
      _selection->setRect(rect, mode);
    } else if (mode == SelectMode::Replace) {
      _selection->clear();
    }
    [self selectionChanged];
    return;
  }

  if (_shapeActive) {
    _shapeActive = NO;
    _engine->end(*[self layerCanvas]);
    Layer* layer = _doc->active();
    if (_undo->endStroke()) [self pushHistory:'p' layer:layer];
    [self setNeedsDisplay:YES];
    [self notify];
    return;
  }
  if (_strokeActive && _quickMaskOn) {
    _strokeActive = NO;
    [self drainSamples];
    _engine->end(*_quickMask);
    if (_undo->endStroke())
      [self pushHistory:'p' layer:nullptr label:L(@"Máscara") mask:YES];
    _selection->setFromMask(*_quickMask);
    [self selectionChanged];
    return;
  }
  if (_strokeActive) {
    _strokeActive = NO;
    [self drainSamples];
    _engine->end(*[self layerCanvas]);
    [self endMirror];
    Layer* layer = _doc->active();
    if (_undo->endStroke()) [self pushHistory:'p' layer:layer];
    [self setNeedsDisplay:YES];
  }
  [self notify];
}

- (void)otherMouseDown:(NSEvent*)event { [self beginPan:event]; }
- (void)otherMouseDragged:(NSEvent*)event { [self mouseDragged:event]; }
- (void)otherMouseUp:(NSEvent*)event { [self mouseUp:event]; }

- (void)mouseMoved:(NSEvent*)event {
  _hover = [self convertPoint:event.locationInWindow fromView:nil];
  [self setNeedsDisplay:YES];
}

- (void)mouseEntered:(NSEvent*)event {
  (void)event;
  if (!_cursorHidden) {
    [NSCursor hide];
    _cursorHidden = YES;
  }
}

- (void)mouseExited:(NSEvent*)event {
  (void)event;
  _hover = NSMakePoint(-1000, -1000);
  if (_cursorHidden) {
    [NSCursor unhide];
    _cursorHidden = NO;
  }
  [self setNeedsDisplay:YES];
}

- (void)tabletProximity:(NSEvent*)event {
  _tabletNear = event.isEnteringProximity;
  [self notify];
}

- (void)scrollWheel:(NSEvent*)event {
  NSPoint v = [self convertPoint:event.locationInWindow fromView:nil];
  BOOL zoom = !event.hasPreciseScrollingDeltas ||
              (event.modifierFlags & NSEventModifierFlagCommand) != 0;
  if (zoom) {
    CGFloat delta = event.scrollingDeltaY;
    if (delta == 0) return;
    [self zoomTo:_zoom * std::pow(1.0015, delta) around:v];
    return;
  }
  float dx = (float)event.scrollingDeltaX, dy = (float)event.scrollingDeltaY;
  rotatePoint(dx, dy, (float)_rotation);
  _cam.x -= dx / _zoom;
  _cam.y -= dy / _zoom;
  [self clampCamera];
  [self setNeedsDisplay:YES];
  if (self.onViewChanged) self.onViewChanged();
}

- (void)magnifyWithEvent:(NSEvent*)event {
  NSPoint v = [self convertPoint:event.locationInWindow fromView:nil];
  [self zoomTo:_zoom * (1.0 + event.magnification) around:v];
}

- (void)rotateWithEvent:(NSEvent*)event {
  self.rotation = _rotation + event.rotation * M_PI / 180.0;
}

- (void)smartMagnifyWithEvent:(NSEvent*)event {
  (void)event;
  if (_zoom < 0.98) {
    [self actualSize];
  } else {
    [self fitToWindow];
  }
}

- (void)flagsChanged:(NSEvent*)event {
  BOOL option = (event.modifierFlags & NSEventModifierFlagOption) != 0;
  if (option) {
    if (!_cursorHidden) { [NSCursor hide]; _cursorHidden = YES; }
  }
  [self setNeedsDisplay:YES];
}

- (void)keyDown:(NSEvent*)event {
  NSString* key = event.charactersIgnoringModifiers.lowercaseString;

  if (event.keyCode == 53) {  // Esc
    if (_transforming) {
      [self cancelTransform];
      return;
    }
    if (_shapeActive || _strokeActive) {
      _shapeActive = NO;
      _strokeActive = NO;
      _engine->cancel(*[self layerCanvas]);
      if (_mirrorEngine) {
        _mirrorEngine->cancel(*[self layerCanvas]);
        _mirrorEngine.reset();
      }
      _undo->discardStroke();
      [self setNeedsDisplay:YES];
      [self notify];
      return;
    }
    return;
  }
  if (event.keyCode == 36 || event.keyCode == 76) {  // Return: fija la transformación
    if (_transforming) {
      [self commitTransform];
      return;
    }
  }
  if ([key isEqualToString:@" "]) { _spaceDown = YES; [self setNeedsDisplay:YES]; return; }

  if (event.modifierFlags & NSEventModifierFlagCommand) {
    if ([key isEqualToString:@"z"]) {
      if (event.modifierFlags & NSEventModifierFlagShift) [self redo]; else [self undo];
      return;
    }
    if ([key isEqualToString:@"a"]) { [self selectAll]; return; }
    if ([key isEqualToString:@"d"]) { [self deselect]; return; }
    if ([key isEqualToString:@"i"] && (event.modifierFlags & NSEventModifierFlagShift)) {
      [self invertSelection];
      return;
    }
    if ([key isEqualToString:@"c"] && (event.modifierFlags & NSEventModifierFlagShift)) {
      [self cropToSelection];
      return;
    }
    if ([key isEqualToString:@"0"]) { [self fitToWindow]; return; }
    if ([key isEqualToString:@"1"]) { [self actualSize]; return; }
    if ([key isEqualToString:@"="] || [key isEqualToString:@"+"]) { [self zoomBy:1.25]; return; }
    if ([key isEqualToString:@"-"]) { [self zoomBy:0.8]; return; }
    return;
  }

  NSString* action = KMActionForKey(key);
  if (action) {
    if ([action hasPrefix:@"tool."]) {
      static NSDictionary* tools;
      static dispatch_once_t once;
      dispatch_once(&once, ^{
        tools = @{
          @"tool.brush" : @(CanvasToolBrush), @"tool.pencil" : @(CanvasToolPencil),
          @"tool.eraser" : @(CanvasToolEraser), @"tool.fill" : @(CanvasToolFill),
          @"tool.line" : @(CanvasToolLine), @"tool.rect" : @(CanvasToolRect),
          @"tool.ellipse" : @(CanvasToolEllipse), @"tool.picker" : @(CanvasToolPicker),
          @"tool.hand" : @(CanvasToolHand), @"tool.marquee" : @(CanvasToolSelectRect),
          @"tool.lasso" : @(CanvasToolLasso), @"tool.wand" : @(CanvasToolWand),
          @"tool.transform" : @(CanvasToolTransform),
        };
      });
      self.tool = (CanvasTool)[tools[action] integerValue];
    } else if ([action isEqualToString:@"brush.smaller"]) {
      [self setRadius:_brush->radius / 1.12];
      if (self.onBrushChanged) self.onBrushChanged();
    } else if ([action isEqualToString:@"brush.bigger"]) {
      [self setRadius:_brush->radius * 1.12];
      if (self.onBrushChanged) self.onBrushChanged();
    } else if ([action isEqualToString:@"view.rotateCW"]) {
      [self rotateBy:M_PI / 12];
    } else if ([action isEqualToString:@"view.rotateCCW"]) {
      [self rotateBy:-M_PI / 12];
    }
    return;
  }
  [super keyDown:event];
  if (getenv("CSP_KEYLOOP") && event.keyCode == 48)
    fprintf(stderr, "tab en canvas -> fr=%s next=%s\n",
            NSStringFromClass(self.window.firstResponder.class).UTF8String,
            NSStringFromClass(self.nextKeyView.class).UTF8String);
}

- (void)keyUp:(NSEvent*)event {
  if ([event.charactersIgnoringModifiers isEqualToString:@" "]) {
    _spaceDown = NO;
    [self setNeedsDisplay:YES];
  }
}

#pragma mark - Consumo

- (void)tick:(NSTimer*)timer {
  (void)timer;
  if (_queue->pending() > 0) [self drainSamples];
  if (_strokeActive && _engine->active() && _engine->brush().flowTime) {
    TileCanvas& target = (_quickMaskOn && _quickMask) ? *_quickMask : *[self layerCanvas];
    _engine->idle(target, 1.0f / 120.0f);
    _engine->flush(target);
    [self setNeedsDisplay:YES];
  }
  if (++_tickCount % 6 == 0) [self notify];
}

- (void)drainSamples {
  std::vector<StrokeSample> batch;
  batch.reserve(512);
  _queue->drain(batch);
  if (batch.empty()) return;

  BOOL mirror = _mirrorEngine != nullptr;
  for (const StrokeSample& s : batch) {
    _stats.event();
    _engine->feed(mirror ? s : [self guidedSample:s]);
    if (_mirrorEngine) _mirrorEngine->feed([self guidedSample:s]);
  }
  _engine->flush(_quickMaskOn && _quickMask ? *_quickMask : *[self layerCanvas]);
  if (_mirrorEngine) _mirrorEngine->flush(*[self layerCanvas]);
  if (self.onViewChanged) self.onViewChanged();
  [self setNeedsDisplay:YES];
}

@end
