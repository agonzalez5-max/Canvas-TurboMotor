#import "CanvasView.h"

#include <algorithm>
#include <climits>
#include <cmath>
#include <cstdio>
#include <memory>
#include <vector>

#include "core/Brush.h"
#include "core/TileCanvas.h"
#include "core/UndoStack.h"
#include "core/base/Stats.h"
#include "core/input/SampleQueue.h"
#include "core/input/StrokeSample.h"

static const CGFloat kMinZoom = 0.02;
static const CGFloat kMaxZoom = 16.0;
static const int kCanvasW = 8000;
static const int kCanvasH = 8000;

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

@interface CanvasView () {
  std::unique_ptr<TileCanvas> _canvas;
  std::unique_ptr<UndoStack> _undo;
  std::unique_ptr<SampleQueue> _queue;
  Brush _brush;
  NSPoint _cam;            // punto de lienzo en el centro de la vista
  CGFloat _rotation;       // radianes
  NSPoint _lastPoint;      // última muestra aplicada (lienzo)
  NSPoint _hover;          // cursor en coords de vista
  NSPoint _panLast;
  BOOL _strokeActive;
  BOOL _panning;
  BOOL _spaceDown;
  BOOL _eraser;
  BOOL _tabletNear;
  NSTimer* _timer;
  NSTrackingArea* _tracking;
  Stats _stats;
  int _tickCount;
}

- (NSPoint)canvasFromView:(NSPoint)viewPoint;
- (RectI)visibleCanvas;
- (void)drawHud;
- (StrokeSample)sampleFor:(NSEvent*)event at:(NSPoint)viewPoint;
- (void)drainSamples;
- (void)strokeTo:(NSPoint)p pressure:(float)pressure;
- (void)notify;
@end

@implementation CanvasView

