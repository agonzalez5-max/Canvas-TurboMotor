#import "Chrome.h"
#import "Theme.h"

#include <cmath>

#pragma mark - Anillos de foco

@implementation RingButton

- (instancetype)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame];
  if (self) self.focusRingType = NSFocusRingTypeNone;
  return self;
}

- (BOOL)becomeFirstResponder {
  BOOL ok = [super becomeFirstResponder];
  [self setNeedsDisplay:YES];
  return ok;
}

- (BOOL)resignFirstResponder {
  BOOL ok = [super resignFirstResponder];
  [self setNeedsDisplay:YES];
  return ok;
}

- (void)drawRect:(NSRect)dirtyRect {
  (void)dirtyRect;
  [super drawRect:self.bounds];
  if (self.window.firstResponder != self || !self.window.isKeyWindow) return;
  // Los botones con capa recortan fuera de sus límites: ahí el anillo va dentro.
  CGFloat inset = self.bordered ? -2.5 : 1.0;
  NSRect ring = NSInsetRect(self.bounds, inset, inset);
  NSBezierPath* path = [NSBezierPath bezierPathWithRoundedRect:ring xRadius:6 yRadius:6];
  path.lineWidth = 2;
  [NSColor.keyboardFocusIndicatorColor setStroke];
  [path stroke];
}

@end

@implementation RingCheckbox
@end

#pragma mark - Marca

@implementation BrandMarkView

- (instancetype)initWithFrame:(NSRect)frame {
  if ((self = [super initWithFrame:frame])) self.translatesAutoresizingMaskIntoConstraints = NO;
  return self;
}

- (BOOL)isFlipped { return YES; }
- (BOOL)isOpaque { return NO; }

- (void)drawRect:(NSRect)dirtyRect {
  (void)dirtyRect;
  NSRect box = NSInsetRect(self.bounds, 0.5, 0.5);
  NSBezierPath* bg = [NSBezierPath bezierPathWithRoundedRect:box xRadius:10 yRadius:10];
  [ThemeInk() setFill];
  [bg fill];
  NSArray* colors = @[ ThemeAccentBorder(), ThemeLime(), ThemeOrange() ];
  for (int i = 0; i < 3; ++i) {
    NSColor* c = colors[(NSUInteger)i];
    NSRect bar = NSMakeRect(8.5 + i * 7.0, 8.0, 5.5, 20.0);
    NSBezierPath* p = [NSBezierPath bezierPathWithRoundedRect:bar xRadius:2.75 yRadius:2.75];
    [c setFill];
    [p fill];
  }
}

@end

#pragma mark - Rueda de tono dibujada

static void DrawHueWheel(NSRect outer, NSColor* centerColor) {
  CGFloat side = MIN(outer.size.width, outer.size.height);
  NSRect box = NSMakeRect(NSMidX(outer) - side / 2, NSMidY(outer) - side / 2, side, side);
  NSRect ring = NSInsetRect(box, 2, 2);
  NSPoint c = NSMakePoint(NSMidX(ring), NSMidY(ring));
  CGFloat rOut = ring.size.width / 2;
  CGFloat rIn = rOut - MAX(3.5, rOut * 0.2);

  for (int i = 0; i < 180; ++i) {
    CGFloat a0 = i * M_PI * 2 / 180, a1 = (i + 1.6) * M_PI * 2 / 180;
    NSBezierPath* wedge = [NSBezierPath bezierPath];
    [wedge moveToPoint:c];
    [wedge appendBezierPathWithArcWithCenter:c radius:rOut startAngle:a0 * 180 / M_PI
                                  endAngle:a1 * 180 / M_PI];
    [wedge closePath];
    [[NSColor colorWithHue:(CGFloat)i / 180.0 saturation:0.72 brightness:0.86 alpha:1] setFill];
    [wedge fill];
  }
  NSBezierPath* hole = [NSBezierPath bezierPathWithOvalInRect:NSInsetRect(ring, rOut - rIn, rOut - rIn)];
  [ThemeCard() setFill];
  [hole fill];

  CGFloat chipSide = MAX(6, rIn * 0.92);
  NSRect chip = NSMakeRect(NSMidX(ring) - chipSide / 2, NSMidY(ring) - chipSide / 2,
                           chipSide, chipSide);
  NSBezierPath* chipPath = [NSBezierPath bezierPathWithRoundedRect:chip
                                                           xRadius:MIN(6, chipSide / 4)
                                                           yRadius:MIN(6, chipSide / 4)];
  [centerColor setFill];
  [chipPath fill];
}

