#import <Cocoa/Cocoa.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <execinfo.h>
#include <signal.h>
#include <unistd.h>

#import "CanvasView.h"
#import "Localize.h"
#import "KeyMap.h"
#import "CurveEditor.h"
#include "core/BrushPresets.h"
#include "core/Types.h"

@interface FlippedView : NSView
@end

@implementation FlippedView
- (BOOL)isFlipped { return YES; }
@end

#pragma mark - Navegador

@interface NavigatorView : NSView
@property(nonatomic, weak) CanvasView* canvas;
@end

@implementation NavigatorView {
  NSTimer* _timer;
  CGRect _thumbRect;
}

- (instancetype)initWithFrame:(NSRect)frame {
  if ((self = [super initWithFrame:frame])) {
    _timer = [NSTimer timerWithTimeInterval:0.45
                                    target:self
                                  selector:@selector(refresh:)
                                  userInfo:nil
                                   repeats:YES];
    _timer.tolerance = 0.2;
    [[NSRunLoop mainRunLoop] addTimer:_timer forMode:NSRunLoopCommonModes];
  }
  return self;
}

- (void)dealloc { [_timer invalidate]; }
- (BOOL)isFlipped { return YES; }

- (void)refresh:(NSTimer*)timer {
  (void)timer;
  if (self.window && self.canvas) [self setNeedsDisplay:YES];
}

- (void)drawRect:(NSRect)dirty {
  (void)dirty;
  CGContextRef ctx = NSGraphicsContext.currentContext.CGContext;
  CGColorRef bg = CGColorCreateGenericGray(0.16, 1.0);
  CGContextSetFillColorWithColor(ctx, bg);
  CGContextFillRect(ctx, self.bounds);
  CGColorRelease(bg);
  if (!self.canvas) return;

  int cw = self.canvas.canvasWidth, ch = self.canvas.canvasHeight;
  if (cw <= 0 || ch <= 0) return;
  CGFloat availW = self.bounds.size.width - 16, availH = self.bounds.size.height - 16;
  CGFloat k = std::min(availW / cw, availH / ch);
  int tw = std::max(1, (int)(cw * k)), th = std::max(1, (int)(ch * k));
  _thumbRect = CGRectMake((self.bounds.size.width - tw) / 2, (self.bounds.size.height - th) / 2,
                          tw, th);

  size_t bytes = (size_t)tw * th * 4;
  uint8_t* buf = static_cast<uint8_t*>(malloc(bytes));
  if (!buf) return;
  int ow = 0, oh = 0;
  [self.canvas renderThumbnailInto:buf maxWidth:tw maxHeight:th outWidth:&ow outHeight:&oh];
  if (ow > 0 && oh > 0) {
    CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
    CGDataProviderRef provider = CGDataProviderCreateWithData(
        nullptr, buf, (size_t)ow * oh * 4,
        [](void* info, const void* data, size_t size) {
          (void)info; (void)size; free(const_cast<void*>(data));
        });
    CGImageRef image = CGImageCreate(ow, oh, 8, 32, (size_t)ow * 4, space,
                                     kCGImageAlphaPremultipliedLast | kCGBitmapByteOrder32Big, provider,
                                     nullptr, false, kCGRenderingIntentDefault);
    if (image) {
      CGContextDrawImage(ctx, _thumbRect, image);
      CGImageRelease(image);
    }
    CGDataProviderRelease(provider);
    CGColorSpaceRelease(space);
  } else {
    free(buf);
  }

  // Rectángulo de vista.
  RectI visible{};
  [self.canvas getVisibleCanvasRect:&visible];
  if (!visible.empty()) {
    CGRect vr = CGRectMake(_thumbRect.origin.x + visible.x * _thumbRect.size.width / cw,
                           _thumbRect.origin.y + visible.y * _thumbRect.size.height / ch,
                           visible.w * _thumbRect.size.width / cw,
                           visible.h * _thumbRect.size.height / ch);
    CGContextSetStrokeColorWithColor(ctx, CGColorGetConstantColor(kCGColorWhite));
    CGContextSetLineWidth(ctx, 1.0);
    CGContextStrokeRect(ctx, vr);
    CGContextSetStrokeColorWithColor(ctx, CGColorGetConstantColor(kCGColorBlack));
    CGContextStrokeRect(ctx, CGRectInset(vr, -1, -1));
  }
}

- (void)centerWithEvent:(NSEvent*)event {
  if (_thumbRect.size.width <= 0) return;
  NSPoint p = [self convertPoint:event.locationInWindow fromView:nil];
  CGFloat fx = (p.x - _thumbRect.origin.x) / _thumbRect.size.width;
  CGFloat fy = (p.y - _thumbRect.origin.y) / _thumbRect.size.height;
  fx = std::max(0.0, std::min(1.0, fx));
  fy = std::max(0.0, std::min(1.0, fy));
  [self.canvas centerOnCanvasPoint:NSMakePoint(fx * self.canvas.canvasWidth,
                                              fy * self.canvas.canvasHeight)];
}

- (void)mouseDown:(NSEvent*)event { [self centerWithEvent:event]; }
- (void)mouseDragged:(NSEvent*)event { [self centerWithEvent:event]; }

@end

#pragma mark - Delegado

// Asa de arrastre para reordenar capas: cada paso de 14 px mueve una posición.
@interface LayerGripView : NSView
@property(nonatomic) NSInteger row;
@property(nonatomic, copy) void (^onStep)(NSInteger row, int delta);
@end

@implementation LayerGripView {
  NSPoint _anchor;
}

- (BOOL)isFlipped { return YES; }
- (BOOL)acceptsFirstMouse:(NSEvent*)event { (void)event; return YES; }

- (void)drawRect:(NSRect)dirtyRect {
  (void)dirtyRect;
  [[NSColor colorWithWhite:0.62 alpha:1] setFill];
  for (int i = 0; i < 3; ++i)
    NSRectFill(NSMakeRect(2, 3 + i * 4, 8, 1));
}

- (void)mouseDown:(NSEvent*)event {
  _anchor = [self convertPoint:event.locationInWindow fromView:nil];
}

- (void)mouseDragged:(NSEvent*)event {
  NSPoint p = [self convertPoint:event.locationInWindow fromView:nil];
  CGFloat dy = p.y - _anchor.y;
  while (fabs(dy) >= 14) {
    int delta = dy > 0 ? -1 : 1;  // vista invertida: bajar el ratón baja la capa
    if (self.onStep) self.onStep(self.row, delta);
    _anchor.y += dy > 0 ? 14 : -14;
    dy = p.y - _anchor.y;
  }
}

- (void)resetCursorRects {
  [self addCursorRect:self.bounds cursor:NSCursor.openHandCursor];
}

@end

// Botón con anillo de foco dibujado por él mismo: el anillo del sistema no se
// ve sobre fondos con capa y tampoco sale en las capturas del canvas.
@interface RingButton : NSButton
@end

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

// Igual que RingButton, para las casillas: el anillo se dibuja siempre que
// tengan el foco, también sobre filas de capa con fondo.
@interface RingCheckbox : RingButton
@end

@implementation RingCheckbox
@end

@interface AppDelegate : NSObject <NSApplicationDelegate>
@property(nonatomic, strong) NSWindow* window;
@property(nonatomic, strong) CanvasView* canvas;
@property(nonatomic, strong) NSTextField* status;
@property(nonatomic, strong) NSTextField* zoomLabel;
@property(nonatomic, strong) NSColorWell* colorWell;
@property(nonatomic, strong) NavigatorView* navigator;
@property(nonatomic, strong) NSMutableArray<NSButton*>* toolButtons;
@property(nonatomic, strong) NSMutableDictionary<NSNumber*, NSSlider*>* sliders;
@property(nonatomic, strong) NSMutableDictionary<NSNumber*, NSTextField*>* values;
@property(nonatomic, strong) NSButton* followButton;
@property(nonatomic, strong) CurveEditor* curveEditor;
@property(nonatomic, strong) NSSegmentedControl* curvePick;
@property(nonatomic, strong) NSPopUpButton* presetPopup;
@property(nonatomic, strong) NSButton* presetDelete;
@property(nonatomic, strong) NSButton* paperDelete;
@property(nonatomic) BOOL syncingCurves;
@property(nonatomic, strong) NSStackView* layerList;
@property(nonatomic, strong) NSTimer* autosaveTimer;
@property(nonatomic, strong) NSPopUpButton* selectModePopup;
@property(nonatomic, strong) NSSlider* wandToleranceSlider;
@property(nonatomic, strong) NSPopUpButton* filterPopup;
@property(nonatomic, strong) NSSlider* filterASlider;
@property(nonatomic, strong) NSSlider* filterBSlider;
@property(nonatomic, strong) NSTextField* filterALabel;
@property(nonatomic, strong) NSTextField* filterBLabel;
@property(nonatomic) int lastFilterKind;
@property(nonatomic, strong) NSStackView* historyStack;
@property(nonatomic, strong) NSView* inspectorView;
@property(nonatomic, strong) NSButton* quickMaskButton;
@property(nonatomic, strong) NSButton* fillReferenceButton;
@property(nonatomic, strong) NSTextField* hexField;
@property(nonatomic, strong) NSMutableArray<NSSlider*>* colorSliders;
@property(nonatomic, strong) NSMutableArray<NSTextField*>* colorValues;
@property(nonatomic, strong) NSStackView* toolRail;
@property(nonatomic, strong) NSWindow* toolSheet;
@property(nonatomic, strong) NSWindow* prefsSheet;
@property(nonatomic) BOOL terminating;
@property(nonatomic, strong) NSScrollView* inspectorScroll;
// Vistas retiradas que sobreviven un ciclo: si el clic que dispara el refresco
// destruyera su propio botón, AppKit acabaría liberándolo durante el evento.
@property(nonatomic, strong) NSMutableArray<NSView*>* retired;
@property(nonatomic, strong) NSMutableArray<NSView*>* keyChain;
@property(nonatomic) BOOL keyLoopScheduled;
@property(nonatomic, strong) NSStackView* swatchGrid;
@property(nonatomic, strong) NSStackView* swatchRow;
@property(nonatomic, strong) NSWindow* sizeSheet;
@property(nonatomic, strong) NSTextField* sizeWidthField;
@property(nonatomic, strong) NSTextField* sizeHeightField;
@property(nonatomic, strong) NSSegmentedControl* sizeOrient;
@property(nonatomic) BOOL sizeReplace;
@property(nonatomic, strong) NSView* prefsGeneral;
@property(nonatomic, strong) NSView* prefsKeys;
@property(nonatomic, strong) NSSegmentedControl* prefsTabs;
@end

@implementation AppDelegate

