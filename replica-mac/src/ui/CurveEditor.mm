#import "CurveEditor.h"
#import "Localize.h"

#include <cmath>

namespace {
constexpr CGFloat kPointHit = 13.0;
constexpr int kSamples = 72;

CGFloat clamp01(CGFloat v) { return MAX(0.0, MIN(1.0, v)); }
}  // namespace

@implementation CurveEditor {
  NSPoint _points[4];
  int _count;
  int _drag;
  int _hover;
}

- (instancetype)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _count = 2;
    _points[0] = NSMakePoint(0.0, 0.0);
    _points[1] = NSMakePoint(1.0, 1.0);
    _drag = -1;
    _hover = -1;
  }
  return self;
}

- (BOOL)isFlipped { return YES; }
- (BOOL)acceptsFirstResponder { return YES; }

- (int)pointCount { return _count; }

- (NSPoint)pointAtIndex:(int)index {
  if (index < 0 || index >= _count) return NSZeroPoint;
  return _points[index];
}

- (CGFloat)xFor:(int)index {
  return _count <= 1 ? 0.0 : static_cast<CGFloat>(index) / (_count - 1);
}

- (void)respace {
  for (int i = 0; i < _count; ++i) _points[i].x = [self xFor:i];
}

- (void)setPointCount:(int)count {
  int previous = _count;
  _count = MAX(2, MIN(4, count));
  if (_count > previous) {
    // Puntos nuevos repartidos; la forma previa se conserva en lo posible.
    NSPoint old[4];
    for (int i = 0; i < previous; ++i) old[i] = _points[i];
    for (int i = 0; i < _count; ++i) {
      CGFloat t = _count <= 1 ? 0.0 : static_cast<CGFloat>(i) / (_count - 1);
      CGFloat y = t * (previous - 1) / MAX(1, _count - 1);
      int lo = static_cast<int>(std::floor(y));
      lo = MAX(0, MIN(previous - 1, lo));
      CGFloat frac = y - lo;
      CGFloat hi = old[MIN(previous - 1, lo + 1)].y;
      _points[i].y = old[lo].y + (hi - old[lo].y) * frac;
    }
    _points[0].y = old[0].y;
    _points[_count - 1].y = old[previous - 1].y;
  }
  [self respace];
  [self setNeedsDisplay:YES];
}

- (void)setPoint:(NSPoint)point atIndex:(int)index {
  if (index < 0 || index >= _count) return;
  _points[index] = NSMakePoint([self xFor:index], clamp01(point.y));
  [self setNeedsDisplay:YES];
}

- (void)removePointAtIndex:(int)index {
  if (_count <= 2 || index <= 0 || index >= _count - 1) return;
  for (int i = index; i < _count - 1; ++i) _points[i] = _points[i + 1];
  --_count;
  [self respace];
  [self setNeedsDisplay:YES];
  if (self.onChange) self.onChange();
}

- (NSRect)plotRect {
  NSRect r = NSInsetRect(self.bounds, 2, 2);
  r.origin.x += 26;
  r.size.width -= 26;
  r.origin.y += 14;
  r.size.height -= 26;
  return r;
}

- (NSPoint)viewPointFor:(NSPoint)normalized {
  NSRect r = [self plotRect];
  return NSMakePoint(r.origin.x + normalized.x * r.size.width,
                     r.origin.y + (1.0 - normalized.y) * r.size.height);
}

- (NSPoint)normalizedFor:(NSPoint)view {
  NSRect r = [self plotRect];
  if (r.size.width <= 0 || r.size.height <= 0) return NSZeroPoint;
  return NSMakePoint(clamp01((view.x - r.origin.x) / r.size.width),
                     clamp01((view.y - r.origin.y) / r.size.height));
}

// Tangentes Catmull-Rom limitadas para que la curva no se salga del recuadro.
- (NSPoint)sampleAt:(CGFloat)t {
  int count = _count;
  CGFloat scaled = t * (count - 1);
  int i = MIN(count - 2, static_cast<int>(std::floor(scaled)));
  i = MAX(0, i);
  CGFloat u = scaled - i;
  NSPoint p0 = _points[MAX(0, i - 1)];
  NSPoint p1 = _points[i];
  NSPoint p2 = _points[MIN(count - 1, i + 1)];
  NSPoint p3 = _points[MIN(count - 1, i + 2)];
  CGFloat m1 = (p2.y - p0.y) * 0.5;
  CGFloat m2 = (p3.y - p1.y) * 0.5;
  // Hermite monótono: si el tramo es horizontal, anula tangentes.
  if (std::abs(p2.y - p1.y) < 0.0001) m1 = m2 = 0.0;
  CGFloat u2 = u * u, u3 = u2 * u;
  CGFloat h00 = 2 * u3 - 3 * u2 + 1;
  CGFloat h10 = u3 - 2 * u2 + u;
  CGFloat h01 = -2 * u3 + 3 * u2;
  CGFloat h11 = u3 - u2;
  CGFloat y = h00 * p1.y + h10 * m1 + h01 * p2.y + h11 * m2;
  return NSMakePoint(p1.x + (p2.x - p1.x) * u, clamp01(y));
}