#pragma mark - Chips

@implementation ChipButton

- (instancetype)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    self.bordered = NO;
    self.focusRingType = NSFocusRingTypeNone;
    self.chipRadius = 10;
    self.chipFontSize = 13;
    self.chipPadding = 12;
    self.fillColor = NSColor.clearColor;
    self.activeFillColor = ThemeInk();
    self.chipTextColor = ThemeInk();
    self.activeTextColor = NSColor.whiteColor;
    self.chipBorderColor = ThemeBorder();
    self.activeBorderColor = ThemeInk();
  }
  return self;
}

- (BOOL)becomeFirstResponder {
  BOOL ok = [super becomeFirstResponder];
  [self setNeedsDisplay:YES];
  return ok;
}

- (BOOL)resignFirstResponder {
  BOOL ok = [super resignFirstResponder];
  [self setNeedsDisplay:YES];
  return ok;
}

- (BOOL)isFlipped { return YES; }

- (NSSize)intrinsicContentSize {
  CGFloat h = MAX(24, self.chipFontSize + 14);
  NSDictionary* attrs = @{ NSFontAttributeName : ThemeFont(self.chipFontSize,
                                                           self.bold ? NSFontWeightMedium : NSFontWeightRegular) };
  CGFloat w = [self.title sizeWithAttributes:attrs].width + self.chipPadding * 2;
  if (self.showsWheel) w += 34;
  return NSMakeSize(ceil(w), h);
}

- (void)drawRect:(NSRect)dirtyRect {
  (void)dirtyRect;
  BOOL on = self.state == NSControlStateValueOn;
  NSColor* fill = on ? self.activeFillColor : self.fillColor;
  NSColor* border = on ? self.activeBorderColor : self.chipBorderColor;
  NSColor* text = on ? self.activeTextColor : self.chipTextColor;
  NSRect box = NSInsetRect(self.bounds, 0.5, 0.5);
  NSBezierPath* path = [NSBezierPath bezierPathWithRoundedRect:box
                                                       xRadius:self.chipRadius
                                                       yRadius:self.chipRadius];
  if (fill.alphaComponent > 0.001) {
    [fill setFill];
    [path fill];
  }
  if (border && border.alphaComponent > 0.001) {
    border = [border colorWithAlphaComponent:self.enabled ? border.alphaComponent : 0.4];
    [border setStroke];
    path.lineWidth = 1;
    [path stroke];
  }

  CGFloat textInset = self.chipPadding;
  if (self.showsWheel) {
    CGFloat side = MIN(28, self.bounds.size.height - 8);
    NSRect wheelBox = NSMakeRect(self.chipPadding, (self.bounds.size.height - side) / 2, side, side);
    DrawHueWheel(wheelBox, self.wheelColor ?: ThemeOrange());
    textInset += side + 6;
  }

  NSMutableParagraphStyle* ps = [NSMutableParagraphStyle new];
  ps.alignment = NSTextAlignmentCenter;
  ps.lineBreakMode = NSLineBreakByTruncatingTail;
  NSDictionary* attrs = @{
    NSFontAttributeName : ThemeFont(self.chipFontSize, self.bold ? NSFontWeightMedium : NSFontWeightRegular),
    NSForegroundColorAttributeName : self.enabled ? text : [text colorWithAlphaComponent:0.45],
    NSParagraphStyleAttributeName : ps,
  };
  CGFloat h = [self.title sizeWithAttributes:attrs].height;
  NSRect tr = NSMakeRect(textInset, (self.bounds.size.height - h) / 2.0,
                         MAX(0, self.bounds.size.width - textInset - self.chipPadding), h);
  [self.title drawInRect:tr withAttributes:attrs];

  if (self.window.firstResponder == self && self.window.isKeyWindow) {
    NSRect ring = NSInsetRect(self.bounds, 2.5, 2.5);
    NSBezierPath* rp = [NSBezierPath bezierPathWithRoundedRect:ring
                                                       xRadius:MAX(4, self.chipRadius - 2)
                                                       yRadius:MAX(4, self.chipRadius - 2)];
    rp.lineWidth = 2;
    [ThemeAccent() setStroke];
    [rp stroke];
  }
}