- (void)applicationDidFinishLaunching:(NSNotification*)note {
  (void)note;
  NSString* language = [NSUserDefaults.standardUserDefaults stringForKey:@"language"];
  LSetLanguage(language.length ? language : @"es");
  [self.window setAppearance:nil];
  NSApp.appearance = [NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];
  [self buildMenu];

  self.window = [[NSWindow alloc]
      initWithContentRect:NSMakeRect(0, 0, 1320, 880)
                styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable |
                          NSWindowStyleMaskMiniaturizable | NSWindowStyleMaskResizable
                  backing:NSBackingStoreBuffered
                    defer:NO];
  self.window.title = @"Réplica CSP — lienzo y herramientas";
  self.window.minSize = NSMakeSize(980, 640);
  self.window.titlebarAppearsTransparent = YES;
  [self.window center];

  NSView* root = [[NSView alloc] initWithFrame:NSMakeRect(0, 0, 1320, 880)];

  // Raíl de herramientas.
  NSStackView* rail = [[NSStackView alloc] init];
  rail.orientation = NSUserInterfaceLayoutOrientationVertical;
  rail.spacing = 4;
  rail.edgeInsets = NSEdgeInsetsMake(10, 6, 10, 6);
  rail.wantsLayer = YES;
  rail.layer.backgroundColor = [NSColor colorWithWhite:0.15 alpha:1.0].CGColor;
  rail.appearance = [NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];
  rail.detachesHiddenViews = YES;

  self.toolButtons = [NSMutableArray array];
  NSArray* tools = @[
    @[@"paintbrush.pointed.fill", @"Pincel (B)", @(CanvasToolBrush)],
    @[@"pencil", @"Lápiz (N)", @(CanvasToolPencil)],
    @[@"eraser.fill", @"Borrador (E)", @(CanvasToolEraser)],
    @[@"paintbucket.fill", @"Relleno (G)", @(CanvasToolFill)],
    @[@"line.diagonal", @"Línea (L)", @(CanvasToolLine)],
    @[@"rectangle", @"Rectángulo (R)", @(CanvasToolRect)],
    @[@"circle", @"Elipse (O)", @(CanvasToolEllipse)],
    @[@"eyedropper", @"Cuentagotas (I)", @(CanvasToolPicker)],
    @[@"hand.raised.fill", @"Mano (H)", @(CanvasToolHand)],
    @[@"rectangle.dashed", @"Marco (M)", @(CanvasToolSelectRect)],
    @[@"lasso", @"Lazo (Q)", @(CanvasToolLasso)],
    @[@"wand.and.stars", @"Varita (W)", @(CanvasToolWand)],
    @[@"arrow.up.and.down.and.arrow.left.and.right", @"Transformar (T)", @(CanvasToolTransform)],
  ];
  for (NSArray* item in tools) {
    NSButton* b = [self toolButton:item[0] tip:L(item[1]) tag:[item[2] integerValue]];
    [rail addArrangedSubview:b];
    [self.toolButtons addObject:b];
  }
  NSView* railFiller = [NSView new];
  [railFiller setContentHuggingPriority:1 forOrientation:NSLayoutConstraintOrientationVertical];
  [rail addArrangedSubview:railFiller];
  NSButton* fitButton = [self toolButton:@"arrow.up.left.and.arrow.down.right" tip:L(@"Ajustar (⌘0)") tag:-1];
  fitButton.target = self;
  fitButton.action = @selector(fitToWindow:);
  [rail addArrangedSubview:fitButton];
  self.toolRail = rail;
  [self applyToolVisibility];

  // Columna central.
  NSStackView* center = [[NSStackView alloc] init];
  center.orientation = NSUserInterfaceLayoutOrientationVertical;
  center.spacing = 0;

  NSStackView* toolbar = [[NSStackView alloc] init];
  toolbar.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  toolbar.spacing = 10;
  toolbar.edgeInsets = NSEdgeInsetsMake(8, 12, 8, 12);
  toolbar.wantsLayer = YES;
  toolbar.layer.backgroundColor = [NSColor colorWithWhite:0.12 alpha:1.0].CGColor;
  toolbar.appearance = [NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];

  self.colorWell = [[NSColorWell alloc] initWithFrame:NSMakeRect(0, 0, 40, 26)];
  self.colorWell.color = [NSColor colorWithSRGBRed:0.11 green:0.34 blue:0.84 alpha:1.0];
  self.colorWell.target = self;
  self.colorWell.action = @selector(colorChanged:);
  self.colorWell.accessibilityLabel = @"Color";
  [toolbar addArrangedSubview:self.colorWell];

  NSSlider* quickSize = [self addSlider:@selector(quickSizeChanged:) min:0.5 max:400 value:18
                                   to:toolbar width:170 key:-1];
  quickSize.toolTip = L(@"Tamaño");
  quickSize.accessibilityLabel = L(@"Tamaño del pincel");

  [toolbar addArrangedSubview:[NSView new]];
  [toolbar addArrangedSubview:[self textButton:L(@"Nuevo") action:@selector(newCanvas:)]];
  [toolbar addArrangedSubview:[self textButton:L(@"Exportar PNG") action:@selector(exportPNG:)]];

  self.canvas = [[CanvasView alloc] initWithFrame:NSMakeRect(0, 0, 800, 700)];
  [self applyTheme:[NSUserDefaults.standardUserDefaults stringForKey:@"theme"] ?: @"system"];
  __weak AppDelegate* weakSelf = self;
  self.canvas.onStatus = ^(NSString* text) { weakSelf.status.stringValue = text; };
  self.canvas.onToolChanged = ^{ [weakSelf syncToolButtons]; [weakSelf syncControls]; };
  self.canvas.onBrushChanged = ^{ [weakSelf syncControls]; };
  self.canvas.onViewChanged = ^{ [weakSelf.navigator setNeedsDisplay:YES]; };
  self.canvas.onHistoryChanged = ^{ [weakSelf reloadHistory]; };
  self.canvas.onColorPicked = ^(NSColor* color) {
    weakSelf.colorWell.color = color;
    [weakSelf.canvas setColor:color];
  };

  NSStackView* statusBar = [[NSStackView alloc] init];
  statusBar.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  statusBar.spacing = 8;
  statusBar.edgeInsets = NSEdgeInsetsMake(3, 10, 3, 10);
  statusBar.wantsLayer = YES;
  statusBar.layer.backgroundColor = [NSColor colorWithWhite:0.10 alpha:1.0].CGColor;
  statusBar.appearance = [NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];

  self.status = [self label:L(@"listo") size:10 mono:YES];
  self.status.textColor = [NSColor colorWithWhite:0.7 alpha:1];
  [self.status setContentCompressionResistancePriority:1 forOrientation:NSLayoutConstraintOrientationHorizontal];
  [statusBar addArrangedSubview:self.status];
  NSView* statusFiller = [NSView new];
  [statusFiller setContentHuggingPriority:1 forOrientation:NSLayoutConstraintOrientationHorizontal];
  [statusBar addArrangedSubview:statusFiller];
  [statusBar addArrangedSubview:[self textButton:L(@"−") action:@selector(zoomOut:)]];
  self.zoomLabel = [self label:L(@"100 %") size:10 mono:YES];
  [statusBar addArrangedSubview:self.zoomLabel];
  [statusBar addArrangedSubview:[self textButton:L(@"+") action:@selector(zoomIn:)]];
  [statusBar addArrangedSubview:[self textButton:L(@"Ajustar") action:@selector(fitToWindow:)]];
  [statusBar addArrangedSubview:[self textButton:L(@"100 %") action:@selector(actualSize:)]];
  [statusBar addArrangedSubview:[self textButton:L(@"0°") action:@selector(resetRotation:)]];

  [center addArrangedSubview:toolbar];
  [center addArrangedSubview:self.canvas];
  [center addArrangedSubview:statusBar];
  [center setHuggingPriority:NSLayoutPriorityDefaultHigh forOrientation:NSLayoutConstraintOrientationVertical];
  [self.canvas setContentHuggingPriority:1 forOrientation:NSLayoutConstraintOrientationVertical];
  [self.canvas setContentCompressionResistancePriority:1 forOrientation:NSLayoutConstraintOrientationVertical];

  // Inspector.
  NSView* inspector = [self buildInspector];
  self.inspectorView = inspector;

  NSStackView* columns = [[NSStackView alloc] init];
  columns.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  columns.spacing = 0;
  [columns addArrangedSubview:rail];
  [columns addArrangedSubview:center];
  [columns addArrangedSubview:inspector];
  columns.translatesAutoresizingMaskIntoConstraints = NO;
  [root addSubview:columns];

  [NSLayoutConstraint activateConstraints:@[
    [columns.topAnchor constraintEqualToAnchor:root.topAnchor],
    [columns.bottomAnchor constraintEqualToAnchor:root.bottomAnchor],
    [columns.leadingAnchor constraintEqualToAnchor:root.leadingAnchor],
    [columns.trailingAnchor constraintEqualToAnchor:root.trailingAnchor],
    [rail.widthAnchor constraintEqualToConstant:50],
    [inspector.widthAnchor constraintEqualToConstant:268],
    [toolbar.heightAnchor constraintEqualToConstant:44],
    [statusBar.heightAnchor constraintEqualToConstant:26],
  ]];

  self.window.contentView = root;
  self.window.autorecalculatesKeyViewLoop = NO;
  self.retired = [NSMutableArray array];
  [self.window makeKeyAndOrderFront:nil];
  [NSApp activateIgnoringOtherApps:YES];
  [self.window makeFirstResponder:self.canvas];
  [self.canvas fitToWindow];
  [self buildKeyLoop];
  [self syncToolButtons];
  [self syncControls];

  __weak AppDelegate* weakAuto = self;
  self.autosaveTimer = [NSTimer scheduledTimerWithTimeInterval:30
                                                      repeats:YES
                                                        block:^(NSTimer* timer) {
                                                          (void)timer;
                                                          if ([weakAuto.canvas dirty])
                                                            [weakAuto.canvas autosaveNow];
                                                        }];
  // La demo parte de un documento limpio para que la captura sea reproducible.
  BOOL demo = std::getenv("CSP_DEMO") != nullptr;
  self.lastFilterKind = -1;
  [self syncFilterControls];
  if (!demo && [self.canvas restoreFromRecovery]) {
    self.status.stringValue = @"sesión anterior recuperada";
    [self reloadLayers];
    [self syncControls];
  }

  if (demo) {
    [self.canvas runVisualDemo];
    if (const char* scrollTo = std::getenv("CSP_DEMO_INSPECTOR")) {
      dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 300 * NSEC_PER_MSEC),
                     dispatch_get_main_queue(), ^{
                       NSClipView* clip = self.inspectorScroll.contentView;
                       CGFloat maxY = MAX(0, clip.documentView.frame.size.height -
                                              clip.bounds.size.height);
                       CGFloat y = strcmp(scrollTo, "bottom") == 0 ? maxY
                                                                  : (CGFloat)atof(scrollTo);
                       [clip scrollToPoint:NSMakePoint(0, MIN(y, maxY))];
                       [self.inspectorScroll reflectScrolledClipView:clip];
                     });
    }
    if (const char* gd = std::getenv("CSP_DEMO_GUIDE")) {
      self.canvas.guideMode = strcmp(gd, "v") == 0 ? GuideSymmetryV
                              : strcmp(gd, "h") == 0 ? GuideSymmetryH
                                                     : GuidePerspective;
      [self.canvas demoGuide];
    }
    if (std::getenv("CSP_DEMO_FILLREF")) {
      [self.canvas demoFillReference];
      self.fillReferenceButton.state = self.canvas.fillReference ? NSControlStateValueOn
                                                                 : NSControlStateValueOff;
      if (std::getenv("CSP_DEMO_UNDO")) {
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 400 * NSEC_PER_MSEC),
                       dispatch_get_main_queue(), ^{
                         [self.canvas undo];
                       });
      }
    }
    if (std::getenv("CSP_DEMO_QMASK")) {
      [self.canvas demoQuickMask];
      if (std::getenv("CSP_DEMO_UNDO")) {
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 400 * NSEC_PER_MSEC),
                       dispatch_get_main_queue(), ^{
                         [self.canvas undo];
                       });
      }
    }
    if (std::getenv("CSP_DEMO_SELECT")) {
      [self.canvas demoSelection];
      if (const char* tf = std::getenv("CSP_DEMO_TRANSFORM")) {
        [self.canvas demoTransform];
        if (strcmp(tf, "commit") == 0) [self.canvas commitTransform];
      }
      if (std::getenv("CSP_DEMO_CROP")) [self.canvas cropToSelection];
      if (std::getenv("CSP_DEMO_FILTER") == nullptr) {
        // nada
      } else if (strcmp(std::getenv("CSP_DEMO_FILTER"), "sepia") == 0) {
        [self.canvas applyFilter:6 a:0 b:1 c:1];
      } else if (strcmp(std::getenv("CSP_DEMO_FILTER"), "blur") == 0) {
        [self.canvas applyFilter:0 a:8 b:0 c:1];
      } else {
        [self.canvas applyFilter:7 a:6 b:0 c:1];
      }
      if (std::getenv("CSP_DEMO_UNDO")) {
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 300 * NSEC_PER_MSEC),
                       dispatch_get_main_queue(), ^{
                         [self.canvas undo];
                       });
      }
    }
    [self reloadLayers];
  }

  if (std::getenv("CSP_AUTOSAVE")) {
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 400 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{
      [self.canvas autosaveNow];
    });
  }

  if (std::getenv("CSP_A11Y_AUDIT")) {
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 1200 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{
      NSMutableArray<NSView*>* all = [NSMutableArray array];
      NSWindow* target = self.window.attachedSheet ?: self.window;
      NSMutableArray<NSView*>* stack = [NSMutableArray arrayWithObject:target.contentView];
      while (stack.count) {
        NSView* v = stack.lastObject;
        [stack removeLastObject];
        [all addObject:v];
        [stack addObjectsFromArray:v.subviews];
      }
      int controls = 0, missing = 0;
      for (NSView* v in all) {
        BOOL isControl = [v isKindOfClass:NSControl.class] || [v isKindOfClass:NSColorWell.class];
        if (!isControl || [v isKindOfClass:NSScroller.class]) continue;
        if ([v isKindOfClass:NSTextField.class] && ![((NSTextField*)v) isEditable] &&
            ((NSTextField*)v).stringValue.length)
          continue;  // etiqueta estática: su texto ya es la etiqueta
        if ([v isKindOfClass:NSTextField.class] && [v.superview isKindOfClass:NSBox.class])
          continue;  // separador
        ++controls;
        NSString* label = v.accessibilityLabel;
        if (!label.length && [v isKindOfClass:NSButton.class]) {
          label = [(NSButton*)v title];
          if (!label.length) label = [(NSButton*)v toolTip];
        }
        if (!label.length && [v isKindOfClass:NSSegmentedControl.class] &&
            ((NSSegmentedControl*)v).segmentCount > 1)
          label = [(NSSegmentedControl*)v labelForSegment:0];
        if (!label.length) {
          ++missing;
          std::printf("SIN ETIQUETA: %s %s sup=%s txt=\"%s\"\n",
                      NSStringFromClass(v.class).UTF8String,
                      NSStringFromRect(v.frame).UTF8String,
                      NSStringFromClass(v.superview.class).UTF8String,
                      [v isKindOfClass:NSTextField.class]
                          ? ((NSTextField*)v).stringValue.UTF8String
                          : "");
        }
      }
      std::printf("auditoria: %d controles, %d sin etiqueta\n", controls, missing);
      std::fflush(stdout);
      exit(missing ? 1 : 0);
    });
  }
  if (const char* pf = std::getenv("CSP_DEMO_PREFS")) {
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 200 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{
      [self showPreferences:nil];
      if (strcmp(pf, "keys") == 0) {
        self.prefsTabs.selectedSegment = 1;
        self.prefsGeneral.hidden = YES;
        self.prefsKeys.hidden = NO;
      }
    });
  }
  if (std::getenv("CSP_DEMO_NEW")) {
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 200 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{
      [self newCanvas:nil];
    });
  }
  if (const char* snapshot = std::getenv("CSP_SNAPSHOT")) {
    const char* delayEnv = std::getenv("CSP_SNAPSHOT_DELAY");
    int delayMs = delayEnv ? atoi(delayEnv) : 900;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)delayMs * NSEC_PER_MSEC),
                   dispatch_get_main_queue(), ^{
      NSWindow* shot = self.window.attachedSheet ?: self.window;
      NSView* view = shot.contentView;
      NSBitmapImageRep* rep = nil;
      (void)shot;
      if (!rep) {
        [view layoutSubtreeIfNeeded];
        [view displayIfNeeded];
        rep = [view bitmapImageRepForCachingDisplayInRect:view.bounds];
        [view cacheDisplayInRect:view.bounds toBitmapImageRep:rep];
      }
      NSData* png = [rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}];
      [png writeToFile:[NSString stringWithUTF8String:snapshot] atomically:YES];
      if (std::getenv("CSP_SNAPSHOT_CPU")) {
        // Segundo disparo forzando la CPU en el mismo proceso: mismo estado, dos rutas.
        [self.canvas forceCpu:YES];
        [self.canvas setNeedsDisplay:YES];
        [self.canvas displayIfNeeded];
        NSBitmapImageRep* rep2 = [view bitmapImageRepForCachingDisplayInRect:view.bounds];
        [view cacheDisplayInRect:view.bounds toBitmapImageRep:rep2];
        NSData* png2 = [rep2 representationUsingType:NSBitmapImageFileTypePNG properties:@{}];
        [png2 writeToFile:[NSString stringWithUTF8String:std::getenv("CSP_SNAPSHOT_CPU")]
                atomically:YES];
      }
      // Con CSP_SNAPSHOT_KEEP la app sobrevive a la captura: los guiones de
      // interfaz sacan varias y deciden cuándo cerrar.
      if (!std::getenv("CSP_SNAPSHOT_KEEP")) [NSApp terminate:nil];
    });
  }

  if (std::getenv("CSP_SELFTEST")) {
    [self.canvas selftestStart];
    __block int sent = 0;
    NSTimer* t = [NSTimer timerWithTimeInterval:1.0 / 120.0
                                       repeats:YES
                                         block:^(NSTimer* timer) {
                                           if (sent++ >= 400) {
                                             [timer invalidate];
                                             [self.canvas selftestEnd];
                                             [self.canvas printMetrics];
                                             dispatch_after(
                                                 dispatch_time(DISPATCH_TIME_NOW, 300 * NSEC_PER_MSEC),
                                                 dispatch_get_main_queue(), ^{
                                                   [NSApp terminate:nil];
                                                 });
                                             return;
                                           }
                                           [self.canvas selftestPush];
                                         }];
    t.tolerance = 0.001;
    [[NSRunLoop mainRunLoop] addTimer:t forMode:NSRunLoopCommonModes];
  }
}

#pragma mark - Construcción de controles

- (NSTextField*)label:(NSString*)text size:(CGFloat)size mono:(BOOL)mono {
  NSTextField* l = [NSTextField labelWithString:text];
  l.font = mono ? [NSFont monospacedSystemFontOfSize:size weight:NSFontWeightRegular]
                : [NSFont systemFontOfSize:size];
  l.textColor = [NSColor secondaryLabelColor];
  return l;
}

- (NSButton*)checkbox:(NSString*)title action:(SEL)action {
  NSButton* b = [RingCheckbox buttonWithTitle:title target:self action:action];
  b.buttonType = NSButtonTypeSwitch;
  b.controlSize = NSControlSizeSmall;
  b.font = [NSFont systemFontOfSize:11];
  if (title.length) b.accessibilityLabel = title;
  return b;
}

- (NSButton*)textButton:(NSString*)title action:(SEL)action {
  NSButton* b = [RingButton buttonWithTitle:title target:self action:action];
  b.bezelStyle = NSBezelStyleRounded;
  b.controlSize = NSControlSizeSmall;
  b.accessibilityLabel = title;
  return b;
}

- (NSButton*)toolButton:(NSString*)symbol tip:(NSString*)tip tag:(NSInteger)tag {
  NSImage* image = [NSImage imageWithSystemSymbolName:symbol accessibilityDescription:tip];
  NSButton* b;
  if (image) {
    b = [RingButton buttonWithImage:image target:self action:@selector(toolSelected:)];
  } else {
    b = [RingButton buttonWithTitle:[tip substringToIndex:1] target:self action:@selector(toolSelected:)];
  }
  b.tag = tag;
  b.bezelStyle = NSBezelStyleRegularSquare;
  b.buttonType = NSButtonTypeToggle;
  b.imagePosition = NSImageOnly;
  b.toolTip = tip;
  b.accessibilityLabel = tip;
  b.translatesAutoresizingMaskIntoConstraints = NO;
  [b.widthAnchor constraintEqualToConstant:36].active = YES;
  [b.heightAnchor constraintEqualToConstant:32].active = YES;
  return b;
}

- (NSSlider*)addSlider:(SEL)action min:(double)min max:(double)max value:(double)value
                    to:(NSStackView*)stack width:(CGFloat)width key:(NSInteger)key {
  NSSlider* s = [NSSlider sliderWithValue:value minValue:min maxValue:max target:self action:action];
  s.accessibilityLabel = [NSString stringWithFormat:@"%ld", (long)key];
  s.continuous = YES;
  if (width > 0) {
    s.translatesAutoresizingMaskIntoConstraints = NO;
    [s.widthAnchor constraintEqualToConstant:width].active = YES;
  }
  if (key >= 0) {
    NSTextField* v = [self label:[NSString stringWithFormat:@"%.0f", value] size:10 mono:YES];
    v.alignment = NSTextAlignmentRight;
    v.translatesAutoresizingMaskIntoConstraints = NO;
    [v.widthAnchor constraintEqualToConstant:38].active = YES;
    NSStackView* row = [[NSStackView alloc] init];
    row.orientation = NSUserInterfaceLayoutOrientationHorizontal;
    row.spacing = 6;
    [row addArrangedSubview:s];
    [row addArrangedSubview:v];
    [stack addArrangedSubview:row];
    self.sliders[@(key)] = s;
    self.values[@(key)] = v;
  } else {
    [stack addArrangedSubview:s];
  }
  return s;
}