- (void)drawRect:(NSRect)dirty {
  (void)dirty;
  NSRect r = [self plotRect];
  NSBezierPath* back = [NSBezierPath bezierPathWithRoundedRect:r xRadius:5 yRadius:5];
  [[NSColor colorWithWhite:0.11 alpha:1.0] setFill];
  [back fill];
  [[NSColor colorWithWhite:0.22 alpha:1.0] setStroke];
  back.lineWidth = 1.0;
  [back stroke];

  // Rejilla fina y ejes centrales algo más marcados.
  for (int i = 0; i <= 4; ++i) {
    CGFloat t = i / 4.0;
    BOOL mid = i == 2;
    [[NSColor colorWithWhite:mid ? 0.28 : 0.19 alpha:1.0] setStroke];
    NSBezierPath* h = [NSBezierPath bezierPath];
    [h moveToPoint:NSMakePoint(r.origin.x, r.origin.y + r.size.height * t)];
    [h lineToPoint:NSMakePoint(NSMaxX(r), r.origin.y + r.size.height * t)];
    [h stroke];
    NSBezierPath* v = [NSBezierPath bezierPath];
    [v moveToPoint:NSMakePoint(r.origin.x + r.size.width * t, r.origin.y)];
    [v lineToPoint:NSMakePoint(r.origin.x + r.size.width * t, NSMaxY(r))];
    [v stroke];
  }

  // Diagonal de referencia 1:1.
  NSBezierPath* diagonal = [NSBezierPath bezierPath];
  [diagonal moveToPoint:NSMakePoint(NSMinX(r), NSMaxY(r))];
  [diagonal lineToPoint:NSMakePoint(NSMaxX(r), NSMinY(r))];
  CGFloat dash[] = {3.0, 3.0};
  [diagonal setLineDash:dash count:2 phase:0];
  [[NSColor colorWithWhite:0.34 alpha:1.0] setStroke];
  [diagonal stroke];

  // Etiquetas de eje.
  NSDictionary* axisAttr = @{
    NSFontAttributeName : [NSFont systemFontOfSize:8 weight:NSFontWeightMedium],
    NSForegroundColorAttributeName : [NSColor colorWithWhite:0.48 alpha:1.0]
  };
  [L(@"SALIDA") drawAtPoint:NSMakePoint(2, 2) withAttributes:axisAttr];
  [@"1" drawAtPoint:NSMakePoint(NSMinX(r) - 10, NSMinY(r) - 4) withAttributes:axisAttr];
  [@"0" drawAtPoint:NSMakePoint(NSMinX(r) - 10, NSMaxY(r) - 6) withAttributes:axisAttr];
  NSDictionary* xAttr = @{
    NSFontAttributeName : [NSFont systemFontOfSize:8 weight:NSFontWeightMedium],
    NSForegroundColorAttributeName : [NSColor colorWithWhite:0.48 alpha:1.0]
  };
  [L(@"PRESIÓN") drawAtPoint:NSMakePoint(NSMidX(r) - 24, NSMaxY(r) + 2) withAttributes:xAttr];

  // Curva suave.
  NSBezierPath* line = [NSBezierPath bezierPath];
  for (int i = 0; i <= kSamples; ++i) {
    NSPoint p = [self viewPointFor:[self sampleAt:i / static_cast<CGFloat>(kSamples)]];
    if (i == 0)
      [line moveToPoint:p];
    else
      [line lineToPoint:p];
  }
  line.lineWidth = 2.2;
  line.lineJoinStyle = NSLineJoinStyleRound;
  [[NSColor colorWithSRGBRed:0.36 green:0.68 blue:1.0 alpha:1.0] setStroke];
  [line stroke];

  // Puntos con anillo; el activo crece.
  for (int i = 0; i < _count; ++i) {
    NSPoint p = [self viewPointFor:_points[i]];
    CGFloat radius = (i == _drag) ? 6.5 : (i == _hover ? 6.0 : 4.5);
    NSRect outer = NSMakeRect(p.x - radius - 2, p.y - radius - 2, (radius + 2) * 2,
                              (radius + 2) * 2);
    [[NSColor colorWithSRGBRed:0.20 green:0.44 blue:0.78 alpha:1.0] setFill];
    [[NSBezierPath bezierPathWithOvalInRect:outer] fill];
    NSRect dot = NSMakeRect(p.x - radius, p.y - radius, radius * 2, radius * 2);
    [[NSColor whiteColor] setFill];
    [[NSBezierPath bezierPathWithOvalInRect:dot] fill];
  }

  // Burbuja de valor mientras se arrastra.
  if (_drag >= 0) {
    NSPoint p = [self viewPointFor:_points[_drag]];
    NSString* text = [NSString stringWithFormat:@"%d%%",
                                                static_cast<int>(std::lround(_points[_drag].y * 100))];
    NSDictionary* bubbleAttr = @{
      NSFontAttributeName : [NSFont monospacedDigitSystemFontOfSize:9 weight:NSFontWeightSemibold],
      NSForegroundColorAttributeName : [NSColor whiteColor]
    };
    NSSize size = [text sizeWithAttributes:bubbleAttr];
    NSRect bubble = NSMakeRect(MIN(NSMaxX(r) - size.width - 8, MAX(NSMinX(r) + 4, p.x - size.width / 2 - 4)),
                               MAX(NSMinY(r) + 2, p.y - 22), size.width + 8, 14);
    [[NSColor colorWithWhite:0.04 alpha:0.85] setFill];
    [[NSBezierPath bezierPathWithRoundedRect:bubble xRadius:4 yRadius:4] fill];
    [text drawAtPoint:NSMakePoint(bubble.origin.x + 4, bubble.origin.y + 2)
       withAttributes:bubbleAttr];
  }
}