- (instancetype)initWithFrame:(NSRect)frame {
  if ((self = [super initWithFrame:frame])) {
    _canvas = std::make_unique<TileCanvas>(kCanvasW, kCanvasH);
    _undo = std::make_unique<UndoStack>(200);
    _queue = std::make_unique<SampleQueue>(8192);
    _zoom = 0.12;
    _cam = NSMakePoint(kCanvasW / 2.0, kCanvasH / 2.0);
    _rotation = 0;
    _brush.color = Color{30, 90, 220, 255};
    _hover = NSMakePoint(-100, -100);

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

- (void)dealloc { [_timer invalidate]; }

- (BOOL)isFlipped { return YES; }
- (BOOL)acceptsFirstResponder { return YES; }
- (BOOL)acceptsFirstMouse:(NSEvent*)event { (void)event; return YES; }

- (void)updateTrackingAreas {
  [super updateTrackingAreas];
  if (_tracking) [self removeTrackingArea:_tracking];
  _tracking = [[NSTrackingArea alloc] initWithRect:self.bounds
                                           options:NSTrackingMouseMoved | NSTrackingActiveInKeyWindow |
                                                   NSTrackingInVisibleRect
                                             owner:self
                                          userInfo:nil];
  [self addTrackingArea:_tracking];
}

#pragma mark - Métricas

- (void)notify {
  if (!self.onStatus) return;
  double mb = (double)_canvas->tileCount() * 256.0 * 256.0 * 4.0 / (1024.0 * 1024.0);
  self.onStatus([NSString stringWithFormat:
      @"%@ · %.0f%% zoom · %.0f° · baldosas %zu · %.1f MB · p95 %.1f ms · %.0f evt/s · cola %zu",
      _eraser ? @"Borrador" : @"Pincel", _zoom * 100.0, _rotation * 180.0 / M_PI,
      _canvas->tileCount(), mb, _stats.p95FrameMs(), _stats.eventsPerSecond(), _queue->pending()]);
}

#pragma mark - API

- (BOOL)eraserActive { return _eraser; }

- (void)selectBrush {
  _eraser = NO; _brush.mode = Blend::Normal;
  if (self.onToolChanged) self.onToolChanged();
  [self notify];
}

- (void)selectEraser {
  _eraser = YES; _brush.mode = Blend::Erase;
  if (self.onToolChanged) self.onToolChanged();
  [self notify];
}

- (void)setColor:(NSColor*)color {
  NSColor* rgb = [color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
  _brush.color = Color{(uint8_t)(rgb.redComponent * 255.0), (uint8_t)(rgb.greenComponent * 255.0),
                       (uint8_t)(rgb.blueComponent * 255.0), 255};
}

- (void)setRadius:(CGFloat)radius { _brush.radius = std::max(1.0f, (float)radius); }
- (void)setHardness:(CGFloat)hardness { _brush.hardness = std::min(0.999f, std::max(0.0f, (float)hardness)); }

- (void)undo {
  if (_undo->undo(*_canvas)) [self setNeedsDisplay:YES];
  [self notify];
}

- (void)redo {
  if (_undo->redo(*_canvas)) [self setNeedsDisplay:YES];
  [self notify];
}

- (void)clearCanvas {
  _undo->snapshot(*_canvas, _canvas->bounds());
  _canvas->clear();
  [self setNeedsDisplay:YES];
  [self notify];
}

- (void)fitToWindow {
  CGFloat zx = (self.bounds.size.width - 64) / (CGFloat)kCanvasW;
  CGFloat zy = (self.bounds.size.height - 64) / (CGFloat)kCanvasH;
  _zoom = std::min(kMaxZoom, std::max(kMinZoom, std::min(zx, zy)));
  _cam = NSMakePoint(kCanvasW / 2.0, kCanvasH / 2.0);
  [self setNeedsDisplay:YES];
  [self notify];
}

- (void)rotateBy:(CGFloat)radians {
  _rotation += radians;
  [self setNeedsDisplay:YES];
  [self notify];
}

- (void)zoomTo:(CGFloat)zoom around:(NSPoint)viewPoint {
  NSPoint before = [self canvasFromView:viewPoint];
  _zoom = std::min(kMaxZoom, std::max(kMinZoom, zoom));
  // Mantiene el punto bajo el cursor.
  NSPoint after = [self canvasFromView:viewPoint];
  _cam.x += before.x - after.x;
  _cam.y += before.y - after.y;
  [self setNeedsDisplay:YES];
  [self notify];
}

- (BOOL)exportPNGTo:(NSURL*)url error:(NSError**)error {
  size_t bytes = (size_t)_canvas->width() * _canvas->height() * 4;
  uint8_t* buffer = static_cast<uint8_t*>(malloc(bytes));
  if (!buffer) {
    if (error) *error = [NSError errorWithDomain:@"ReplicaCSP" code:2
                                           userInfo:@{NSLocalizedDescriptionKey: @"Sin memoria"}];
    return NO;
  }
  _canvas->compositeInto(buffer, Color{255, 255, 255, 255});

  CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
  CGDataProviderRef provider = CGDataProviderCreateWithData(nullptr, buffer, bytes, releasePixels);
  CGImageRef image = CGImageCreate(_canvas->width(), _canvas->height(), 8, 32,
                                   (size_t)_canvas->width() * 4, space,
                                   kCGImageAlphaLast | kCGBitmapByteOrderDefault, provider,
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
                             userInfo:@{NSLocalizedDescriptionKey: @"No se pudo escribir el PNG"}];
  }
  return ok;
}

#pragma mark - Autoprueba

- (void)selftestStart {
  _cam = NSMakePoint(kCanvasW / 2.0, kCanvasH / 2.0);
  _zoom = 0.6;
  [self.window makeFirstResponder:self];
  _strokeActive = YES;
  _undo->beginStroke(*_canvas);
  _lastPoint = NSMakePoint(4000, 4000);
  StrokeSample first;
  first.x = 4000; first.y = 4000; first.pressure = 0.9f;
  first.timeNs = Stats::nowNs();
  _canvas->stamp(_brush, first.x, first.y, first.pressure, _brush.radius);
}

- (void)selftestPush {
  static float t = 0;
  t += 0.035f;
  StrokeSample s;
  s.x = 4000.0f + std::sin(t * 1.7f) * 300.0f;
  s.y = 4000.0f + t * 180.0f;
  s.pressure = 0.35f + 0.55f * (0.5f + 0.5f * std::sin(t * 0.7f));
  s.timeNs = Stats::nowNs() - 1'500'000;  // latencia simulada de 1,5 ms
  _queue->push(s);
}

- (void)selftestEnd {
  [self drainSamples];
  _strokeActive = NO;
  _undo->endStroke();
}

- (void)printMetrics {
  double mb = (double)_canvas->tileCount() * 0.25;
  std::printf("selftest: { \"p95_ms\": %.2f, \"eventos_s\": %.0f, \"baldosas\": %zu, \"mb\": %.1f }\n",
              _stats.p95FrameMs(), _stats.eventsPerSecond(), _canvas->tileCount(), mb);
}

#pragma mark - Transformación

- (NSPoint)canvasFromView:(NSPoint)viewPoint {
  NSPoint c = NSMakePoint(NSMidX(self.bounds), NSMidY(self.bounds));
  float dx = (float)((viewPoint.x - c.x) / _zoom);
  float dy = (float)((viewPoint.y - c.y) / _zoom);
  rotatePoint(dx, dy, (float)-_rotation);
  return NSMakePoint(_cam.x + dx, _cam.y + dy);
}

- (RectI)visibleCanvas {
  NSPoint c = NSMakePoint(NSMidX(self.bounds), NSMidY(self.bounds));
  NSPoint corners[4] = {{0, 0}, {self.bounds.size.width, 0},
                        {self.bounds.size.width, self.bounds.size.height},
                        {0, self.bounds.size.height}};
  int x0 = INT_MAX, y0 = INT_MAX, x1 = INT_MIN, y1 = INT_MIN;
  for (NSPoint v : corners) {
    NSPoint p = [self canvasFromView:v];
    x0 = std::min(x0, (int)std::floor(p.x)); y0 = std::min(y0, (int)std::floor(p.y));
    x1 = std::max(x1, (int)std::ceil(p.x)); y1 = std::max(y1, (int)std::ceil(p.y));
  }
  // Margen para el cursor y el redondeo.
  int margin = (int)std::ceil(4.0 / _zoom) + 4;
  RectI r = RectI::fromBounds(x0 - margin, y0 - margin, x1 + margin, y1 + margin);
  (void)c;
  return r.intersected(_canvas->bounds());
}

#pragma mark - Dibujo

- (void)drawRect:(NSRect)dirty {
  (void)dirty;
  NSTimeInterval start = [NSDate timeIntervalSinceReferenceDate];
  CGContextRef ctx = NSGraphicsContext.currentContext.CGContext;

  CGColorRef bg = CGColorCreateGenericGray(0.12, 1.0);
  CGContextSetFillColorWithColor(ctx, bg);
  CGContextFillRect(ctx, self.bounds);
  CGColorRelease(bg);

  RectI r = [self visibleCanvas];
  if (!r.empty()) {
    int outW = std::max(1, std::min(4096, (int)std::ceil(r.w * _zoom)));
    int outH = std::max(1, std::min(4096, (int)std::ceil(r.h * _zoom)));
    size_t bytes = (size_t)outW * outH * 4;
    uint8_t* buf = static_cast<uint8_t*>(malloc(bytes));
    if (buf) {
      if (_zoom < 1.0) {
        _canvas->compositeRegionScaled(r, outW, outH, buf, Color{250, 250, 252, 255});
      } else {
        _canvas->compositeRegion(r, buf, Color{250, 250, 252, 255});
      }

      CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
      CGDataProviderRef provider =
          CGDataProviderCreateWithData(nullptr, buf, bytes, releasePixels);
      CGImageRef image = CGImageCreate(outW, outH, 8, 32, (size_t)outW * 4, space,
                                       kCGImageAlphaLast | kCGBitmapByteOrderDefault, provider,
                                       nullptr, false, kCGRenderingIntentDefault);

      CGContextSaveGState(ctx);
      CGContextTranslateCTM(ctx, NSMidX(self.bounds), NSMidY(self.bounds));
      CGContextRotateCTM(ctx, _rotation);
      CGContextScaleCTM(ctx, _zoom, _zoom);
      CGContextTranslateCTM(ctx, -_cam.x, -_cam.y);
      CGContextSetInterpolationQuality(ctx, _zoom >= 1.0 ? kCGInterpolationNone
                                                         : kCGInterpolationLow);
      CGContextTranslateCTM(ctx, r.x, r.y + r.h);
      CGContextScaleCTM(ctx, 1, -1);
      CGContextDrawImage(ctx, CGRectMake(0, 0, r.w, r.h), image);
      CGContextRestoreGState(ctx);

      if (image) CGImageRelease(image);
      CGDataProviderRelease(provider);
      CGColorSpaceRelease(space);
    }
  }

  // Cursor de punta.
  if (_hover.x > -1) {
    CGFloat rad = _brush.radius * _zoom;
    CGColorRef ring = CGColorCreateGenericGray(_eraser ? 0.85 : 0.1, 0.9);
    CGContextSetStrokeColorWithColor(ctx, ring);
    CGColorRelease(ring);
    CGContextSetLineWidth(ctx, 1.0);
    CGContextStrokeEllipseInRect(ctx, CGRectMake(_hover.x - rad, _hover.y - rad, rad * 2, rad * 2));
  }

  [self drawHud];

  double ms = ([NSDate timeIntervalSinceReferenceDate] - start) * 1000.0;
  _stats.frame(ms);
}

- (void)drawHud {
  NSString* text = [NSString stringWithFormat:
      @"p95 %.1f ms · %.0f evt/s · baldas %zu · %.1f MB · %.0f%% · %.0f°",
      _stats.p95FrameMs(), _stats.eventsPerSecond(), _canvas->tileCount(),
      (double)_canvas->tileCount() * 0.25, _zoom * 100.0, _rotation * 180.0 / M_PI];
  NSDictionary* attrs = @{
    NSFontAttributeName : [NSFont monospacedSystemFontOfSize:11 weight:NSFontWeightMedium],
    NSForegroundColorAttributeName : [NSColor colorWithWhite:0.95 alpha:0.9],
    NSBackgroundColorAttributeName : [NSColor colorWithWhite:0.0 alpha:0.45],
  };
  [text drawAtPoint:NSMakePoint(12, 10) withAttributes:attrs];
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
    // Ratón: presión por velocidad (rápido = fino).
    float dx = (float)(p.x - _lastPoint.x), dy = (float)(p.y - _lastPoint.y);
    float speed = std::sqrt(dx * dx + dy * dy);
    s.pressure = std::max(0.25f, 1.0f - std::min(1.0f, speed / 40.0f) * 0.75f);
  }
  return s;
}

- (void)mouseDown:(NSEvent*)event {
  [self.window makeFirstResponder:self];
  NSPoint v = [self convertPoint:event.locationInWindow fromView:nil];

  if (_spaceDown || (event.modifierFlags & NSEventModifierFlagOption)) {
    _panning = YES;
    _panLast = v;
    return;
  }

  StrokeSample s = [self sampleFor:event at:v];
  _lastPoint = NSMakePoint(s.x, s.y);
  _strokeActive = YES;
  _undo->beginStroke(*_canvas);
  _canvas->stamp(_brush, s.x, s.y, s.pressure, _brush.radius);
  [self setNeedsDisplay:YES];
  [self notify];
}

- (void)mouseDragged:(NSEvent*)event {
  NSPoint v = [self convertPoint:event.locationInWindow fromView:nil];

  if (_panning) {
    _cam.x -= (v.x - _panLast.x) / _zoom;
    _cam.y -= (v.y - _panLast.y) / _zoom;
    _panLast = v;
    [self setNeedsDisplay:YES];
    return;
  }
  if (!_strokeActive) return;
  _hover = v;
  _queue->push([self sampleFor:event at:v]);
}

- (void)mouseUp:(NSEvent*)event {
  (void)event;
  if (_strokeActive) {
    _strokeActive = NO;
    [self drainSamples];
    _undo->endStroke();
  }
  _panning = NO;
  [self notify];
}

- (void)mouseMoved:(NSEvent*)event {
  _hover = [self convertPoint:event.locationInWindow fromView:nil];
  [self setNeedsDisplay:YES];
}

- (void)mouseExited:(NSEvent*)event {
  (void)event;
  _hover = NSMakePoint(-100, -100);
  [self setNeedsDisplay:YES];
}

- (void)tabletProximity:(NSEvent*)event {
  _tabletNear = event.isEnteringProximity;
  if (self.onStatus) [self notify];
}

- (void)scrollWheel:(NSEvent*)event {
  NSPoint v = [self convertPoint:event.locationInWindow fromView:nil];
  CGFloat factor = event.scrollingDeltaY > 0 ? 1.1 : 0.9;
  [self zoomTo:_zoom * factor around:v];
}

- (void)keyDown:(NSEvent*)event {
  NSString* key = event.charactersIgnoringModifiers.lowercaseString;

  if ([key isEqualToString:@" "]) { _spaceDown = YES; return; }
  if (event.modifierFlags & NSEventModifierFlagCommand) {
    if ([key isEqualToString:@"z"]) {
      if (event.modifierFlags & NSEventModifierFlagShift) [self redo]; else [self undo];
      return;
    }
    if ([key isEqualToString:@"0"]) { [self fitToWindow]; return; }
    if ([key isEqualToString:@"1"]) {
      [self zoomTo:1.0 around:NSMakePoint(NSMidX(self.bounds), NSMidY(self.bounds))];
      return;
    }
    return;
  }
  if ([key isEqualToString:@"b"]) { [self selectBrush]; return; }
  if ([key isEqualToString:@"e"]) { [self selectEraser]; return; }
  if ([key isEqualToString:@"r"]) {
    _rotation += (event.modifierFlags & NSEventModifierFlagShift) ? -M_PI / 12 : M_PI / 12;
    [self setNeedsDisplay:YES]; [self notify]; return;
  }
  if ([key isEqualToString:@"["]) { _brush.radius = std::max(1.0f, _brush.radius / 1.15f); [self notify]; return; }
  if ([key isEqualToString:@"]"]) { _brush.radius = std::min(400.0f, _brush.radius * 1.15f); [self notify]; return; }
  [super keyDown:event];
}

- (void)keyUp:(NSEvent*)event {
  if ([event.charactersIgnoringModifiers isEqualToString:@" "]) _spaceDown = NO;
}

#pragma mark - Consumo

- (void)tick:(NSTimer*)timer {
  (void)timer;
  if (_queue->pending() > 0) [self drainSamples];
  if (++_tickCount % 6 == 0) [self notify];
}

- (void)drainSamples {
  std::vector<StrokeSample> batch;
  batch.reserve(256);
  _queue->drain(batch);
  if (batch.empty()) return;

  for (const StrokeSample& s : batch) {
    _stats.event();
    [self strokeTo:NSMakePoint(s.x, s.y) pressure:s.pressure];
  }
  [self setNeedsDisplay:YES];
}

- (void)strokeTo:(NSPoint)p pressure:(float)pressure {
  float dx = (float)(p.x - _lastPoint.x), dy = (float)(p.y - _lastPoint.y);
  float distance = std::sqrt(dx * dx + dy * dy);
  float spacing = std::max(1.0f, _brush.radius * 2.0f * _brush.spacing);
  int steps = (int)std::ceil(distance / spacing);
  steps = std::min(steps, 1024);

  for (int i = 1; i <= steps; ++i) {
    float t = (float)i / (float)steps;
    float size = _brush.radius * (1.0f - _brush.sizePressure * (1.0f - pressure));
    _canvas->stamp(_brush, _lastPoint.x + dx * t, _lastPoint.y + dy * t, pressure,
                   std::max(0.5f, size));
  }
  _lastPoint = p;
}

@end