- (void)addSliderRow:(NSString*)title action:(SEL)action min:(double)min max:(double)max
               value:(double)value key:(NSInteger)key to:(NSStackView*)stack {
  NSStackView* row = [[NSStackView alloc] init];
  row.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  row.spacing = 6;
  row.translatesAutoresizingMaskIntoConstraints = NO;
  [row.widthAnchor constraintEqualToConstant:228].active = YES;

  NSTextField* l = [self label:L(title) size:11 mono:NO];
  l.translatesAutoresizingMaskIntoConstraints = NO;
  [l.widthAnchor constraintEqualToConstant:96].active = YES;
  [l setContentCompressionResistancePriority:999 forOrientation:NSLayoutConstraintOrientationHorizontal];

  NSSlider* s = [NSSlider sliderWithValue:value minValue:min maxValue:max target:self action:action];
  s.continuous = YES;
  s.accessibilityLabel = L(title);

  NSTextField* v = [self label:[NSString stringWithFormat:@"%.2f", value] size:10 mono:YES];
  v.alignment = NSTextAlignmentRight;
  v.translatesAutoresizingMaskIntoConstraints = NO;
  [v.widthAnchor constraintEqualToConstant:38].active = YES;

  [row addArrangedSubview:l];
  [row addArrangedSubview:s];
  [row addArrangedSubview:v];
  [stack addArrangedSubview:row];
  self.sliders[@(key)] = s;
  self.values[@(key)] = v;
}

- (NSView*)buildInspector {
  self.sliders = [NSMutableDictionary dictionary];
  self.values = [NSMutableDictionary dictionary];

  NSView* container = [[NSView alloc] init];
  container.wantsLayer = YES;
  container.layer.backgroundColor = [NSColor colorWithWhite:0.14 alpha:1.0].CGColor;
  container.appearance = [NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];

  NSScrollView* scroll = [[NSScrollView alloc] init];
  scroll.hasVerticalScroller = YES;
  scroll.drawsBackground = NO;
  scroll.translatesAutoresizingMaskIntoConstraints = NO;
  [container addSubview:scroll];
  [NSLayoutConstraint activateConstraints:@[
    [scroll.topAnchor constraintEqualToAnchor:container.topAnchor],
    [scroll.bottomAnchor constraintEqualToAnchor:container.bottomAnchor],
    [scroll.leadingAnchor constraintEqualToAnchor:container.leadingAnchor],
    [scroll.trailingAnchor constraintEqualToAnchor:container.trailingAnchor],
  ]];

  NSStackView* stack = [[NSStackView alloc] init];
  stack.orientation = NSUserInterfaceLayoutOrientationVertical;
  stack.alignment = NSLayoutAttributeLeading;
  stack.spacing = 6;
  stack.edgeInsets = NSEdgeInsetsMake(12, 12, 16, 12);
  stack.translatesAutoresizingMaskIntoConstraints = NO;

  NSView* doc = [[FlippedView alloc] initWithFrame:NSMakeRect(0, 0, 252, 940)];
  [doc addSubview:stack];
  [NSLayoutConstraint activateConstraints:@[
    [stack.topAnchor constraintEqualToAnchor:doc.topAnchor],
    [stack.leadingAnchor constraintEqualToAnchor:doc.leadingAnchor],
    [stack.trailingAnchor constraintEqualToAnchor:doc.trailingAnchor],
    [stack.bottomAnchor constraintEqualToAnchor:doc.bottomAnchor],
    [stack.widthAnchor constraintEqualToConstant:252],
  ]];
  scroll.documentView = doc;
  self.inspectorScroll = scroll;

  [stack addArrangedSubview:[self label:L(@"PINCEL") size:10 mono:YES]];
  NSPopUpButton* preset = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(0, 0, 220, 22) pullsDown:NO];
  preset.target = self;
  preset.action = @selector(brushPresetChanged:);
  preset.accessibilityLabel = L(@"Preset de pincel");
  [preset.widthAnchor constraintEqualToConstant:220].active = YES;
  self.presetPopup = preset;
  [stack addArrangedSubview:preset];

  NSStackView* presetRow = [[NSStackView alloc] init];
  presetRow.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  presetRow.spacing = 6;
  NSButton* savePreset = [self textButton:L(@"Guardar…") action:@selector(savePreset:)];
  savePreset.font = [NSFont systemFontOfSize:11];
  NSButton* deletePreset = [self textButton:L(@"Eliminar") action:@selector(deletePreset:)];
  deletePreset.font = [NSFont systemFontOfSize:11];
  self.presetDelete = deletePreset;
  [presetRow addArrangedSubview:savePreset];
  [presetRow addArrangedSubview:deletePreset];
  [stack addArrangedSubview:presetRow];
  [self reloadPresets];
  [self addSliderRow:@"Tamaño" action:@selector(sizeChanged:) min:0.5 max:400 value:18 key:0 to:stack];
  [self addSliderRow:@"Dureza" action:@selector(hardnessChanged:) min:0 max:1 value:0.55 key:1 to:stack];
  [self addSliderRow:L(@"Opacidad") action:@selector(opacityChanged:) min:0.01 max:1 value:1 key:2 to:stack];
  [self addSliderRow:@"Flujo" action:@selector(flowChanged:) min:0.02 max:1 value:1 key:3 to:stack];
  [self addSliderRow:@"Espaciado" action:@selector(spacingChanged:) min:0.01 max:1 value:0.10 key:4 to:stack];
  [self addSliderRow:@"Estabilizador" action:@selector(smoothingChanged:) min:0 max:0.95 value:0.35 key:5 to:stack];
  [self addSliderRow:@"Tam. ↔ presión" action:@selector(pressureSizeChanged:) min:0 max:1 value:0.6 key:6 to:stack];
  [self addSliderRow:@"Opac. ↔ presión" action:@selector(pressureOpacityChanged:) min:0 max:1 value:0.5 key:7 to:stack];
  [self addSliderRow:@"Redondez" action:@selector(roundnessChanged:) min:0.05 max:1 value:1 key:8 to:stack];
  [self addSliderRow:@"Ángulo" action:@selector(angleChanged:) min:-180 max:180 value:0 key:9 to:stack];
  [self addSliderRow:@"Inclinación" action:@selector(tiltChanged:) min:0 max:1 value:0 key:10 to:stack];
  [self addSliderRow:@"Remate entrada" action:@selector(taperInChanged:) min:0 max:200 value:0 key:11 to:stack];
  [self addSliderRow:@"Remate salida" action:@selector(taperOutChanged:) min:0 max:200 value:0 key:12 to:stack];
  [self addSliderRow:@"Histéresis" action:@selector(stabilizeChanged:) min:0 max:1 value:0 key:14 to:stack];
  [self addSliderRow:@"Grano de papel" action:@selector(grainChanged:) min:0 max:1 value:0 key:15 to:stack];

  NSStackView* paperRow = [[NSStackView alloc] init];
  paperRow.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  paperRow.spacing = 6;
  NSButton* loadPaper = [self textButton:L(@"Cargar papel…") action:@selector(loadPaper:)];
  loadPaper.font = [NSFont systemFontOfSize:11];
  NSButton* clearPaper = [self textButton:L(@"Quitar papel") action:@selector(clearPaper:)];
  clearPaper.font = [NSFont systemFontOfSize:11];
  self.paperDelete = clearPaper;
  [paperRow addArrangedSubview:loadPaper];
  [paperRow addArrangedSubview:clearPaper];
  [stack addArrangedSubview:paperRow];
  NSButton* follow = [self checkbox:L(@"El ángulo sigue el trazo")
                             action:@selector(angleFollowChanged:)];
  self.followButton = follow;
  [stack addArrangedSubview:follow];

  [stack addArrangedSubview:[self label:L(@"DINÁMICA") size:10 mono:YES]];
  NSSegmentedControl* curvePick =
      [NSSegmentedControl segmentedControlWithLabels:@[ L(@"Tamaño"), L(@"Opacidad"), L(@"Flujo") ]
                                        trackingMode:NSSegmentSwitchTrackingSelectOne
                                              target:self
                                              action:@selector(curvePicked:)];
  curvePick.selectedSegment = 0;
  self.curvePick = curvePick;
  [stack addArrangedSubview:curvePick];

  CurveEditor* editor = [[CurveEditor alloc] initWithFrame:NSMakeRect(0, 0, 228, 108)];
  editor.translatesAutoresizingMaskIntoConstraints = NO;
  [editor.heightAnchor constraintEqualToConstant:108].active = YES;
  [editor.widthAnchor constraintEqualToConstant:228].active = YES;
  __weak AppDelegate* weakDeck = self;
  editor.onChange = ^{
    if (!weakDeck.syncingCurves) [weakDeck curveEdited];
  };
  self.curveEditor = editor;
  [stack addArrangedSubview:editor];

  NSTextField* curveHint =
      [NSTextField labelWithString:L(@"Arrastra los puntos · doble clic añade · ⌥ clic quita")];
  curveHint.font = [NSFont systemFontOfSize:9];
  curveHint.textColor = [NSColor secondaryLabelColor];
  [stack addArrangedSubview:curveHint];

  NSButton* curveReset = [self textButton:L(@"Restablecer curva") action:@selector(curveReset:)];
  curveReset.font = [NSFont systemFontOfSize:11];
  [stack addArrangedSubview:curveReset];

  [stack addArrangedSubview:[self label:L(@"COLOR") size:10 mono:YES]];
  self.colorSliders = [NSMutableArray array];
  self.colorValues = [NSMutableArray array];
  NSStackView* hexRow = [[NSStackView alloc] init];
  hexRow.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  hexRow.spacing = 6;
  self.hexField = [[NSTextField alloc] initWithFrame:NSMakeRect(0, 0, 96, 22)];
  self.hexField.placeholderString = @"#RRGGBB";
  self.hexField.target = self;
  self.hexField.action = @selector(hexChanged:);
  self.hexField.accessibilityLabel = L(@"Color hexadecimal");
  [self.hexField.widthAnchor constraintEqualToConstant:96].active = YES;
  [hexRow addArrangedSubview:self.hexField];
  NSButton* addSwatch = [self textButton:L(@"+ Muestra") action:@selector(addSwatch:)];
  addSwatch.font = [NSFont systemFontOfSize:10];
  addSwatch.accessibilityLabel = L(@"Añadir muestra de color");
  [hexRow addArrangedSubview:addSwatch];
  [stack addArrangedSubview:hexRow];

  NSArray* componentNames = @[ @"R", @"G", @"B" ];
  for (NSString* name in componentNames) {
    NSStackView* row = [[NSStackView alloc] init];
    row.orientation = NSUserInterfaceLayoutOrientationHorizontal;
    row.spacing = 6;
    NSTextField* tag = [self label:name size:10 mono:YES];
    [tag.widthAnchor constraintEqualToConstant:12].active = YES;
    NSSlider* slider = [NSSlider sliderWithValue:0 minValue:0 maxValue:255 target:self
                                          action:@selector(colorComponentChanged:)];
    slider.continuous = YES;
    slider.accessibilityLabel = [NSString stringWithFormat:@"%@ %@", L(@"Componente"), name];
    [slider.widthAnchor constraintEqualToConstant:160].active = YES;
    NSTextField* value = [self label:@"0" size:10 mono:YES];
    value.alignment = NSTextAlignmentRight;
    [value.widthAnchor constraintEqualToConstant:34].active = YES;
    [row addArrangedSubview:tag];
    [row addArrangedSubview:slider];
    [row addArrangedSubview:value];
    [self.colorSliders addObject:slider];
    [self.colorValues addObject:value];
    [stack addArrangedSubview:row];
  }

  self.swatchGrid = [[NSStackView alloc] init];
  self.swatchGrid.orientation = NSUserInterfaceLayoutOrientationVertical;
  self.swatchGrid.alignment = NSLayoutAttributeLeading;
  self.swatchGrid.spacing = 4;
  [stack addArrangedSubview:self.swatchGrid];
  [self rebuildSwatches];

  NSBox* sepFill = [NSBox new];
  sepFill.title = @"";
  sepFill.translatesAutoresizingMaskIntoConstraints = NO;
  [sepFill.heightAnchor constraintEqualToConstant:1].active = YES;
  [sepFill.widthAnchor constraintEqualToConstant:228].active = YES;
  [stack addArrangedSubview:sepFill];
  [stack addArrangedSubview:[self label:L(@"RELLENO") size:10 mono:YES]];
  [self addSliderRow:@"Tolerancia" action:@selector(fillToleranceChanged:) min:0 max:1 value:0.12 key:13 to:stack];
  self.fillReferenceButton = [self checkbox:L(@"Usar capa de abajo")
                                    action:@selector(fillReferenceChanged:)];
  [stack addArrangedSubview:self.fillReferenceButton];

  NSBox* sep1 = [NSBox new];
  sep1.title = @"";
  sep1.translatesAutoresizingMaskIntoConstraints = NO;
  [sep1.heightAnchor constraintEqualToConstant:1].active = YES;
  [sep1.widthAnchor constraintEqualToConstant:228].active = YES;
  [stack addArrangedSubview:sep1];
  [stack addArrangedSubview:[self label:L(@"LIENZO") size:10 mono:YES]];
  NSStackView* sizeRow = [[NSStackView alloc] init];
  sizeRow.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  sizeRow.spacing = 6;
  NSTextField* wField = [NSTextField textFieldWithString:@"2400"];
  NSTextField* hField = [NSTextField textFieldWithString:@"1800"];
  wField.tag = 100;
  hField.tag = 101;
  wField.accessibilityLabel = L(@"Ancho del lienzo");
  hField.accessibilityLabel = L(@"Alto del lienzo");
  for (NSTextField* f in @[ wField, hField ]) {
    f.translatesAutoresizingMaskIntoConstraints = NO;
    [f.widthAnchor constraintEqualToConstant:64].active = YES;
  }
  [sizeRow addArrangedSubview:wField];
  [sizeRow addArrangedSubview:[self label:L(@"×") size:11 mono:NO]];
  [sizeRow addArrangedSubview:hField];
  [stack addArrangedSubview:sizeRow];
  NSStackView* canvasRow = [[NSStackView alloc] init];
  canvasRow.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  canvasRow.spacing = 6;
  [canvasRow addArrangedSubview:[self textButton:L(@"Redimensionar") action:@selector(resizeCanvas:)]];
  [canvasRow addArrangedSubview:[self textButton:L(@"Nuevo") action:@selector(newCanvas:)]];
  [stack addArrangedSubview:canvasRow];

  NSBox* sep2 = [NSBox new];
  sep2.title = @"";
  sep2.translatesAutoresizingMaskIntoConstraints = NO;
  [sep2.heightAnchor constraintEqualToConstant:1].active = YES;
  [sep2.widthAnchor constraintEqualToConstant:228].active = YES;
  [stack addArrangedSubview:sep2];
  [stack addArrangedSubview:[self label:L(@"HISTORIAL") size:10 mono:YES]];
  NSScrollView* historyScroll = [[NSScrollView alloc] init];
  historyScroll.hasVerticalScroller = YES;
  historyScroll.drawsBackground = NO;
  historyScroll.translatesAutoresizingMaskIntoConstraints = NO;
  [historyScroll.heightAnchor constraintEqualToConstant:110].active = YES;
  [historyScroll.widthAnchor constraintEqualToConstant:220].active = YES;
  self.historyStack = [[NSStackView alloc] init];
  self.historyStack.orientation = NSUserInterfaceLayoutOrientationVertical;
  self.historyStack.alignment = NSLayoutAttributeLeading;
  self.historyStack.spacing = 1;
  self.historyStack.translatesAutoresizingMaskIntoConstraints = NO;
  FlippedView* historyDoc = [[FlippedView alloc] initWithFrame:NSMakeRect(0, 0, 212, 110)];
  [historyDoc addSubview:self.historyStack];
  [self.historyStack.topAnchor constraintEqualToAnchor:historyDoc.topAnchor].active = YES;
  [self.historyStack.leadingAnchor constraintEqualToAnchor:historyDoc.leadingAnchor].active = YES;
  [self.historyStack.widthAnchor constraintEqualToConstant:212].active = YES;
  historyScroll.documentView = historyDoc;
  [stack addArrangedSubview:historyScroll];

  NSBox* sepH = [NSBox new];
  sepH.title = @"";
  sepH.translatesAutoresizingMaskIntoConstraints = NO;
  [sepH.heightAnchor constraintEqualToConstant:1].active = YES;
  [sepH.widthAnchor constraintEqualToConstant:228].active = YES;
  [stack addArrangedSubview:sepH];

  [stack addArrangedSubview:[self label:L(@"FILTROS") size:10 mono:YES]];
  NSPopUpButton* filterPopup = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(0, 0, 220, 22)
                                                          pullsDown:NO];
  [filterPopup addItemsWithTitles:@[ @"Desenfoque", @"Enfocar", @"Ruido", @"Umbral", @"Niveles",
                                     @"Tono/saturación", @"Sepia", @"Pixelar" ]];
  filterPopup.target = self;
  filterPopup.action = @selector(filterKindChanged:);
  [filterPopup.widthAnchor constraintEqualToConstant:220].active = YES;
  self.filterPopup = filterPopup;
  [stack addArrangedSubview:filterPopup];

  NSStackView* faRow = [[NSStackView alloc] init];
  faRow.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  faRow.spacing = 6;
  self.filterALabel = [self label:L(@"Radio") size:11 mono:NO];
  [faRow addArrangedSubview:self.filterALabel];
  NSSlider* fa = [NSSlider sliderWithValue:3 minValue:1 maxValue:40 target:self
                                    action:@selector(filterAChanged:)];
  fa.accessibilityLabel = L(@"Radio");
  fa.translatesAutoresizingMaskIntoConstraints = NO;
  [fa.widthAnchor constraintEqualToConstant:100].active = YES;
  [faRow addArrangedSubview:fa];
  self.filterASlider = fa;
  [stack addArrangedSubview:faRow];

  NSStackView* fbRow = [[NSStackView alloc] init];
  fbRow.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  fbRow.spacing = 6;
  self.filterBLabel = [self label:L(@"Intensidad") size:11 mono:NO];
  [fbRow addArrangedSubview:self.filterBLabel];
  NSSlider* fb = [NSSlider sliderWithValue:0.8 minValue:0 maxValue:2 target:self
                                    action:@selector(filterBChanged:)];
  fb.accessibilityLabel = L(@"Intensidad");
  fb.translatesAutoresizingMaskIntoConstraints = NO;
  [fb.widthAnchor constraintEqualToConstant:100].active = YES;
  [fbRow addArrangedSubview:fb];
  self.filterBSlider = fb;
  [stack addArrangedSubview:fbRow];
  [stack addArrangedSubview:[self textButton:L(@"Aplicar filtro") action:@selector(applyFilterAction:)]];

  NSBox* sepFilter = [NSBox new];
  sepFilter.title = @"";
  sepFilter.translatesAutoresizingMaskIntoConstraints = NO;
  [sepFilter.heightAnchor constraintEqualToConstant:1].active = YES;
  [sepFilter.widthAnchor constraintEqualToConstant:228].active = YES;
  [stack addArrangedSubview:sepFilter];

  [stack addArrangedSubview:[self label:L(@"SELECCIÓN") size:10 mono:YES]];
  NSPopUpButton* modePopup = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(0, 0, 220, 22)
                                                       pullsDown:NO];
  [modePopup addItemsWithTitles:@[ @"Reemplazar", @"Añadir", @"Restar", @"Intersección" ]];
  modePopup.target = self;
  modePopup.action = @selector(selectModeChanged:);
  [modePopup.widthAnchor constraintEqualToConstant:220].active = YES;
  modePopup.accessibilityLabel = L(@"Modo de selección");
  self.selectModePopup = modePopup;
  [stack addArrangedSubview:modePopup];

  NSStackView* tolRow = [[NSStackView alloc] init];
  tolRow.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  tolRow.spacing = 6;
  [tolRow addArrangedSubview:[self label:L(@"Tolerancia") size:11 mono:NO]];
  NSSlider* tol = [NSSlider sliderWithValue:12 minValue:0 maxValue:100 target:self
                                     action:@selector(wandToleranceChanged:)];
  tol.continuous = YES;
  tol.accessibilityLabel = L(@"Tolerancia de la varita");
  tol.translatesAutoresizingMaskIntoConstraints = NO;
  [tol.widthAnchor constraintEqualToConstant:100].active = YES;
  [tolRow addArrangedSubview:tol];
  self.wandToleranceSlider = tol;
  [stack addArrangedSubview:tolRow];

  NSStackView* selRow1 = [[NSStackView alloc] init];
  selRow1.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  selRow1.spacing = 4;
  [selRow1 addArrangedSubview:[self textButton:L(@"Todo") action:@selector(selectAllAction:)]];
  [selRow1 addArrangedSubview:[self textButton:L(@"Nada") action:@selector(deselectAction:)]];
  [selRow1 addArrangedSubview:[self textButton:L(@"Invertir") action:@selector(invertSelectionAction:)]];
  [stack addArrangedSubview:selRow1];
  NSStackView* selRow2 = [[NSStackView alloc] init];
  selRow2.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  selRow2.spacing = 4;
  [selRow2 addArrangedSubview:[self textButton:L(@"Contraer") action:@selector(contractSelectionAction:)]];
  [selRow2 addArrangedSubview:[self textButton:L(@"Recortar") action:@selector(cropSelectionAction:)]];
  [stack addArrangedSubview:selRow2];

  NSStackView* selRow3 = [[NSStackView alloc] init];
  selRow3.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  selRow3.spacing = 4;
  [selRow3 addArrangedSubview:[self textButton:L(@"Transformar") action:@selector(transformAction:)]];
  [selRow3 addArrangedSubview:[self textButton:L(@"⇄") action:@selector(flipHAction:)]];
  [selRow3 addArrangedSubview:[self textButton:L(@"⇅") action:@selector(flipVAction:)]];
  [selRow3 addArrangedSubview:[self textButton:L(@"⟲") action:@selector(rotateLeftAction:)]];
  [selRow3 addArrangedSubview:[self textButton:L(@"⟳") action:@selector(rotateRightAction:)]];
  [stack addArrangedSubview:selRow3];
  NSStackView* selRow4 = [[NSStackView alloc] init];
  selRow4.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  selRow4.spacing = 4;
  [selRow4 addArrangedSubview:[self textButton:L(@"½") action:@selector(scaleHalfAction:)]];
  [selRow4 addArrangedSubview:[self textButton:L(@"2×") action:@selector(scaleDoubleAction:)]];
  [selRow4 addArrangedSubview:[self textButton:L(@"Aplicar") action:@selector(commitTransformAction:)]];
  [selRow4 addArrangedSubview:[self textButton:L(@"Cancelar") action:@selector(cancelTransformAction:)]];
  [stack addArrangedSubview:selRow4];
  self.quickMaskButton = [self checkbox:L(@"Máscara rápida")
                                action:@selector(quickMaskAction:)];
  [stack addArrangedSubview:self.quickMaskButton];

  NSBox* sepSel = [NSBox new];
  sepSel.title = @"";
  sepSel.translatesAutoresizingMaskIntoConstraints = NO;
  [sepSel.heightAnchor constraintEqualToConstant:1].active = YES;
  [sepSel.widthAnchor constraintEqualToConstant:228].active = YES;
  [stack addArrangedSubview:sepSel];

  [stack addArrangedSubview:[self label:L(@"CAPAS") size:10 mono:YES]];
  [stack addArrangedSubview:[self buildLayerPanel]];

  NSBox* sep3 = [NSBox new];
  sep3.title = @"";
  sep3.translatesAutoresizingMaskIntoConstraints = NO;
  [sep3.heightAnchor constraintEqualToConstant:1].active = YES;
  [sep3.widthAnchor constraintEqualToConstant:228].active = YES;
  [stack addArrangedSubview:sep3];
  [stack addArrangedSubview:[self label:L(@"NAVEGADOR") size:10 mono:YES]];
  self.navigator = [[NavigatorView alloc] initWithFrame:NSMakeRect(0, 0, 240, 170)];
  self.navigator.canvas = self.canvas;
  self.navigator.translatesAutoresizingMaskIntoConstraints = NO;
  [self.navigator.heightAnchor constraintEqualToConstant:170].active = YES;
  [stack addArrangedSubview:self.navigator];

  // El documento del scroll crece con el contenido; el propio stack no se comprime.
  [stack layoutSubtreeIfNeeded];
  CGFloat height = MAX(940, stack.fittingSize.height + 8);
  doc.frame = NSMakeRect(0, 0, 252, height);

  return container;
}