@end

#pragma mark - Raíl

@implementation ToolButton

- (instancetype)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    self.bordered = NO;
    self.buttonType = NSButtonTypeToggle;
    self.imagePosition = NSImageOnly;
    self.focusRingType = NSFocusRingTypeNone;
    self.usesLimeIcon = YES;
  }
  return self;
}

- (BOOL)isFlipped { return YES; }

- (BOOL)becomeFirstResponder {
  BOOL ok = [super becomeFirstResponder];
  [self setNeedsDisplay:YES];
  return ok;
}

- (BOOL)resignFirstResponder {
  BOOL ok = [super resignFirstResponder];
  [self setNeedsDisplay:YES];
  return ok;
}

- (void)drawRect:(NSRect)dirtyRect {
  (void)dirtyRect;
  BOOL on = self.state == NSControlStateValueOn;
  NSRect box = NSInsetRect(self.bounds, 0.5, 1.5);
  if (on) {
    NSBezierPath* p = [NSBezierPath bezierPathWithRoundedRect:box xRadius:9 yRadius:9];
    [ThemeInk() setFill];
    [p fill];
  }
  [super drawRect:self.bounds];

  if (self.keyText.length) {
    NSColor* key = on ? ThemeLime() : ThemeFaint();
    NSDictionary* attrs = @{
      NSFontAttributeName : ThemeFont(8, NSFontWeightSemibold),
      NSForegroundColorAttributeName : key,
    };
    CGFloat h = [self.keyText sizeWithAttributes:attrs].height;
    [self.keyText drawAtPoint:NSMakePoint(self.bounds.size.width - 9,
                                          self.bounds.size.height - h - 4)
               withAttributes:attrs];
  }

  if (self.window.firstResponder == self && self.window.isKeyWindow) {
    NSRect ring = NSInsetRect(self.bounds, 2, 3);
    NSBezierPath* rp = [NSBezierPath bezierPathWithRoundedRect:ring xRadius:8 yRadius:8];
    rp.lineWidth = 2;
    [ThemeAccent() setStroke];
    [rp stroke];
  }
}

@end

#pragma mark - Muestra de trazo

@implementation StrokePreview

- (instancetype)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    self.strokeWidth = 4;
    self.strokeOpacity = 0.9;
    self.strokeColor = ThemeInk();
    self.soft = NO;
  }
  return self;
}

- (BOOL)isFlipped { return YES; }
- (BOOL)isOpaque { return NO; }