- (int)hitPoint:(NSPoint)p {
  for (int i = 0; i < _count; ++i) {
    NSPoint q = [self viewPointFor:_points[i]];
    if (std::hypot(q.x - p.x, q.y - p.y) <= kPointHit) return i;
  }
  return -1;
}

- (void)updateHover:(NSPoint)p {
  int hover = [self hitPoint:p];
  if (hover != _hover) {
    _hover = hover;
    [self setNeedsDisplay:YES];
  }
  [self.window invalidateCursorRectsForView:self];
}

- (void)resetCursorRects {
  [super resetCursorRects];
  if (_hover >= 0) [self addCursorRect:self.bounds cursor:[NSCursor resizeUpDownCursor]];
}

- (void)mouseDown:(NSEvent*)event {
  NSPoint p = [self convertPoint:event.locationInWindow fromView:nil];
  int hit = [self hitPoint:p];
  BOOL option = (event.modifierFlags & NSEventModifierFlagOption) != 0;

  if (hit >= 0 && option) {
    [self removePointAtIndex:hit];
    _drag = -1;
    return;
  }
  if (hit < 0) {
    if (event.clickCount >= 2 && _count < 4) {
      NSPoint n = [self normalizedFor:p];
      // Inserta tras el punto cuyo x queda antes de la pulsación y reparte.
      int index = 1;
      while (index < _count - 1 && _points[index].x < n.x) ++index;
      for (int i = _count; i > index; --i) _points[i] = _points[i - 1];
      _points[index] = NSMakePoint(0.0, n.y);
      ++_count;
      [self respace];
      _drag = index;
      [self setNeedsDisplay:YES];
      if (self.onChange) self.onChange();
    }
    return;
  }
  _drag = hit;
  [self mouseDragged:event];
}

- (void)mouseDragged:(NSEvent*)event {
  if (_drag < 0) return;
  NSPoint p = [self convertPoint:event.locationInWindow fromView:nil];
  NSPoint n = [self normalizedFor:p];
  [self setPoint:n atIndex:_drag];
  if (self.onChange) self.onChange();
}

- (void)mouseUp:(NSEvent*)event {
  (void)event;
  if (_drag >= 0 && self.onChange) self.onChange();
  _drag = -1;
  [self setNeedsDisplay:YES];
}

- (void)mouseMoved:(NSEvent*)event {
  NSTrackingArea* area = self.trackingAreas.firstObject;
  if (area) [self updateTrackingAreas];
  [self updateHover:[self convertPoint:event.locationInWindow fromView:nil]];
}

- (void)updateTrackingAreas {
  [super updateTrackingAreas];
  for (NSTrackingArea* area in self.trackingAreas) [self removeTrackingArea:area];
  NSTrackingArea* area = [[NSTrackingArea alloc]
      initWithRect:self.bounds
           options:NSTrackingMouseMoved | NSTrackingActiveInKeyWindow | NSTrackingInVisibleRect
             owner:self
          userInfo:nil];
  [self addTrackingArea:area];
}

- (void)mouseExited:(NSEvent*)event {
  (void)event;
  _hover = -1;
  [self setNeedsDisplay:YES];
}

@end