#pragma mark - Capas

- (NSView*)buildLayerPanel {
  NSStackView* panel = [[NSStackView alloc] init];
  panel.orientation = NSUserInterfaceLayoutOrientationVertical;
  panel.alignment = NSLayoutAttributeLeading;
  panel.spacing = 4;

  NSStackView* actions = [[NSStackView alloc] init];
  actions.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  actions.spacing = 4;
  NSButton* addButton = [self textButton:L(@"+") action:@selector(addLayer:)];
  addButton.accessibilityLabel = L(@"Nueva capa");
  addButton.toolTip = L(@"Nueva capa");
  [actions addArrangedSubview:addButton];
  NSButton* dupButton = [self textButton:L(@"⧉") action:@selector(duplicateLayer:)];
  dupButton.accessibilityLabel = L(@"Duplicar capa");
  dupButton.toolTip = L(@"Duplicar capa");
  [actions addArrangedSubview:dupButton];
  NSButton* delButton = [self textButton:L(@"−") action:@selector(deleteLayer:)];
  delButton.accessibilityLabel = L(@"Eliminar capa");
  delButton.toolTip = L(@"Eliminar capa");
  [actions addArrangedSubview:delButton];
  NSButton* upButton = [self textButton:L(@"↑") action:@selector(raiseLayer:)];
  upButton.accessibilityLabel = L(@"Subir capa");
  [actions addArrangedSubview:upButton];
  NSButton* downButton = [self textButton:L(@"↓") action:@selector(lowerLayer:)];
  downButton.accessibilityLabel = L(@"Bajar capa");
  [actions addArrangedSubview:downButton];
  [panel addArrangedSubview:actions];

  NSScrollView* scroll = [[NSScrollView alloc] init];
  scroll.hasVerticalScroller = YES;
  scroll.drawsBackground = NO;
  scroll.translatesAutoresizingMaskIntoConstraints = NO;
  [scroll.heightAnchor constraintEqualToConstant:150].active = YES;
  [scroll.widthAnchor constraintEqualToConstant:228].active = YES;

  NSView* doc = [[FlippedView alloc] initWithFrame:NSMakeRect(0, 0, 228, 150)];
  self.layerList = [[NSStackView alloc] init];
  self.layerList.orientation = NSUserInterfaceLayoutOrientationVertical;
  self.layerList.alignment = NSLayoutAttributeLeading;
  self.layerList.spacing = 2;
  self.layerList.edgeInsets = NSEdgeInsetsMake(2, 2, 2, 2);
  self.layerList.translatesAutoresizingMaskIntoConstraints = NO;
  [doc addSubview:self.layerList];
  [NSLayoutConstraint activateConstraints:@[
    [self.layerList.topAnchor constraintEqualToAnchor:doc.topAnchor],
    [self.layerList.leadingAnchor constraintEqualToAnchor:doc.leadingAnchor],
    [self.layerList.widthAnchor constraintEqualToConstant:222],
  ]];
  scroll.documentView = doc;
  [panel addArrangedSubview:scroll];
  [self reloadLayers];
  return panel;
}

- (void)retire:(NSArray<NSView*>*)views {
  [self clearKeyChain];
  [self.retired removeAllObjects];
  for (NSView* v in views) {
    [self.retired addObject:v];
    [v removeFromSuperview];
  }
}

- (void)reloadLayers {
  if (!self.layerList) return;
  [self retire:self.layerList.arrangedSubviews];
  int count = [self.canvas layerCount];
  int active = [self.canvas activeLayerIndex];
  for (int i = count - 1; i >= 0; --i) {
    NSStackView* row = [[NSStackView alloc] init];
    row.orientation = NSUserInterfaceLayoutOrientationVertical;
    row.alignment = NSLayoutAttributeLeading;
    row.spacing = 1;
    row.wantsLayer = YES;
    row.layer.cornerRadius = 4;
    row.layer.backgroundColor = (i == active ? [NSColor colorWithWhite:0.30 alpha:1.0]
                                             : [NSColor clearColor]).CGColor;
    row.edgeInsets = NSEdgeInsetsMake(2, 4, 2, 4);

    NSStackView* top = [[NSStackView alloc] init];
    top.orientation = NSUserInterfaceLayoutOrientationHorizontal;
    top.spacing = 4;
    top.alignment = NSLayoutAttributeCenterY;
    LayerGripView* grip = [[LayerGripView alloc] initWithFrame:NSMakeRect(0, 0, 12, 16)];
    grip.row = i;
    grip.translatesAutoresizingMaskIntoConstraints = NO;
    [grip.widthAnchor constraintEqualToConstant:12].active = YES;
    [grip.heightAnchor constraintEqualToConstant:16].active = YES;
    grip.toolTip = L(@"Arrastrar para reordenar");
    grip.accessibilityLabel = [NSString stringWithFormat:@"%@ %d", L(@"Reordenar capa"), (int)i + 1];
    __weak AppDelegate* weakRows = self;
    grip.onStep = ^(NSInteger row, int delta) {
      int to = (int)row + (delta > 0 ? 1 : -1);
      if ([weakRows.canvas moveLayerFrom:(int)row to:to]) [weakRows reloadLayers];
    };
    [top addArrangedSubview:grip];
    NSButton* eye = [self checkbox:@"" action:@selector(layerVisibility:)];
    eye.tag = i;
    eye.state = [self.canvas layerVisibleAtIndex:i] ? NSControlStateValueOn : NSControlStateValueOff;
    eye.accessibilityLabel = [NSString stringWithFormat:@"%@ %d", L(@"Visible"), (int)i + 1];
    [eye.widthAnchor constraintEqualToConstant:16].active = YES;
    [top addArrangedSubview:eye];

    NSTextField* name = [NSTextField textFieldWithString:[self.canvas layerNameAtIndex:i]];
    name.tag = i;
    name.bordered = NO;
    name.drawsBackground = NO;
    name.font = [NSFont systemFontOfSize:11];
    name.target = self;
    name.action = @selector(layerName:);
    name.accessibilityLabel = [NSString stringWithFormat:@"%@ %d", L(@"Nombre de capa"), (int)i + 1];
    [name.widthAnchor constraintGreaterThanOrEqualToConstant:130].active = YES;
    [top addArrangedSubview:name];
    NSButton* pick = [RingButton buttonWithTitle:@"⬚" target:self action:@selector(selectLayer:)];
    pick.tag = i;
    pick.bordered = NO;
    pick.toolTip = L(@"Seleccionar capa");
    pick.accessibilityLabel = L(@"Seleccionar capa");
    [top addArrangedSubview:pick];
    [row addArrangedSubview:top];

    NSStackView* bottom = [[NSStackView alloc] init];
    bottom.orientation = NSUserInterfaceLayoutOrientationHorizontal;
    bottom.spacing = 4;
    bottom.alignment = NSLayoutAttributeCenterY;

    NSPopUpButton* blend = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(0, 0, 86, 20) pullsDown:NO];
    [blend addItemsWithTitles:@[@"Normal", @"Multiplicar", @"Trama", @"Borrar", @"Gris"]];
    [blend selectItemAtIndex:[self.canvas layerBlendAtIndex:i]];
    blend.tag = i;
    blend.target = self;
    blend.action = @selector(layerBlend:);
    blend.controlSize = NSControlSizeMini;
    blend.accessibilityLabel = [NSString stringWithFormat:@"%@ %d", L(@"Modo de mezcla"), (int)i + 1];
    blend.font = [NSFont systemFontOfSize:10];
    [blend.widthAnchor constraintEqualToConstant:86].active = YES;
    [bottom addArrangedSubview:blend];

    NSSlider* opacity = [NSSlider sliderWithValue:[self.canvas layerOpacityAtIndex:i]
                                         minValue:0.05
                                         maxValue:1.0
                                           target:self
                                           action:@selector(layerOpacity:)];
    opacity.tag = i;
    opacity.controlSize = NSControlSizeMini;
    opacity.accessibilityLabel = [NSString stringWithFormat:@"%@ %d", L(@"Opacidad de capa"), (int)i + 1];
    [opacity.widthAnchor constraintEqualToConstant:62].active = YES;
    [bottom addArrangedSubview:opacity];

    NSButton* mask = [self checkbox:@"◐" action:@selector(layerMask:)];
    mask.tag = i;
    mask.state = [self.canvas layerHasMaskAtIndex:i] ? NSControlStateValueOn : NSControlStateValueOff;
    mask.accessibilityLabel = [NSString stringWithFormat:@"%@ %d", L(@"Máscara de capa"), (int)i + 1];
    mask.font = [NSFont systemFontOfSize:11];
    [bottom addArrangedSubview:mask];
    [row addArrangedSubview:bottom];
    [row.widthAnchor constraintEqualToConstant:214].active = YES;

    [self.layerList addArrangedSubview:row];
  }
  [self scheduleKeyLoop];
}