- (void)drawRect:(NSRect)dirtyRect {
  (void)dirtyRect;
  CGFloat w = self.bounds.size.width, h = self.bounds.size.height;
  if (w < 8 || h < 6) return;
  NSBezierPath* p = [NSBezierPath bezierPath];
  [p moveToPoint:NSMakePoint(4, h * 0.68)];
  [p curveToPoint:NSMakePoint(w * 0.55, h * 0.46)
    controlPoint1:NSMakePoint(w * 0.22, h * 0.10)
    controlPoint2:NSMakePoint(w * 0.38, h * 0.88)];
  [p curveToPoint:NSMakePoint(w - 4, h * 0.52)
    controlPoint1:NSMakePoint(w * 0.72, h * 0.16)
    controlPoint2:NSMakePoint(w * 0.88, h * 0.44)];
  p.lineCapStyle = NSLineCapStyleRound;
  p.lineJoinStyle = NSLineJoinStyleRound;
  CGFloat width = MIN(self.strokeWidth, h * 0.7);

  if (self.soft) {
    NSColor* halo = [self.strokeColor colorWithAlphaComponent:self.strokeOpacity * 0.16];
    [halo setStroke];
    p.lineWidth = width * 1.9;
    [p stroke];
    [[self.strokeColor colorWithAlphaComponent:self.strokeOpacity * 0.55] setStroke];
  } else {
    [[self.strokeColor colorWithAlphaComponent:self.strokeOpacity] setStroke];
  }
  if (self.dashPattern.length) {
    CGFloat dash[8];
    int n = 0;
    for (NSString* piece in [self.dashPattern componentsSeparatedByString:@" "]) {
      if (n >= 8) break;
      dash[n++] = piece.doubleValue;
    }
    if (n) [p setLineDash:dash count:n phase:0];
  }
  p.lineWidth = width;
  [p stroke];
}

@end

#pragma mark - Rueda de color

@implementation ColorWheel

- (instancetype)initWithFrame:(NSRect)frame {
  if ((self = [super initWithFrame:frame])) {
    self.color = ThemeOrange();
    self.translatesAutoresizingMaskIntoConstraints = NO;
  }
  return self;
}

- (BOOL)isFlipped { return YES; }
- (BOOL)isOpaque { return NO; }

- (void)drawRect:(NSRect)dirtyRect {
  (void)dirtyRect;
  DrawHueWheel(self.bounds, self.color);
  if (self.window.firstResponder == self && self.window.isKeyWindow) {
    NSBezierPath* rp = [NSBezierPath bezierPathWithRoundedRect:NSInsetRect(self.bounds, -2, -2)
                                                       xRadius:10 yRadius:10];
    rp.lineWidth = 2;
    [ThemeAccent() setStroke];
    [rp stroke];
  }
}

- (BOOL)becomeFirstResponder {
  BOOL ok = [super becomeFirstResponder];
  [self setNeedsDisplay:YES];
  return ok;
}

- (void)pick:(NSEvent*)event {
  NSPoint p = [self convertPoint:event.locationInWindow fromView:nil];
  CGFloat side = MIN(self.bounds.size.width, self.bounds.size.height);
  NSPoint c = NSMakePoint(self.bounds.size.width / 2, self.bounds.size.height / 2);
  (void)side;
  CGFloat angle = atan2(p.y - c.y, p.x - c.x);
  CGFloat hue = angle / (M_PI * 2);
  if (hue < 0) hue += 1;
  if (self.onHue) self.onHue(hue);
}

- (void)mouseDown:(NSEvent*)event { [self.window makeFirstResponder:self]; [self pick:event]; }
- (void)mouseDragged:(NSEvent*)event { [self pick:event]; }

@end

@implementation StripeLabel

- (instancetype)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _text = @"";
    _font = [NSFont systemFontOfSize:12];
    _textColor = NSColor.labelColor;
    self.translatesAutoresizingMaskIntoConstraints = NO;
    self.wantsLayer = YES;
  }
  return self;
}

- (BOOL)isFlipped { return YES; }

- (NSSize)intrinsicContentSize {
  NSSize s = [self.text sizeWithAttributes:@{NSFontAttributeName : self.font}];
  return NSMakeSize(ceil(s.width), ceil(self.font.ascender - self.font.descender));
}

- (void)setText:(NSString*)text {
  _text = [text copy];
  [self invalidateIntrinsicContentSize];
  [self setNeedsDisplay:YES];
}

- (void)setFont:(NSFont*)font {
  _font = font;
  [self invalidateIntrinsicContentSize];
  [self setNeedsDisplay:YES];
}

- (void)drawRect:(NSRect)dirty {
  (void)dirty;
  [self.text drawInRect:self.bounds
         withAttributes:@{NSFontAttributeName : self.font, NSForegroundColorAttributeName : self.textColor}];
}

