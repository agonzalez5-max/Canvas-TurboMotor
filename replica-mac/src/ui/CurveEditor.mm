#import "CurveEditor.h"

#include <cmath>

@implementation CurveEditor {
  NSPoint _points[4];
  int _count;
  int _drag;
}

- (instancetype)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _count = 2;
    _points[0] = NSMakePoint(0.0, 0.0);
    _points[1] = NSMakePoint(1.0, 1.0);
    _drag = -1;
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

- (void)setPointCount:(int)count {
  _count = MAX(2, MIN(4, count));
  if (_count >= 4) _points[3] = NSMakePoint(1.0, 1.0);
  [self setNeedsDisplay:YES];
}

- (void)setPoint:(NSPoint)point atIndex:(int)index {
  if (index < 0 || index >= _count) return;
  // X fija por punto; sólo se acepta Y.
  static const CGFloat xs[4] = {0.0, 1.0 / 3.0, 2.0 / 3.0, 1.0};
  _points[index] = NSMakePoint(xs[index], MAX(0.0, MIN(1.0, point.y)));
  [self setNeedsDisplay:YES];
}

- (NSRect)plotRect {
  return NSInsetRect(self.bounds, 10, 8);
}

- (NSPoint)viewPointFor:(NSPoint)normalized {
  NSRect r = [self plotRect];
  return NSMakePoint(r.origin.x + normalized.x * r.size.width,
                     r.origin.y + (1.0 - normalized.y) * r.size.height);
}

- (NSPoint)normalizedFor:(NSPoint)view {
  NSRect r = [self plotRect];
  if (r.size.width <= 0 || r.size.height <= 0) return NSZeroPoint;
  return NSMakePoint((view.x - r.origin.x) / r.size.width,
                     (view.y - r.origin.y) / r.size.height);
}

- (void)drawRect:(NSRect)dirty {
  (void)dirty;
  NSRect r = [self plotRect];
  [[NSColor colorWithWhite:0.13 alpha:1.0] setFill];
  NSBezierPath* back = [NSBezierPath bezierPathWithRoundedRect:r xRadius:4 yRadius:4];
  [back fill];

  [[NSColor colorWithWhite:0.30 alpha:1.0] setStroke];
  for (int i = 1; i < 4; ++i) {
    CGFloat t = i / 4.0;
    NSBezierPath* h = [NSBezierPath bezierPath];
    [h moveToPoint:NSMakePoint(r.origin.x, r.origin.y + r.size.height * t)];
    [h lineToPoint:NSMakePoint(NSMaxX(r), r.origin.y + r.size.height * t)];
    [h stroke];
    NSBezierPath* v = [NSBezierPath bezierPath];
    [v moveToPoint:NSMakePoint(r.origin.x + r.size.width * t, r.origin.y)];
    [v lineToPoint:NSMakePoint(r.origin.x + r.size.width * t, NSMaxY(r))];
    [v stroke];
  }

  NSBezierPath* line = [NSBezierPath bezierPath];
  for (int i = 0; i < _count; ++i) {
    NSPoint p = [self viewPointFor:_points[i]];
    if (i == 0)
      [line moveToPoint:p];
    else
      [line lineToPoint:p];
  }
  [[NSColor colorWithSRGBRed:0.30 green:0.62 blue:1.0 alpha:1.0] setStroke];
  line.lineWidth = 2.0;
  [line stroke];

  for (int i = 0; i < _count; ++i) {
    NSPoint p = [self viewPointFor:_points[i]];
    NSRect dot = NSMakeRect(p.x - 4.5, p.y - 4.5, 9, 9);
    [[NSColor whiteColor] setFill];
    [[NSBezierPath bezierPathWithOvalInRect:dot] fill];
  }
}

- (int)hitPoint:(NSPoint)p {
  for (int i = 0; i < _count; ++i) {
    NSPoint q = [self viewPointFor:_points[i]];
    if (std::abs(q.x - p.x) <= 9 && std::abs(q.y - p.y) <= 9) return i;
  }
  return -1;
}

- (void)mouseDown:(NSEvent*)event {
  NSPoint p = [self convertPoint:event.locationInWindow fromView:nil];
  _drag = [self hitPoint:p];
  if (_drag < 0) {
    // Doble clic añade un punto en la posición pulsada.
    if (event.clickCount >= 2 && _count < 4) {
      NSPoint n = [self normalizedFor:p];
      static const CGFloat xs[4] = {0.0, 1.0 / 3.0, 2.0 / 3.0, 1.0};
      int index = 1;
      while (index < _count && xs[index] < n.x) ++index;
      for (int i = _count; i > index; --i) _points[i] = _points[i - 1];
      _points[index] = NSMakePoint(xs[index], n.y);
      ++_count;
      _drag = index;
      [self setNeedsDisplay:YES];
      if (self.onChange) self.onChange();
    }
    return;
  }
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
}

@end