- (void)layerVisibility:(NSButton*)sender {
  [self.canvas setLayerVisible:sender.state == NSControlStateValueOn atIndex:(int)sender.tag];
  [self reloadLayers];
}

- (void)layerName:(NSTextField*)sender {
  [self.canvas renameLayerAtIndex:(int)sender.tag to:sender.stringValue];
  [self reloadLayers];
}

- (void)layerBlend:(NSPopUpButton*)sender {
  [self.canvas setLayerBlend:(int)sender.indexOfSelectedItem atIndex:(int)sender.tag];
}

- (void)layerMask:(NSButton*)sender {
  [self.canvas toggleLayerMaskAtIndex:(int)sender.tag];
  [self reloadLayers];
}

- (void)layerOpacity:(NSSlider*)sender {
  [self.canvas setLayerOpacity:sender.doubleValue atIndex:(int)sender.tag];
}

- (void)selectLayer:(NSButton*)sender {
  [self.canvas selectLayer:(int)sender.tag];
  [self reloadLayers];
}

- (void)toggleActiveLayerMask:(id)sender {
  (void)sender;
  [self.canvas toggleLayerMaskAtIndex:[self.canvas activeLayerIndex]];
  [self reloadLayers];
}

- (void)setActiveBlend:(NSMenuItem*)sender {
  [self.canvas setLayerBlend:(int)sender.tag atIndex:[self.canvas activeLayerIndex]];
  [self reloadLayers];
}

- (void)addLayer:(id)sender { (void)sender; [self.canvas addLayer]; [self reloadLayers]; }
- (void)duplicateLayer:(id)sender { (void)sender; [self.canvas duplicateActiveLayer]; [self reloadLayers]; }
- (void)deleteLayer:(id)sender { (void)sender; [self.canvas deleteActiveLayer]; [self reloadLayers]; }
- (void)raiseLayer:(id)sender { (void)sender; [self.canvas moveActiveLayerBy:1]; [self reloadLayers]; }
- (void)lowerLayer:(id)sender { (void)sender; [self.canvas moveActiveLayerBy:-1]; [self reloadLayers]; }

#pragma mark - Menú

- (void)buildMenu {
  NSMenu* main = [NSMenu new];

  NSString* appName = NSProcessInfo.processInfo.processName;
  NSMenuItem* appItem = [[NSMenuItem alloc] initWithTitle:appName action:nil keyEquivalent:@""];
  [main addItem:appItem];
  NSMenu* appMenu = [NSMenu new];
  [appMenu addItemWithTitle:L(@"Acerca de") action:@selector(orderFrontStandardAboutPanel:) keyEquivalent:@""];
  [appMenu addItem:[NSMenuItem separatorItem]];
  [appMenu insertItemWithTitle:L(@"Preferencias…") action:@selector(showPreferences:)
                keyEquivalent:@"," atIndex:1];
  [appMenu addItem:[NSMenuItem separatorItem]];
  [appMenu addItemWithTitle:L(@"Salir") action:@selector(quitApp:) keyEquivalent:@"q"];
  appItem.submenu = appMenu;

  NSMenuItem* fileItem = [[NSMenuItem alloc] initWithTitle:L(@"Archivo") action:nil keyEquivalent:@""];
  [main addItem:fileItem];
  NSMenu* fileMenu = [NSMenu new];
  [fileMenu addItemWithTitle:L(@"Nuevo lienzo…") action:@selector(newCanvas:) keyEquivalent:@"n"];
  fileMenu.itemArray.lastObject.keyEquivalentModifierMask = NSEventModifierFlagCommand | NSEventModifierFlagShift;
  [fileMenu addItem:[NSMenuItem separatorItem]];
  [fileMenu addItemWithTitle:L(@"Abrir .crea…") action:@selector(openDocument:) keyEquivalent:@"o"];
  [fileMenu addItemWithTitle:L(@"Guardar .crea…") action:@selector(saveDocument:) keyEquivalent:@"s"];
  [fileMenu addItemWithTitle:L(@"Exportar PNG…") action:@selector(exportPNG:) keyEquivalent:@"e"];
  fileMenu.itemArray.lastObject.keyEquivalentModifierMask = NSEventModifierFlagCommand | NSEventModifierFlagShift;
  fileItem.submenu = fileMenu;

  NSMenuItem* editItem = [[NSMenuItem alloc] initWithTitle:L(@"Edición") action:nil keyEquivalent:@""];
  [main addItem:editItem];
  NSMenu* editMenu = [NSMenu new];
  [editMenu addItemWithTitle:L(@"Deshacer") action:@selector(undo:) keyEquivalent:@"z"];
  NSMenuItem* redo = [editMenu addItemWithTitle:L(@"Rehacer") action:@selector(redo:) keyEquivalent:@"z"];
  redo.keyEquivalentModifierMask = NSEventModifierFlagCommand | NSEventModifierFlagShift;
  [editMenu addItem:[NSMenuItem separatorItem]];
  [editMenu addItemWithTitle:L(@"Limpiar lienzo") action:@selector(clearCanvas:) keyEquivalent:@""];
  editItem.submenu = editMenu;

  NSMenuItem* layerItem = [[NSMenuItem alloc] initWithTitle:L(@"Capa") action:nil keyEquivalent:@""];
  [main addItem:layerItem];
  NSMenu* layerMenu = [NSMenu new];
  [layerMenu addItemWithTitle:L(@"Nueva capa") action:@selector(addLayer:) keyEquivalent:@"N"];
  layerMenu.itemArray.lastObject.keyEquivalentModifierMask =
      NSEventModifierFlagCommand | NSEventModifierFlagShift;
  [layerMenu addItemWithTitle:L(@"Duplicar capa") action:@selector(duplicateLayer:) keyEquivalent:@"D"];
  layerMenu.itemArray.lastObject.keyEquivalentModifierMask =
      NSEventModifierFlagCommand | NSEventModifierFlagShift;
  [layerMenu addItemWithTitle:L(@"Borrar capa") action:@selector(deleteLayer:) keyEquivalent:@""];
  [layerMenu addItem:[NSMenuItem separatorItem]];
  [layerMenu addItemWithTitle:L(@"Subir capa") action:@selector(raiseLayer:) keyEquivalent:@""];
  [layerMenu addItemWithTitle:L(@"Bajar capa") action:@selector(lowerLayer:) keyEquivalent:@""];
  [layerMenu addItem:[NSMenuItem separatorItem]];
  [layerMenu addItemWithTitle:L(@"Máscara de capa") action:@selector(toggleActiveLayerMask:) keyEquivalent:@""];

  NSMenu* blendMenu = [NSMenu new];
  NSArray* blendNames = @[@"Normal", @"Multiplicar", @"Trama", @"Borrar", @"Escala de grises"];
  for (NSUInteger i = 0; i < blendNames.count; ++i) {
    NSMenuItem* item = [blendMenu addItemWithTitle:L(blendNames[i])
                                           action:@selector(setActiveBlend:)
                                    keyEquivalent:@""];
    item.tag = (NSInteger)i;
  }
  NSMenuItem* blendItem = [layerMenu addItemWithTitle:L(@"Modo de mezcla")
                                               action:nil
                                        keyEquivalent:@""];
  blendItem.submenu = blendMenu;
  layerItem.submenu = layerMenu;

  NSMenuItem* viewItem = [[NSMenuItem alloc] initWithTitle:L(@"Ver") action:nil keyEquivalent:@""];
  [main addItem:viewItem];
  NSMenu* viewMenu = [NSMenu new];
  [viewMenu addItemWithTitle:L(@"Ajustar a ventana") action:@selector(fitToWindow:) keyEquivalent:@"0"];
  [viewMenu addItemWithTitle:L(@"Tamaño real") action:@selector(actualSize:) keyEquivalent:@"1"];
  [viewMenu addItem:[NSMenuItem separatorItem]];
  [viewMenu addItemWithTitle:L(@"Acercar") action:@selector(zoomIn:) keyEquivalent:@"="];
  [viewMenu addItemWithTitle:L(@"Alejar") action:@selector(zoomOut:) keyEquivalent:@"-"];
  [viewMenu addItem:[NSMenuItem separatorItem]];
  [viewMenu addItemWithTitle:L(@"Rotar +15°") action:@selector(rotateCW:) keyEquivalent:@"."];
  [viewMenu addItemWithTitle:L(@"Rotar −15°") action:@selector(rotateCCW:) keyEquivalent:@","];
  [viewMenu addItemWithTitle:L(@"Restablecer rotación") action:@selector(resetRotation:) keyEquivalent:@""];
  [viewMenu addItem:[NSMenuItem separatorItem]];
  NSMenu* guideMenu = [NSMenu new];
  NSArray* guideNames = @[ @"Ninguna", @"Simetría vertical", @"Simetría horizontal",
                           @"Perspectiva" ];
  for (NSUInteger i = 0; i < guideNames.count; ++i) {
    NSMenuItem* item = [guideMenu addItemWithTitle:L(guideNames[i])
                                            action:@selector(guideSelected:)
                                     keyEquivalent:@""];
    item.tag = (NSInteger)i;
  }
  NSMenuItem* guideRoot = [viewMenu addItemWithTitle:L(@"Reglas") action:nil keyEquivalent:@""];
  guideRoot.submenu = guideMenu;
  viewItem.submenu = viewMenu;

  NSMenuItem* toolItem = [[NSMenuItem alloc] initWithTitle:L(@"Herramientas") action:nil keyEquivalent:@""];
  [main addItem:toolItem];
  NSMenu* toolMenu = [NSMenu new];
  NSArray* names = @[ @"Pincel", @"Lápiz", @"Borrador", @"Relleno", @"Línea", @"Rectángulo",
                      @"Elipse", @"Cuentagotas", @"Mano", @"Marco", @"Lazo", @"Varita",
                      @"Transformar" ];
  for (NSUInteger i = 0; i < names.count; ++i) {
    NSMenuItem* item = [toolMenu addItemWithTitle:L(names[i]) action:@selector(toolSelected:) keyEquivalent:@""];
    item.tag = (NSInteger)i;
  }
  [toolMenu addItem:[NSMenuItem separatorItem]];
  [toolMenu addItemWithTitle:L(@"Configurar barra…")
                      action:@selector(configureToolbar:)
               keyEquivalent:@""];
  toolItem.submenu = toolMenu;

  NSMenuItem* selectItem = [[NSMenuItem alloc] initWithTitle:L(@"Selección") action:nil keyEquivalent:@""];
  [main addItem:selectItem];
  NSMenu* selectMenu = [NSMenu new];
  [selectMenu addItemWithTitle:L(@"Seleccionar todo") action:@selector(selectAllAction:) keyEquivalent:@"a"];
  [selectMenu addItemWithTitle:L(@"Deseleccionar") action:@selector(deselectAction:) keyEquivalent:@"d"];
  [selectMenu addItemWithTitle:L(@"Invertir selección") action:@selector(invertSelectionAction:) keyEquivalent:@"i"];
  selectMenu.itemArray.lastObject.keyEquivalentModifierMask =
      NSEventModifierFlagCommand | NSEventModifierFlagShift;
  [selectMenu addItemWithTitle:L(@"Contraer") action:@selector(contractSelectionAction:) keyEquivalent:@""];
  [selectMenu addItem:[NSMenuItem separatorItem]];
  [selectMenu addItemWithTitle:L(@"Recortar a la selección") action:@selector(cropSelectionAction:) keyEquivalent:@"k"];
  [selectMenu addItemWithTitle:L(@"Transformar") action:@selector(transformAction:) keyEquivalent:@""];
  [selectMenu addItem:[NSMenuItem separatorItem]];
  [selectMenu addItemWithTitle:L(@"Máscara rápida") action:@selector(quickMaskMenu:) keyEquivalent:@"m"];
  selectMenu.itemArray.lastObject.keyEquivalentModifierMask =
      NSEventModifierFlagCommand | NSEventModifierFlagShift;
  selectItem.submenu = selectMenu;

  NSMenuItem* filterItem = [[NSMenuItem alloc] initWithTitle:L(@"Filtro") action:nil keyEquivalent:@""];
  [main addItem:filterItem];
  NSMenu* filterMenu = [NSMenu new];
  NSArray* filterNames = @[ @"Desenfoque", @"Enfocar", @"Ruido", @"Umbral", @"Niveles",
                            @"Tono/saturación", @"Sepia", @"Pixelar" ];
  for (NSUInteger i = 0; i < filterNames.count; ++i) {
    NSMenuItem* item = [filterMenu addItemWithTitle:L(filterNames[i])
                                            action:@selector(filterMenuAction:)
                                     keyEquivalent:@""];
    item.tag = (NSInteger)i;
  }
  filterItem.submenu = filterMenu;

  NSMenuItem* helpItem = [[NSMenuItem alloc] initWithTitle:L(@"Ayuda") action:nil keyEquivalent:@""];
  [main addItem:helpItem];
  NSMenu* helpMenu = [NSMenu new];
  [helpMenu addItemWithTitle:L(@"Atajos y gestos") action:@selector(showHelp:) keyEquivalent:@"?"];
  helpMenu.itemArray.lastObject.keyEquivalentModifierMask = NSEventModifierFlagCommand;
  helpItem.submenu = helpMenu;

  NSApp.mainMenu = main;
}

#pragma mark - Acciones

- (void)toolSelected:(NSButton*)sender { self.canvas.tool = (CanvasTool)sender.tag; }

- (void)quitApp:(id)sender {
  (void)sender;
  for (NSWindow* sheet in @[ self.toolSheet ?: NSNull.null, self.sizeSheet ?: NSNull.null,
                             self.prefsSheet ?: NSNull.null ]) {
    if ([sheet isKindOfClass:NSWindow.class] && sheet.sheetParent)
      [self.window endSheet:(NSWindow*)sheet];
  }
  self.toolSheet = nil;
  self.sizeSheet = nil;
  self.prefsSheet = nil;
  dispatch_async(dispatch_get_main_queue(), ^{
    [NSApp terminate:nil];
  });
}

- (NSArray<NSString*>*)toolNamesForTags {
  return @[ @"Pincel", @"Lápiz", @"Borrador", @"Relleno", @"Línea", @"Rectángulo", @"Elipse",
            @"Cuentagotas", @"Mano", @"Marco", @"Lazo", @"Varita", @"Transformar" ];
}

- (void)applyToolVisibility {
  NSArray* hidden = [NSUserDefaults.standardUserDefaults arrayForKey:@"hiddenTools"];
  for (NSButton* b in self.toolButtons)
    b.hidden = [hidden containsObject:[NSString stringWithFormat:@"%ld", (long)b.tag]];
  if (!hidden.count) for (NSButton* b in self.toolButtons) b.hidden = NO;
}

- (void)toolVisibilityToggled:(NSButton*)sender {
  if (sender.state == NSControlStateValueOn) sender.title = L(@"Visible");
  else sender.title = L(@"Oculto");
  NSMutableArray* hidden = [NSMutableArray array];
  for (NSButton* b in self.toolButtons)
    if (b.hidden) [hidden addObject:[NSString stringWithFormat:@"%ld", (long)b.tag]];
  [NSUserDefaults.standardUserDefaults setObject:hidden forKey:@"hiddenTools"];
}

- (void)toolSwitchChanged:(NSButton*)sender {
  BOOL visible = sender.state == NSControlStateValueOn;
  // La barra y la hoja comparten tags: el botón de la barra con ese tag.
  for (NSButton* b in self.toolButtons) if (b.tag == sender.tag) b.hidden = !visible;
  NSMutableArray* hidden = [NSMutableArray array];
  for (NSButton* b in self.toolButtons)
    if (b.hidden) [hidden addObject:[NSString stringWithFormat:@"%ld", (long)b.tag]];
  [NSUserDefaults.standardUserDefaults setObject:hidden forKey:@"hiddenTools"];
}

- (void)showAllTools:(id)sender {
  (void)sender;
  for (NSButton* b in self.toolButtons) b.hidden = NO;
  [NSUserDefaults.standardUserDefaults removeObjectForKey:@"hiddenTools"];
  for (NSButton* b in self.toolSheet.contentView.subviews) {
    if ([b isKindOfClass:NSButton.class] &&
        [b.accessibilityLabel hasPrefix:L(@"Mostrar")])
      b.state = NSControlStateValueOn;
    if ([b isKindOfClass:NSButton.class] && b.tag >= 0) b.state = NSControlStateValueOn;
  }
}