- (BOOL)isAccessibilityElement { return YES; }
- (NSString*)accessibilityRole { return NSAccessibilityStaticTextRole; }
- (NSString*)accessibilityValue { return self.text; }

@end

@implementation HeaderView
- (BOOL)isFlipped { return YES; }
- (void)setFrameSize:(NSSize)size {
  [super setFrameSize:size];
  if (self.onLayout) self.onLayout();
}
@end

@implementation PaperView

- (instancetype)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _paperColor = NSColor.whiteColor;
    self.translatesAutoresizingMaskIntoConstraints = NO;
  }
  return self;
}

- (BOOL)isOpaque { return YES; }

// Velo del borde superior: alfa vertical por caída suave y algo más denso hacia
// la derecha, donde el material del sistema aclara más.
- (NSImage*)veilImageForSize:(NSSize)size {
  int w = (int)ceil(size.width), h = (int)ceil(size.height);
  if (w < 1 || h < 1) return nil;
  if (_veil && NSEqualSizes(_veilSize, NSMakeSize(w, h)) && _veilColor == self.fadeColor)
    return _veil;
  NSBitmapImageRep* rep =
      [[NSBitmapImageRep alloc] initWithBitmapDataPlanes:NULL
                                              pixelsWide:w
                                              pixelsHigh:h
                                           bitsPerSample:8
                                         samplesPerPixel:4
                                                hasAlpha:YES
                                                isPlanar:NO
                                          colorSpaceName:NSDeviceRGBColorSpace
                                             bytesPerRow:w * 4
                                            bitsPerPixel:32];
  unsigned char* d = rep.bitmapData;
  NSColor* c = [self.fadeColor colorUsingColorSpace:NSColorSpace.deviceRGBColorSpace];
  CGFloat cr = c.redComponent, cg = c.greenComponent, cb = c.blueComponent;
  for (int y = 0; y < h; y++) {
    CGFloat vt = (CGFloat)y / (CGFloat)h;
    CGFloat v = 1.0 - vt;
    v = v * v * (3 - 2 * v);
    for (int x = 0; x < w; x++) {
      CGFloat hx = (CGFloat)x / (CGFloat)w;
      CGFloat bias = 1.0; (void)hx;
      unsigned char a = (unsigned char)lround(255.0 * v * bias);
      unsigned char* p = d + (y * w + x) * 4;
      p[0] = (unsigned char)lround(cr * 255.0);
      p[1] = (unsigned char)lround(cg * 255.0);
      p[2] = (unsigned char)lround(cb * 255.0);
      p[3] = a;
    }
  }
  NSImage* img = [[NSImage alloc] initWithSize:NSMakeSize(w, h)];
  [img addRepresentation:rep];
  _veil = img;
  _veilSize = NSMakeSize(w, h);
  _veilColor = self.fadeColor;
  return img;
}

- (void)setFadeHeight:(CGFloat)h {
  _fadeHeight = h;
  [self setNeedsDisplay:YES];
}

- (void)setPaperColor:(NSColor*)color {
  _paperColor = color;
  [self setNeedsDisplay:YES];
}

- (void)drawRect:(NSRect)dirty {
  (void)dirty;
  [self.paperColor setFill];
  NSRectFillUsingOperation(self.bounds, NSCompositingOperationSourceOver);
  if (self.fadeColor && self.fadeHeight > 0) {
    NSRect r = NSMakeRect(0, NSMaxY(self.bounds) - self.fadeHeight, NSWidth(self.bounds),
                          self.fadeHeight);
    NSImage* veil = [self veilImageForSize:r.size];
    [veil drawInRect:r fromRect:NSZeroRect
           operation:NSCompositingOperationSourceOver
            fraction:1.0
      respectFlipped:YES
               hints:nil];
  }
}

@end

NSView* Hairline(void) {
  NSView* v = [NSView new];
  v.translatesAutoresizingMaskIntoConstraints = NO;
  v.wantsLayer = YES;
  v.layer.backgroundColor = ThemeBorderSoft().CGColor;
  [v.heightAnchor constraintEqualToConstant:1].active = YES;
  return v;
}