- (void)configureToolbar:(id)sender {
  (void)sender;
  NSArray<NSString*>* names = [self toolNamesForTags];
  CGFloat sheetHeight = 60 + 30 * names.count + 54;
  NSWindow* w = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, 320, sheetHeight)
                                            styleMask:NSWindowStyleMaskTitled
                                              backing:NSBackingStoreBuffered
                                                defer:NO];
  w.title = L(@"Barra de herramientas");
  w.appearance = [NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];
  NSView* content = w.contentView;
  content.wantsLayer = YES;
  content.layer.backgroundColor = [NSColor colorWithWhite:0.14 alpha:1.0].CGColor;

  NSTextField* note = [NSTextField labelWithString:L(@"Marca las que quieras en el raíl.")];
  note.font = [NSFont systemFontOfSize:10];
  note.textColor = NSColor.secondaryLabelColor;
  note.frame = NSMakeRect(16, sheetHeight - 30, 288, 22);
  note.lineBreakMode = NSLineBreakByTruncatingTail;
  [content addSubview:note];

  for (NSUInteger i = 0; i < names.count; ++i) {
    CGFloat y = sheetHeight - 58 - 30 * i;
    NSButton* b = [self checkbox:L(names[i]) action:@selector(toolSwitchChanged:)];
    b.tag = (NSInteger)i;
    b.frame = NSMakeRect(16, y, 200, 22);
    BOOL visible = YES;
    for (NSButton* railButton in self.toolButtons) if (railButton.tag == (NSInteger)i)
      visible = !railButton.hidden;
    b.state = visible ? NSControlStateValueOn : NSControlStateValueOff;
    b.accessibilityLabel = [NSString stringWithFormat:@"%@ %@", L(@"Mostrar"), L(names[i])];
    [content addSubview:b];
  }

  NSButton* all = [RingButton buttonWithTitle:L(@"Mostrar todas") target:self
                                     action:@selector(showAllTools:)];
  all.frame = NSMakeRect(16, 16, 130, 26);
  all.bezelStyle = NSBezelStyleRounded;
  all.controlSize = NSControlSizeSmall;
  all.accessibilityLabel = L(@"Mostrar todas");
  [content addSubview:all];
  NSButton* close = [RingButton buttonWithTitle:L(@"Cerrar") target:self
                                       action:@selector(closeToolSheet:)];
  close.frame = NSMakeRect(226, 16, 78, 26);
  close.bezelStyle = NSBezelStyleRounded;
  close.controlSize = NSControlSizeSmall;
  close.keyEquivalent = @"\r";
  [content addSubview:close];

  self.toolSheet = w;
  [self.window beginSheet:w completionHandler:nil];
}

- (void)closeToolSheet:(id)sender {
  (void)sender;
  if (self.toolSheet) [self.window endSheet:self.toolSheet];
  self.toolSheet = nil;
}

- (void)filterKindChanged:(NSPopUpButton*)sender {
  [self syncFilterControls];
}

- (void)filterAChanged:(NSSlider*)sender { (void)sender; }
- (void)filterBChanged:(NSSlider*)sender { (void)sender; }

- (void)syncFilterControls {
  int kind = (int)self.filterPopup.indexOfSelectedItem;
  if (kind == self.lastFilterKind) return;
  self.lastFilterKind = kind;
  struct Range { float av, alo, ahi, bv, blo, bhi; const char* at; const char* bt; };
  static const Range ranges[] = {
      {3, 1, 40, 0.8f, 0, 2, "Radio", "Intensidad"},
      {2, 1, 6, 0.8f, 0, 2, "Radio", "Intensidad"},
      {20, 0, 80, 0, 0, 1, "Cantidad", ""},
      {128, 1, 254, 0, 0, 1, "Nivel", ""},
      {0, 0, 128, 255, 129, 255, "Negro", "Blanco"},
      {0, -180, 180, 0, -1, 1, "Tono", "Saturación"},
      {0, 0, 1, 1, 0, 1, "", "Mezcla"},
      {8, 1, 64, 0, 0, 1, "Bloque", ""},
  };
  const Range& r = ranges[std::min(7, std::max(0, kind))];
  self.filterASlider.minValue = r.alo;
  self.filterASlider.maxValue = r.ahi;
  self.filterASlider.doubleValue = r.av;
  self.filterASlider.enabled = r.at[0] != '\0';
  self.filterALabel.stringValue = r.at[0] ? [NSString stringWithUTF8String:r.at] : @"";
  self.filterBSlider.minValue = r.blo;
  self.filterBSlider.maxValue = r.bhi;
  self.filterBSlider.doubleValue = r.bv;
  self.filterBSlider.enabled = r.bt[0] != '\0';
  self.filterBLabel.stringValue = r.bt[0] ? [NSString stringWithUTF8String:r.bt] : @"";
}

- (void)applyFilterAction:(id)sender {
  int kind = (int)self.filterPopup.indexOfSelectedItem;
  double a = self.filterASlider.doubleValue;
  double b = self.filterBSlider.doubleValue;
  double c = 1.0;
  if (kind == 4) {           // niveles: gamma fija al medio
    double black = a, white = std::max(b, black + 1);
    a = black;
    b = white;
  }
  if (kind == 5) c = 1.0;    // tono/saturación: luminosidad sin tocar
  [self.canvas applyFilter:kind a:a b:b c:c];
  self.status.stringValue = [NSString stringWithFormat:@"filtro: %@", self.filterPopup.titleOfSelectedItem];
}

- (void)selectModeChanged:(NSPopUpButton*)sender {
  self.canvas.selectMode = (int)sender.selectedTag;
  [self syncSelectionControls];
}

- (void)wandToleranceChanged:(NSSlider*)sender {
  self.canvas.wandTolerance = sender.doubleValue / 100.0;
}

- (void)selectAllAction:(id)sender { [self.canvas selectAll]; }
- (void)deselectAction:(id)sender { [self.canvas deselect]; }
- (void)invertSelectionAction:(id)sender { [self.canvas invertSelection]; }
- (void)contractSelectionAction:(id)sender { [self.canvas contractSelection]; }

- (void)reloadHistory {
  CFTimeInterval t0 = CACurrentMediaTime();
  if (getenv("CSP_KEYTRACE")) fprintf(stderr, "reloadHistory\n");
  [self retire:self.historyStack.arrangedSubviews];
  NSInteger total = [self.canvas historyCount];
  NSInteger redo = [self.canvas redoCount];
  NSInteger from = MAX(0, total - 40);
  for (NSInteger i = redo - 1; i >= 0 && i >= redo - 20; --i) {
    NSString* title = [NSString stringWithFormat:@"+ %ld  %@", (long)(total + redo - i),
                                                 [self.canvas redoTitleAtIndex:i]];
    NSButton* b = [self textButton:title action:@selector(jumpHistory:)];
    b.tag = total;
    b.font = [NSFont systemFontOfSize:10];
    b.alignment = NSTextAlignmentLeft;
    b.contentTintColor = [NSColor tertiaryLabelColor];
    [b.widthAnchor constraintEqualToConstant:210].active = YES;
    [self.historyStack addArrangedSubview:b];
  }
  for (NSInteger i = total - 1; i >= from; --i) {
    NSString* title = [NSString stringWithFormat:@"%ld  %@", (long)i + 1,
                                                 [self.canvas historyTitleAtIndex:i]];
    NSButton* b = [self textButton:title action:@selector(jumpHistory:)];
    b.tag = i + 1;
    b.font = [NSFont systemFontOfSize:10];
    b.alignment = NSTextAlignmentLeft;
    [b.widthAnchor constraintEqualToConstant:210].active = YES;
    [self.historyStack addArrangedSubview:b];
  }
  NSButton* start = [self textButton:L(@"· inicio") action:@selector(jumpHistory:)];
  start.tag = 0;
  start.font = [NSFont systemFontOfSize:10];
  [self.historyStack addArrangedSubview:start];
  [self.historyStack.superview layoutSubtreeIfNeeded];
  [self.historyStack.enclosingScrollView.contentView
      scrollToPoint:NSMakePoint(0, 0)];
  [self.historyStack.enclosingScrollView reflectScrolledClipView:
      self.historyStack.enclosingScrollView.contentView];
  if (getenv("CSP_KEYTRACE"))
    fprintf(stderr, "historial: %.1f ms\n", (CACurrentMediaTime() - t0) * 1000);
  [self scheduleKeyLoop];
}

- (void)jumpHistory:(NSButton*)sender {
  [self.canvas jumpToHistory:sender.tag];
  [self reloadHistory];
  [self reloadLayers];
}

- (void)fillReferenceChanged:(NSButton*)sender {
  self.canvas.fillReference = sender.state == NSControlStateValueOn;
}

- (void)guideSelected:(NSMenuItem*)sender {
  self.canvas.guideMode = (GuideMode)sender.tag;
  self.status.stringValue = sender.title;
}

- (void)quickMaskAction:(NSButton*)sender {
  [self.canvas toggleQuickMask];
  sender.state = self.canvas.quickMask ? NSControlStateValueOn : NSControlStateValueOff;
  self.status.stringValue = self.canvas.quickMask ? @"Máscara rápida: blanco añade, negro quita"
                                                  : @"Máscara aplicada";
}

- (void)filterMenuAction:(NSMenuItem*)sender {
  [self.filterPopup selectItemAtIndex:sender.tag];
  self.lastFilterKind = -1;
  [self syncFilterControls];
  [self applyFilterAction:sender];
}

- (void)applyTheme:(NSString*)theme {
  NSString* name = [theme isEqualToString:@"light"] ? @"NSAppearanceNameAqua"
                 : [theme isEqualToString:@"dark"] ? @"NSAppearanceNameDarkAqua"
                                                   : nil;
  self.window.appearance = name ? [NSAppearance appearanceNamed:name] : nil;
  [self.canvas setNeedsDisplay:YES];
}

- (void)prefsLanguageChanged:(NSPopUpButton*)sender {
  NSString* code = sender.selectedTag == 1 ? @"en" : @"es";
  [NSUserDefaults.standardUserDefaults setObject:code forKey:@"language"];
  LSetLanguage(code);
  [self buildMenu];
  [self rebuildInspector];
  [self syncControls];
}

- (void)prefsThemeChanged:(NSPopUpButton*)sender {
  NSString* theme = sender.selectedTag == 1 ? @"light" : sender.selectedTag == 2 ? @"dark" : @"system";
  [NSUserDefaults.standardUserDefaults setObject:theme forKey:@"theme"];
  [self applyTheme:theme];
}

// Recorre el árbol en orden de lectura y encadena el foco para que Tab nunca se
// atasque en un campo; las etiquetas y los separadores quedan fuera.
- (void)collectFocusable:(NSView*)view into:(NSMutableArray<NSView*>*)out {
  for (NSView* sub in view.subviews) {
    if (sub.hidden) continue;
    BOOL focusable = sub.acceptsFirstResponder;
    if ([sub isKindOfClass:NSTextField.class] && ![((NSTextField*)sub) isEditable])
      focusable = NO;
    if ([sub isKindOfClass:NSScroller.class] || [sub isKindOfClass:NSBox.class])
      focusable = NO;
    if (focusable) [out addObject:sub];
    [self collectFocusable:sub into:out];
  }
}

// La cadena de AppKit usa punteros assign: se suelta antes de destruir vistas.
- (void)clearKeyChain {
  for (NSView* v in self.keyChain) v.nextKeyView = nil;
  [self.keyChain removeAllObjects];
}

- (void)buildKeyLoop {
  CFTimeInterval t0 = CACurrentMediaTime();
  NSMutableArray<NSView*>* views = [NSMutableArray array];
  [self collectFocusable:self.window.contentView into:views];
  if (views.count < 2) return;
  self.keyChain = views;
  for (NSUInteger i = 0; i < views.count; ++i)
    views[i].nextKeyView = views[(i + 1) % views.count];
  if (getenv("CSP_KEYTRACE"))
    fprintf(stderr, "loop: %zu vistas %.1f ms\n", views.count,
            (CACurrentMediaTime() - t0) * 1000);
}

// reunir el recálculo fuera del evento que reconstruyó la interfaz
- (void)scheduleKeyLoop {
  if (self.keyLoopScheduled) return;
  self.keyLoopScheduled = YES;
  __weak AppDelegate* weakSelf = self;
  dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 60 * NSEC_PER_MSEC),
                 dispatch_get_main_queue(), ^{
                   weakSelf.keyLoopScheduled = NO;
                   [weakSelf buildKeyLoop];
                 });
}

- (void)rebuildInspector {
  if (!self.inspectorView.superview) return;
  [self clearKeyChain];
  NSView* fresh = [self buildInspector];
  NSStackView* columns = (NSStackView*)self.inspectorView.superview;
  [self.inspectorView removeFromSuperview];
  [columns addArrangedSubview:fresh];
  self.inspectorView = fresh;
  [self scheduleKeyLoop];
  [self reloadHistory];
  [self reloadPresets];
  [self reloadLayers];
}

- (void)showPreferences:(id)sender {
  NSWindow* w = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, 520, 420)
                                            styleMask:NSWindowStyleMaskTitled |
                                                      NSWindowStyleMaskClosable
                                              backing:NSBackingStoreBuffered
                                                defer:NO];
  w.title = L(@"Preferencias…");
  w.appearance = [NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];
  NSView* content = w.contentView;
  content.wantsLayer = YES;
  content.layer.backgroundColor = [NSColor colorWithWhite:0.14 alpha:1.0].CGColor;

  NSSegmentedControl* tabs =
      [NSSegmentedControl segmentedControlWithLabels:@[ L(@"General"), L(@"Atajos") ]
                                        trackingMode:NSSegmentSwitchTrackingSelectOne
                                              target:self
                                              action:@selector(prefsTabChanged:)];
  tabs.frame = NSMakeRect(16, 378, 220, 26);
  tabs.selectedSegment = 0;
  tabs.accessibilityLabel = L(@"Sección");
  [content addSubview:tabs];

  NSView* body = [[NSView alloc] initWithFrame:NSMakeRect(12, 12, 496, 356)];
  body.wantsLayer = YES;
  body.layer.backgroundColor = [NSColor colorWithWhite:0.18 alpha:1.0].CGColor;
  body.layer.cornerRadius = 6;
  [content addSubview:body];

  NSView* gv = [[NSView alloc] initWithFrame:body.bounds];
  [body addSubview:gv];
  NSTextField* langLabel = [NSTextField labelWithString:L(@"Idioma")];
  langLabel.frame = NSMakeRect(16, 260, 120, 20);
  [gv addSubview:langLabel];
  NSPopUpButton* lang = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(150, 256, 200, 26)];
  [lang addItemsWithTitles:@[ @"Español", @"English" ]];
  NSString* current = [NSUserDefaults.standardUserDefaults stringForKey:@"language"] ?: @"es";
  [lang selectItemWithTag:[current isEqualToString:@"en"] ? 1 : 0];
  lang.accessibilityLabel = L(@"Idioma");
  lang.target = self;
  lang.action = @selector(prefsLanguageChanged:);
  [gv addSubview:lang];

  NSTextField* themeLabel = [NSTextField labelWithString:L(@"Tema")];
  themeLabel.frame = NSMakeRect(16, 216, 120, 20);
  [gv addSubview:themeLabel];
  NSPopUpButton* theme = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(150, 212, 200, 26)];
  [theme addItemsWithTitles:@[ L(@"Sistema"), L(@"Claro"), L(@"Oscuro") ]];
  NSString* currentTheme = [NSUserDefaults.standardUserDefaults stringForKey:@"theme"] ?: @"system";
  [theme selectItemWithTag:[currentTheme isEqualToString:@"light"] ? 1
                          : [currentTheme isEqualToString:@"dark"] ? 2
                                                                  : 0];
  theme.accessibilityLabel = L(@"Tema");
  theme.target = self;
  theme.action = @selector(prefsThemeChanged:);
  [gv addSubview:theme];

  NSTextField* note = [NSTextField labelWithString:
      L(@"El tema oscuro se aplica al lienzo; el cromo queda oscuro para no deslumbrar.")];
  note.font = [NSFont systemFontOfSize:10];
  note.textColor = NSColor.secondaryLabelColor;
  note.frame = NSMakeRect(16, 174, 430, 30);
  note.lineBreakMode = NSLineBreakByWordWrapping;
  note.maximumNumberOfLines = 2;
  [gv addSubview:note];

  NSView* kv = [[NSView alloc] initWithFrame:body.bounds];
  kv.hidden = YES;
  [body addSubview:kv];
  NSScrollView* scroll = [[NSScrollView alloc] initWithFrame:NSMakeRect(12, 48, 470, 288)];
  scroll.hasVerticalScroller = YES;
  scroll.drawsBackground = NO;
  NSStackView* rows = [[NSStackView alloc] init];
  rows.orientation = NSUserInterfaceLayoutOrientationVertical;
  rows.alignment = NSLayoutAttributeLeading;
  rows.spacing = 2;
  rows.translatesAutoresizingMaskIntoConstraints = NO;
  NSArray<NSString*>* actions = KMActionList();
  for (NSUInteger i = 0; i < actions.count; ++i) {
    NSStackView* row = [[NSStackView alloc] init];
    row.orientation = NSUserInterfaceLayoutOrientationHorizontal;
    row.spacing = 8;
    NSTextField* name = [NSTextField labelWithString:KMNameForAction(actions[i])];
    name.font = [NSFont systemFontOfSize:11];
    [name.widthAnchor constraintEqualToConstant:240].active = YES;
    NSTextField* field = [[NSTextField alloc] initWithFrame:NSMakeRect(0, 0, 46, 22)];
    field.stringValue = KMKeyForAction(actions[i]);
    field.alignment = NSTextAlignmentCenter;
    field.tag = (NSInteger)i;
    field.accessibilityLabel = [NSString stringWithFormat:@"%@ (%@)", L(@"Atajo"),
                                                           KMNameForAction(actions[i])];
    field.target = self;
    field.action = @selector(shortcutChanged:);
    [field.widthAnchor constraintEqualToConstant:46].active = YES;
    [row addArrangedSubview:name];
    [row addArrangedSubview:field];
    [rows addArrangedSubview:row];
  }
  [rows.widthAnchor constraintEqualToConstant:430].active = YES;
  FlippedView* doc = [[FlippedView alloc] initWithFrame:NSMakeRect(0, 0, 430, 700)];
  [doc addSubview:rows];
  [rows.topAnchor constraintEqualToAnchor:doc.topAnchor].active = YES;
  [rows.leadingAnchor constraintEqualToAnchor:doc.leadingAnchor].active = YES;
  scroll.documentView = doc;
  [kv addSubview:scroll];

  NSButton* reset = [RingButton buttonWithTitle:L(@"Restablecer atajos")
                                       target:self
                                       action:@selector(resetShortcuts:)];
  reset.bezelStyle = NSBezelStyleRounded;
  reset.frame = NSMakeRect(12, 12, 180, 26);
  reset.accessibilityLabel = L(@"Restablecer atajos");
  [kv addSubview:reset];

  NSButton* closePrefs = [RingButton buttonWithTitle:L(@"Cerrar") target:self
                                            action:@selector(closePrefsSheet:)];
  closePrefs.bezelStyle = NSBezelStyleRounded;
  closePrefs.frame = NSMakeRect(420, 12, 76, 26);
  closePrefs.keyEquivalent = @"\e";
  closePrefs.accessibilityLabel = L(@"Cerrar preferencias");
  [body addSubview:closePrefs];
  self.prefsGeneral = gv;
  self.prefsKeys = kv;
  self.prefsTabs = tabs;
  self.prefsSheet = w;

  [self.window beginSheet:w completionHandler:nil];
}

- (void)closePrefsSheet:(id)sender {
  (void)sender;
  if (self.prefsSheet) [self.window endSheet:self.prefsSheet];
  self.prefsSheet = nil;
}

- (void)prefsTabChanged:(NSSegmentedControl*)sender {
  self.prefsGeneral.hidden = sender.selectedSegment != 0;
  self.prefsKeys.hidden = sender.selectedSegment != 1;
}

- (void)shortcutChanged:(NSTextField*)sender {
  NSArray<NSString*>* actions = KMActionList();
  if (sender.tag < 0 || sender.tag >= (NSInteger)actions.count) return;
  KMSetKeyForAction(actions[sender.tag], sender.stringValue);
  sender.stringValue = KMKeyForAction(actions[sender.tag]);
  [self buildMenu];
}

- (void)resetShortcuts:(id)sender {
  KMResetDefaults();
  NSWindow* old = self.window.attachedSheet;
  if (old) [self.window endSheet:old];
  [self showPreferences:nil];
}

- (void)quickMaskMenu:(id)sender {
  [self.canvas toggleQuickMask];
  self.quickMaskButton.state = self.canvas.quickMask ? NSControlStateValueOn : NSControlStateValueOff;
  self.status.stringValue = self.canvas.quickMask ? @"Máscara rápida: blanco añade, negro quita"
                                                  : @"Máscara aplicada";
}

- (void)showHelp:(id)sender {
  NSAlert* alert = [[NSAlert alloc] init];
  alert.messageText = @"Atajos y gestos";
  alert.informativeText =
      @"B pincel · N lápiz · E borrador · G relleno · L línea · R rectángulo · O elipse\n"
       "I cuentagotas · H mano · M marco · Q lazo · W varita · T transformar\n"
       "⌘Z/⌘⇧Z deshacer y rehacer · ⌘A/⌘D seleccionar y deseleccionar\n"
       "⇧⌘I invertir · ⌘K recortar · ⌘S guardar · ⌘O abrir · ⇧⌘E exportar\n"
       "⌥ o espacio + arrastrar mueve · rueda o pellizco zoom · ⌘0 ajustar";
  [alert runModal];
}

- (void)transformAction:(id)sender {
  if (!self.canvas.hasSelection) {
    self.status.stringValue = @"Selecciona algo para transformar";
    return;
  }
  self.canvas.tool = CanvasToolTransform;
  [self.canvas beginTransform];
}

- (void)commitTransformAction:(id)sender { [self.canvas commitTransform]; }
- (void)cancelTransformAction:(id)sender { [self.canvas cancelTransform]; }

- (void)flipHAction:(id)sender { [self.canvas flipSelectionHorizontal]; }
- (void)flipVAction:(id)sender { [self.canvas flipSelectionVertical]; }
- (void)rotateLeftAction:(id)sender { [self.canvas rotateSelection:-90]; }
- (void)rotateRightAction:(id)sender { [self.canvas rotateSelection:90]; }
- (void)scaleHalfAction:(id)sender { [self.canvas scaleSelection:0.5]; }
- (void)scaleDoubleAction:(id)sender { [self.canvas scaleSelection:2.0]; }

- (void)cropSelectionAction:(id)sender {
  if (!self.canvas.hasSelection) {
    self.status.stringValue = @"No hay selección que recortar";
    return;
  }
  [self.canvas cropToSelection];
  self.status.stringValue = @"Recortado a la selección";
}

- (void)syncToolButtons {
  for (NSButton* b in self.toolButtons) {
    BOOL on = b.tag == self.canvas.tool;
    b.state = on ? NSControlStateValueOn : NSControlStateValueOff;
    b.contentTintColor = on ? NSColor.controlAccentColor : NSColor.secondaryLabelColor;
  }
}

- (void)syncSelectionControls {
  [self.selectModePopup selectItemWithTag:self.canvas.selectMode];
  self.wandToleranceSlider.doubleValue = self.canvas.wandTolerance * 100.0;
  BOOL wand = self.canvas.tool == CanvasToolWand;
  self.wandToleranceSlider.enabled = wand;
}

- (void)syncControls {
  [self syncSelectionControls];
  self.zoomLabel.stringValue = [NSString stringWithFormat:@"%.0f %%", self.canvas.zoom * 100.0];
  NSDictionary* map = @{
    @0 : @(self.canvas.brushRadius), @1 : @(self.canvas.brushHardness),
    @2 : @(self.canvas.brushOpacity), @3 : @(self.canvas.brushFlow),
    @4 : @(self.canvas.brushSpacing), @5 : @(self.canvas.brushSmoothing),
    @6 : @(self.canvas.pressureSize), @7 : @(self.canvas.pressureOpacity),
    @8 : @(self.canvas.brushRoundness), @9 : @(self.canvas.brushAngle),
    @10 : @(self.canvas.tiltSize), @11 : @(self.canvas.taperIn), @12 : @(self.canvas.taperOut),
    @13 : @(self.canvas.fillTolerance), @14 : @(self.canvas.stabilizeHold),
    @15 : @(self.canvas.brushGrain),
  };
  for (NSNumber* key in map) {
    NSSlider* s = self.sliders[key];
    NSTextField* v = self.values[key];
    double value = [map[key] doubleValue];
    s.doubleValue = value;
    v.stringValue = [NSString stringWithFormat:@"%.2f", value];
  }
  self.colorWell.color = self.canvas.currentColor;
  [self syncColorControls];
  [self syncFollow:self.followButton];
  [self syncCurve];
  [self syncPaperButton];
}

- (int)selectedCurve { return (int)self.curvePick.selectedSegment; }

- (void)syncCurve {
  if (!self.curveEditor) return;
  int which = [self selectedCurve];
  self.syncingCurves = YES;
  int count = [self.canvas pressureCurvePointCount:which];
  [self.curveEditor setPointCount:count];
  for (int i = 0; i < count; ++i)
    [self.curveEditor setPoint:[self.canvas pressureCurvePoint:i of:which] atIndex:i];
  self.syncingCurves = NO;
}

- (void)curvePicked:(id)sender { (void)sender; [self syncCurve]; }

- (void)curveEdited {
  int which = [self selectedCurve];
  for (int i = 0; i < [self.curveEditor pointCount]; ++i)
    [self.canvas setPressureCurvePoint:i of:which to:[self.curveEditor pointAtIndex:i]];
}

- (void)curveReset:(id)sender {
  (void)sender;
  [self.canvas resetPressureCurve:[self selectedCurve]];
  [self syncCurve];
  [self syncControls];
}

- (void)colorChanged:(NSColorWell*)sender { [self applyColor:sender.color]; }

- (void)applyColor:(NSColor*)color {
  NSColor* srgb = [color colorUsingColorSpace:NSColorSpace.sRGBColorSpace] ?: color;
  [self.canvas setColor:srgb];
  self.colorWell.color = srgb;
  [self syncColorControls];
}

- (void)syncColorControls {
  NSColor* c = [self.canvas.currentColor colorUsingColorSpace:NSColorSpace.sRGBColorSpace];
  if (!c) return;
  CGFloat r = 0, g = 0, b = 0;
  [c getRed:&r green:&g blue:&b alpha:nullptr];
  int comps[3] = {(int)lround(r * 255), (int)lround(g * 255), (int)lround(b * 255)};
  if (self.colorSliders.count == 3) {
    for (int i = 0; i < 3; ++i) {
      [(NSSlider*)self.colorSliders[i] setDoubleValue:comps[i]];
      [(NSTextField*)self.colorValues[i] setStringValue:[NSString stringWithFormat:@"%d", comps[i]]];
    }
  }
  NSString* hex = [NSString stringWithFormat:@"#%02X%02X%02X", comps[0], comps[1], comps[2]];
  if (![self.hexField.stringValue isEqualToString:hex]) self.hexField.stringValue = hex;
}

- (void)colorComponentChanged:(NSSlider*)sender {
  (void)sender;
  if (self.colorSliders.count != 3) return;
  [self applyColor:[NSColor colorWithSRGBRed:[self.colorSliders[0] doubleValue] / 255.0
                                       green:[self.colorSliders[1] doubleValue] / 255.0
                                        blue:[self.colorSliders[2] doubleValue] / 255.0
                                       alpha:1.0]];
}

- (void)hexChanged:(NSTextField*)sender {
  NSString* text = [sender.stringValue stringByTrimmingCharactersInSet:
      NSCharacterSet.whitespaceAndNewlineCharacterSet];
  if ([text hasPrefix:@"#"]) text = [text substringFromIndex:1];
  if (text.length != 6) {
    [self syncColorControls];
    return;
  }
  unsigned value = 0;
  NSScanner* scanner = [NSScanner scannerWithString:text];
  if (![scanner scanHexInt:&value]) {
    [self syncColorControls];
    return;
  }
  [self applyColor:[NSColor colorWithSRGBRed:((value >> 16) & 0xFF) / 255.0
                                       green:((value >> 8) & 0xFF) / 255.0
                                        blue:(value & 0xFF) / 255.0
                                       alpha:1.0]];
}

- (NSMutableArray<NSString*>*)swatchList {
  NSArray* saved = [NSUserDefaults.standardUserDefaults arrayForKey:@"swatches"];
  if (saved.count) return [saved mutableCopy];
  return [@[ @"#1C57D6", @"#E87E3A", @"#E8C33A", @"#3AB07A", @"#2AA6D6",
             @"#8B5CF6", @"#E45A7A", @"#111318", @"#FFFFFF", @"#B9BEC6",
             @"#6B7280", @"#7A4A2B" ] mutableCopy];
}

- (void)rebuildSwatches {
  [self retire:self.swatchGrid.arrangedSubviews];
  NSArray<NSString*>* list = [self swatchList];
  NSStackView* row = nil;
  for (NSUInteger i = 0; i < list.count; ++i) {
    if (i % 8 == 0) {
      row = [[NSStackView alloc] init];
      row.orientation = NSUserInterfaceLayoutOrientationHorizontal;
      row.spacing = 4;
      [self.swatchGrid addArrangedSubview:row];
    }
    NSString* hex = list[i];
    NSButton* b = [RingButton buttonWithTitle:@"" target:self action:@selector(swatchClicked:)];
    b.bordered = NO;
    b.wantsLayer = YES;
    b.layer.cornerRadius = 3;
    b.layer.borderWidth = 1;
    b.layer.borderColor = [NSColor colorWithWhite:1 alpha:0.22].CGColor;
    b.identifier = hex;
    b.accessibilityLabel = [NSString stringWithFormat:@"%@ %@", L(@"Muestra"), hex];
    b.toolTip = hex;
    [b.widthAnchor constraintEqualToConstant:22].active = YES;
    [b.heightAnchor constraintEqualToConstant:22].active = YES;
    unsigned value = 0;
    NSScanner* scanner =
        [NSScanner scannerWithString:[hex hasPrefix:@"#"] ? [hex substringFromIndex:1] : hex];
    [scanner scanHexInt:&value];
    b.layer.backgroundColor = [NSColor colorWithSRGBRed:((value >> 16) & 0xFF) / 255.0
                                                 green:((value >> 8) & 0xFF) / 255.0
                                                  blue:(value & 0xFF) / 255.0
                                                 alpha:1.0].CGColor;
    [row addArrangedSubview:b];
  }
  [self scheduleKeyLoop];
}

- (void)swatchClicked:(NSButton*)sender {
  unsigned value = 0;
  NSString* hex = sender.identifier ?: @"";
  NSScanner* scanner = [NSScanner scannerWithString:[hex hasPrefix:@"#"] ? [hex substringFromIndex:1] : hex];
  [scanner scanHexInt:&value];
  [self applyColor:[NSColor colorWithSRGBRed:((value >> 16) & 0xFF) / 255.0
                                       green:((value >> 8) & 0xFF) / 255.0
                                        blue:(value & 0xFF) / 255.0
                                       alpha:1.0]];
}

- (void)addSwatch:(id)sender {
  (void)sender;
  NSColor* c = [self.canvas.currentColor colorUsingColorSpace:NSColorSpace.sRGBColorSpace];
  if (!c) return;
  CGFloat r = 0, g = 0, b = 0;
  [c getRed:&r green:&g blue:&b alpha:nullptr];
  NSString* hex = [NSString stringWithFormat:@"#%02X%02X%02X", (int)lround(r * 255),
                                             (int)lround(g * 255), (int)lround(b * 255)];
  NSMutableArray* list = [self swatchList];
  if ([list containsObject:hex]) [list removeObject:hex];
  [list insertObject:hex atIndex:0];
  while (list.count > 24) [list removeLastObject];
  [NSUserDefaults.standardUserDefaults setObject:list forKey:@"swatches"];
  [self rebuildSwatches];
}
- (void)reloadPresets {
  if (!self.presetPopup) return;
  int selected = (int)self.presetPopup.indexOfSelectedItem;
  [self.presetPopup removeAllItems];
  for (int i = 0; i < [self.canvas brushPresetCount]; ++i) {
    NSString* name = [self.canvas brushPresetNameAtIndex:i];
    if ([self.canvas brushPresetIsUserAtIndex:i]) name = [@"★ " stringByAppendingString:name];
    [self.presetPopup addItemWithTitle:name];
  }
  if (selected >= 0 && selected < [self.canvas brushPresetCount])
    [self.presetPopup selectItemAtIndex:selected];
  [self syncPresetButtons];
}

- (void)syncPresetButtons {
  self.presetDelete.enabled =
      [self.canvas brushPresetIsUserAtIndex:(int)self.presetPopup.indexOfSelectedItem];
}

- (void)brushPresetChanged:(NSPopUpButton*)sender {
  [self.canvas applyBrushPresetAtIndex:(int)sender.indexOfSelectedItem];
  [self syncPresetButtons];
  [self syncControls];
}

- (void)savePreset:(id)sender {
  (void)sender;
  NSAlert* alert = [[NSAlert alloc] init];
  alert.messageText = @"Guardar pincel";
  alert.informativeText = @"Se guarda con los ajustes actuales.";
  [alert addButtonWithTitle:@"Guardar"];
  [alert addButtonWithTitle:@"Cancelar"];
  NSTextField* field = [[NSTextField alloc] initWithFrame:NSMakeRect(0, 0, 240, 22)];
  field.accessibilityLabel = L(@"Nombre del pincel");
  field.stringValue = @"Mi pincel";
  alert.accessoryView = field;
  [alert beginSheetModalForWindow:self.window
                completionHandler:^(NSModalResponse response) {
                  if (response != NSAlertFirstButtonReturn) return;
                  NSError* error = nil;
                  if (![self.canvas saveCurrentPresetNamed:field.stringValue error:&error]) {
                    [self.window presentError:error];
                    return;
                  }
                  [self reloadPresets];
                  [self.presetPopup selectItemAtIndex:[self.canvas brushPresetCount] - 1];
                  [self syncPresetButtons];
                }];
}

- (void)deletePreset:(id)sender {
  (void)sender;
  int index = (int)self.presetPopup.indexOfSelectedItem;
  NSError* error = nil;
  if (![self.canvas deleteBrushPresetAtIndex:index error:&error]) return;
  [self reloadPresets];
  [self.presetPopup selectItemAtIndex:0];
  [self syncPresetButtons];
}

- (void)quickSizeChanged:(NSSlider*)sender { [self.canvas setRadius:sender.doubleValue]; [self syncControls]; }
- (void)sizeChanged:(NSSlider*)sender { [self.canvas setRadius:sender.doubleValue]; }
- (void)hardnessChanged:(NSSlider*)sender { [self.canvas setHardness:sender.doubleValue]; }
- (void)opacityChanged:(NSSlider*)sender { [self.canvas setOpacity:sender.doubleValue]; }
- (void)flowChanged:(NSSlider*)sender { [self.canvas setFlow:sender.doubleValue]; }
- (void)spacingChanged:(NSSlider*)sender { [self.canvas setSpacing:sender.doubleValue]; }
- (void)smoothingChanged:(NSSlider*)sender { [self.canvas setSmoothing:sender.doubleValue]; }
- (void)stabilizeChanged:(NSSlider*)sender { [self.canvas setStabilizeHold:sender.doubleValue]; }
- (void)grainChanged:(NSSlider*)sender { [self.canvas setBrushGrain:sender.doubleValue]; }

- (void)syncPaperButton { self.paperDelete.enabled = [self.canvas hasPaperTexture]; }

- (void)loadPaper:(id)sender {
  (void)sender;
  NSOpenPanel* panel = [NSOpenPanel openPanel];
  panel.allowedContentTypes = @[ UTTypePNG, UTTypeJPEG, UTTypeTIFF ];
  panel.allowsMultipleSelection = NO;
  [panel beginSheetModalForWindow:self.window
                completionHandler:^(NSModalResponse response) {
                  if (response != NSModalResponseOK || !panel.URL) return;
                  NSError* error = nil;
                  if (![self.canvas setPaperTextureFromURL:panel.URL error:&error]) {
                    [self.window presentError:error];
                    return;
                  }
                  [self syncPaperButton];
                  [self syncControls];
                }];
}

- (void)clearPaper:(id)sender {
  (void)sender;
  [self.canvas clearPaperTexture];
  [self syncPaperButton];
}
- (void)pressureSizeChanged:(NSSlider*)sender { [self.canvas setPressureSize:sender.doubleValue]; }
- (void)pressureOpacityChanged:(NSSlider*)sender { [self.canvas setPressureOpacity:sender.doubleValue]; }
- (void)roundnessChanged:(NSSlider*)sender { [self.canvas setRoundness:sender.doubleValue]; }
- (void)angleChanged:(NSSlider*)sender { [self.canvas setAngleDegrees:sender.doubleValue]; }
- (void)tiltChanged:(NSSlider*)sender { [self.canvas setTiltSize:sender.doubleValue]; }
- (void)taperInChanged:(NSSlider*)sender { [self.canvas setTaperIn:sender.doubleValue]; }
- (void)taperOutChanged:(NSSlider*)sender { [self.canvas setTaperOut:sender.doubleValue]; }
- (void)fillToleranceChanged:(NSSlider*)sender { [self.canvas setFillTolerance:sender.doubleValue]; }
- (void)angleFollowChanged:(NSButton*)sender {
  [self.canvas setAngleFollowsDirection:sender.state == NSControlStateValueOn];
}
- (void)syncFollow:(NSButton*)button {
  button.state = self.canvas.angleFollowsDirection ? NSControlStateValueOn : NSControlStateValueOff;
}

- (void)undo:(id)sender { (void)sender; [self.canvas undo]; }
- (void)redo:(id)sender { (void)sender; [self.canvas redo]; }
- (void)clearCanvas:(id)sender { (void)sender; [self.canvas clearCanvas]; }
- (void)fitToWindow:(id)sender { (void)sender; [self.canvas fitToWindow]; [self syncControls]; }
- (void)actualSize:(id)sender { (void)sender; [self.canvas actualSize]; [self syncControls]; }
- (void)zoomIn:(id)sender { (void)sender; [self.canvas zoomBy:1.25]; [self syncControls]; }
- (void)zoomOut:(id)sender { (void)sender; [self.canvas zoomBy:0.8]; [self syncControls]; }
- (void)rotateCW:(id)sender { (void)sender; [self.canvas rotateBy:M_PI / 12]; }
- (void)rotateCCW:(id)sender { (void)sender; [self.canvas rotateBy:-M_PI / 12]; }
- (void)resetRotation:(id)sender { (void)sender; [self.canvas resetRotation]; }

- (void)askCanvasSize:(BOOL)replace {
  NSWindow* w = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, 380, 302)
                                            styleMask:NSWindowStyleMaskTitled
                                              backing:NSBackingStoreBuffered
                                                defer:NO];
  w.title = replace ? L(@"Nuevo lienzo") : L(@"Redimensionar lienzo");
  w.appearance = [NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];
  NSView* content = w.contentView;
  content.wantsLayer = YES;
  content.layer.backgroundColor = [NSColor colorWithWhite:0.14 alpha:1.0].CGColor;

  NSTextField* title = [NSTextField labelWithString:w.title];
  title.font = [NSFont systemFontOfSize:15 weight:NSFontWeightSemibold];
  title.frame = NSMakeRect(20, 262, 340, 20);
  [content addSubview:title];

  NSTextField* note = [NSTextField labelWithString:
      replace ? L(@"Tamaño en píxeles (16–8000).")
              : L(@"Tamaño en píxeles (16–8000). Redimensionar no borra el contenido.")];
  note.font = [NSFont systemFontOfSize:10];
  note.textColor = NSColor.secondaryLabelColor;
  note.frame = NSMakeRect(20, 236, 340, 20);
  note.lineBreakMode = NSLineBreakByTruncatingTail;
  [content addSubview:note];

  NSTextField* presetLabel = [NSTextField labelWithString:L(@"Tamaño predefinido")];
  presetLabel.font = [NSFont systemFontOfSize:10];
  presetLabel.frame = NSMakeRect(20, 208, 200, 14);
  [content addSubview:presetLabel];
  NSPopUpButton* preset = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(20, 178, 340, 26)];
  [preset addItemsWithTitles:@[ L(@"Personalizado"), L(@"Pantalla 1920×1080"), L(@"A4 300 ppp"),
                                L(@"Cuadrada 1500"), L(@"Pizarra 2400×1800") ]];
  preset.accessibilityLabel = L(@"Tamaño predefinido");
  preset.controlSize = NSControlSizeSmall;
  preset.font = [NSFont systemFontOfSize:11];
  preset.target = self;
  preset.action = @selector(sizePresetChanged:);
  [content addSubview:preset];

  NSTextField* wl = [NSTextField labelWithString:L(@"Ancho")];
  NSTextField* hl = [NSTextField labelWithString:L(@"Alto")];
  wl.font = hl.font = [NSFont systemFontOfSize:10];
  wl.frame = NSMakeRect(20, 152, 160, 14);
  hl.frame = NSMakeRect(200, 152, 160, 14);
  NSTextField* wf = [[NSTextField alloc] initWithFrame:NSMakeRect(20, 122, 160, 26)];
  NSTextField* hf = [[NSTextField alloc] initWithFrame:NSMakeRect(200, 122, 160, 26)];
  wf.accessibilityLabel = L(@"Ancho");
  hf.accessibilityLabel = L(@"Alto");
  wf.stringValue = [NSString stringWithFormat:@"%d", replace ? 2400 : self.canvas.canvasWidth];
  hf.stringValue = [NSString stringWithFormat:@"%d", replace ? 1800 : self.canvas.canvasHeight];
  [content addSubview:wl];
  [content addSubview:hl];
  [content addSubview:wf];
  [content addSubview:hf];

  NSSegmentedControl* orient =
      [NSSegmentedControl segmentedControlWithLabels:@[ L(@"Horizontal"), L(@"Vertical") ]
                                        trackingMode:NSSegmentSwitchTrackingSelectOne
                                              target:self
                                              action:@selector(sizeOrientationChanged:)];
  orient.frame = NSMakeRect(20, 86, 340, 24);
  orient.selectedSegment = 0;
  orient.accessibilityLabel = L(@"Orientación");
  [content addSubview:orient];

  NSButton* cancel = [RingButton buttonWithTitle:L(@"Cancelar") target:self
                                        action:@selector(cancelSizeSheet:)];
  cancel.bezelStyle = NSBezelStyleRounded;
  cancel.controlSize = NSControlSizeSmall;
  cancel.frame = NSMakeRect(180, 20, 90, 30);
  cancel.keyEquivalent = @"\e";
  [content addSubview:cancel];
  NSButton* ok = [RingButton buttonWithTitle:replace ? L(@"Crear") : L(@"Aplicar")
                                    target:self
                                    action:@selector(applySizeSheet:)];
  ok.bezelStyle = NSBezelStyleRounded;
  ok.controlSize = NSControlSizeSmall;
  ok.frame = NSMakeRect(276, 20, 90, 30);
  ok.keyEquivalent = @"\r";
  [content addSubview:ok];

  self.sizeSheet = w;
  self.sizeWidthField = wf;
  self.sizeHeightField = hf;
  self.sizeOrient = orient;
  self.sizeReplace = replace;
  [self.window beginSheet:w completionHandler:nil];
}

- (void)sizePresetChanged:(NSPopUpButton*)sender {
  int widths[] = {0, 1920, 2480, 1500, 2400};
  int heights[] = {0, 1080, 3508, 1500, 1800};
  NSInteger tag = sender.indexOfSelectedItem;
  if (tag <= 0 || tag >= 5) return;
  BOOL portrait = self.sizeOrient.selectedSegment == 1;
  self.sizeWidthField.intValue = portrait ? heights[tag] : widths[tag];
  self.sizeHeightField.intValue = portrait ? widths[tag] : heights[tag];
}

- (void)sizeOrientationChanged:(NSSegmentedControl*)sender {
  int tmp = self.sizeWidthField.intValue;
  self.sizeWidthField.intValue = self.sizeHeightField.intValue;
  self.sizeHeightField.intValue = tmp;
  NSPopUpButton* p = nil;
  for (NSView* v in self.sizeSheet.contentView.subviews)
    if ([v isKindOfClass:NSPopUpButton.class]) p = (NSPopUpButton*)v;
  if (p && p.indexOfSelectedItem > 0) {
    NSInteger tag = p.indexOfSelectedItem;
    [self sizePresetChanged:p];
    (void)sender;
    (void)tag;
  }
}

- (void)cancelSizeSheet:(id)sender {
  (void)sender;
  if (self.sizeSheet) [self.window endSheet:self.sizeSheet];
}

- (void)applySizeSheet:(id)sender {
  (void)sender;
  int width = std::min(8000, std::max(16, self.sizeWidthField.intValue));
  int height = std::min(8000, std::max(16, self.sizeHeightField.intValue));
  if (self.sizeReplace) {
    [self.canvas newCanvasWithWidth:width height:height];
    [self reloadLayers];
  } else {
    [self.canvas resizeCanvasToWidth:width height:height];
  }
  [self syncControls];
  if (self.sizeSheet) [self.window endSheet:self.sizeSheet];
}

#import <objc/runtime.h>

- (void)newCanvas:(id)sender {
  (void)sender;
  [self askCanvasSize:YES];
}

- (void)resizeCanvas:(id)sender {
  (void)sender;
  [self askCanvasSize:NO];
}

- (void)openDocument:(id)sender {
  (void)sender;
  NSOpenPanel* panel = [NSOpenPanel openPanel];
  panel.allowedContentTypes = @[];
  panel.allowsOtherFileTypes = YES;
  [panel beginSheetModalForWindow:self.window
                completionHandler:^(NSModalResponse response) {
                  if (response != NSModalResponseOK || !panel.URL) return;
                  NSError* error = nil;
                  if (![self.canvas loadFromURL:panel.URL error:&error]) {
                    NSAlert* alert = [NSAlert alertWithError:error];
                    [alert beginSheetModalForWindow:self.window completionHandler:nil];
                    return;
                  }
                  [self.window setTitle:panel.URL.lastPathComponent];
                  [self reloadLayers];
                  [self syncControls];
                }];
}

- (void)saveDocument:(id)sender {
  (void)sender;
  NSSavePanel* panel = [NSSavePanel savePanel];
  panel.allowedContentTypes = @[];
  panel.allowsOtherFileTypes = YES;
  panel.nameFieldStringValue = @"dibujo.crea";
  [panel beginSheetModalForWindow:self.window
                completionHandler:^(NSModalResponse response) {
                  if (response != NSModalResponseOK || !panel.URL) return;
                  NSError* error = nil;
                  if (![self.canvas saveToURL:panel.URL error:&error]) {
                    NSAlert* alert = [NSAlert alertWithError:error];
                    [alert beginSheetModalForWindow:self.window completionHandler:nil];
                  }
                }];
}

- (void)exportPNG:(id)sender {
  (void)sender;
  NSSavePanel* panel = [NSSavePanel savePanel];
  panel.allowedContentTypes = @[ UTTypePNG ];
  panel.nameFieldStringValue = @"dibujo.png";
  [panel beginSheetModalForWindow:self.window
                completionHandler:^(NSModalResponse response) {
                  if (response != NSModalResponseOK || !panel.URL) return;
                  NSError* error = nil;
                  if (![self.canvas exportPNGTo:panel.URL error:&error]) {
                    NSAlert* alert = [NSAlert alertWithError:error];
                    [alert beginSheetModalForWindow:self.window completionHandler:nil];
                  }
                }];
}

- (void)applicationWillTerminate:(NSNotification*)note {
  (void)note;
  [self.canvas autosaveNow];
}

// Con una hoja abierta el cierre se quedaba esperando: se cierra antes de salir.
- (NSApplicationTerminateReply)applicationShouldTerminate:(NSApplication*)app {
  (void)app;
  if (!self.terminating && self.window.attachedSheet) {
    self.terminating = YES;
    [self.window endSheet:self.window.attachedSheet];
    dispatch_async(dispatch_get_main_queue(), ^{
      [NSApp terminate:nil];
    });
    return NSTerminateCancel;
  }
  return NSTerminateNow;
}

- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication*)app {
  (void)app;
  return YES;
}

@end

// CSP_CRASHBT=1: al recibir una señal imprime la pila con símbolos, para
// diagnosticar caídas donde el informe del sistema no llega.
static void crashBacktrace(int sig) {
  void* frames[64];
  int n = backtrace(frames, 64);
  const char* head = "\n--- pila por señal ---\n";
  ssize_t r = write(STDERR_FILENO, head, strlen(head));
  (void)r;
  backtrace_symbols_fd(frames, n, STDERR_FILENO);
  signal(sig, SIG_DFL);
  raise(sig);
}

int main(int argc, const char* argv[]) {
  @autoreleasepool {
    if (getenv("CSP_CRASHBT")) {
      signal(SIGSEGV, crashBacktrace);
      signal(SIGBUS, crashBacktrace);
      signal(SIGABRT, crashBacktrace);
    }
    NSApplication* app = NSApplication.sharedApplication;
    AppDelegate* delegate = [AppDelegate new];
    app.delegate = delegate;
    [app setActivationPolicy:NSApplicationActivationPolicyRegular];
    [app run];
    (void)argc; (void)argv;
  }
  return 0;
}
