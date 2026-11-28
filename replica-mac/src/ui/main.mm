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
#import "Chrome.h"
#import "Localize.h"
#import "KeyMap.h"
#import "CurveEditor.h"
#import "Theme.h"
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
  CGContextSetFillColorWithColor(ctx, ThemeWorkspace().CGColor);
  CGContextFillRect(ctx, self.bounds);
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

// Difumina el final de una lista desplazable para que no se corte en seco.
@interface FadeView : NSView
@end

@implementation FadeView
- (BOOL)isOpaque { return NO; }
- (NSView*)hitTest:(NSPoint)point { (void)point; return nil; }
- (void)drawRect:(NSRect)dirtyRect {
  (void)dirtyRect;
  NSGradient* g = [[NSGradient alloc] initWithColors:@[
    [ThemeCard() colorWithAlphaComponent:0.0], ThemeCard()
  ]];
  [g drawInRect:self.bounds angle:-90];
}
@end

#pragma mark - Menú radial

// Aro de color del centro del menú radial.
@interface ConicDiscView : NSView
@end

@implementation ConicDiscView
- (BOOL)isOpaque { return NO; }
- (void)drawRect:(NSRect)dirtyRect {
  (void)dirtyRect;
  NSPoint c = NSMakePoint(NSMidX(self.bounds), NSMidY(self.bounds));
  CGFloat rOut = MIN(self.bounds.size.width, self.bounds.size.height) / 2;
  CGFloat rIn = rOut - 22;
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
  NSRect hole = NSMakeRect(c.x - rIn, c.y - rIn, rIn * 2, rIn * 2);
  [[NSBezierPath bezierPathWithOvalInRect:hole] addClip];
  [NSColor.whiteColor setFill];
  NSRectFill(hole);
}
@end

@interface RadialOverlay : NSView
@property(nonatomic, copy) void (^onClose)(void);
@end

@implementation RadialOverlay
- (BOOL)acceptsFirstResponder { return YES; }
- (void)mouseDown:(NSEvent*)event { if (self.onClose) self.onClose(); }
- (void)rightMouseDown:(NSEvent*)event { if (self.onClose) self.onClose(); }
- (void)keyDown:(NSEvent*)event {
  if (event.keyCode == 53 && self.onClose) self.onClose();
}
- (void)cancelOperation:(id)sender { if (self.onClose) self.onClose(); }
@end

// Ventana sin marco: por sí sola no puede ser clave y el teclado no llegaría.
@interface CanvasWindow : NSWindow
@end

@implementation CanvasWindow
- (BOOL)canBecomeKeyWindow { return YES; }
- (BOOL)canBecomeMainWindow { return YES; }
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
@property(nonatomic, strong) NSButton* prefsPaperClear;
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
@property(nonatomic, strong) NSArray<ChipButton*>* sizeOrient;
@property(nonatomic) BOOL sizePortrait;
@property(nonatomic) BOOL sizeReplace;
@property(nonatomic, strong) NSWindow* helpSheet;
@property(nonatomic, strong) NSView* prefsGeneral;
@property(nonatomic, strong) NSView* prefsKeys;
@property(nonatomic, strong) NSArray<ChipButton*>* prefsTabs;
@property(nonatomic) NSInteger prefsTab;
@property(nonatomic, strong) NSView* leftCard;
@property(nonatomic, strong) NSView* rightCard;
@property(nonatomic, strong) NSView* railCard;
@property(nonatomic, strong) NSView* canvasCard;
@property(nonatomic, strong) StripeLabel* headerTitle;
@property(nonatomic, strong) StripeLabel* headerMeta;
@property(nonatomic, strong) NSView* headerPresets;
@property(nonatomic, strong) NSView* headerTag;
@property(nonatomic, strong) NSView* headerModes;
@property(nonatomic, strong) NSArray* presetsConstraints;
@property(nonatomic, strong) NSLayoutConstraint* presetsZero;
@property(nonatomic, strong) NSLayoutConstraint* tagZero;
@property(nonatomic, strong) NSArray* tagConstraints;
@property(nonatomic, strong) NSImageView* contextIcon;
@property(nonatomic, strong) NSTextField* contextTool;
@property(nonatomic, strong) NSTextField* contextBrush;
@property(nonatomic, strong) NSTextField* contextSizeValue;
@property(nonatomic, strong) NSStackView* brushList;
@property(nonatomic, strong) NSStackView* brushCats;
@property(nonatomic, strong) NSStackView* brushFavs;
@property(nonatomic) CGFloat savedPressureSize;
@property(nonatomic) CGFloat savedPressureOpacity;
@property(nonatomic) BOOL onionOn;
@property(nonatomic, strong) NSStackView* railStack;
@property(nonatomic, strong) NSStackView* contextStack;
@property(nonatomic, strong) NSMutableDictionary* ctxSliders;
@property(nonatomic, strong) NSMutableDictionary* ctxValues;
@property(nonatomic, strong) NSView* brushPane;
@property(nonatomic, strong) NSView* adjustPane;
@property(nonatomic, strong) NSView* layersPane;
@property(nonatomic, strong) NSView* historyPane;
@property(nonatomic, strong) NSView* navPane;
@property(nonatomic, strong) ChipButton* leftBrushesTab;
@property(nonatomic, strong) ChipButton* leftAdjustTab;
@property(nonatomic, strong) ChipButton* tabLayers;
@property(nonatomic, strong) ChipButton* tabHistory;
@property(nonatomic, strong) ChipButton* tabNav;
@property(nonatomic, strong) NSPopUpButton* activeBlendPopup;
@property(nonatomic, strong) NSSlider* activeOpacitySlider;
@property(nonatomic, strong) NSTextField* activeOpacityLabel;
@property(nonatomic, strong) ChipButton* focusButton;
@property(nonatomic, strong) ChipButton* onionButton;
@property(nonatomic, strong) NSSlider* hueSlider;
@property(nonatomic, strong) NSTextField* hueLabel;
@property(nonatomic, strong) ColorWheel* wheel;
@property(nonatomic, strong) ChipButton* radialButton;
@property(nonatomic, strong) NSView* radialOverlay;
@property(nonatomic, strong) NSTextField* rotationLabel;
@property(nonatomic) BOOL focusMode;
@property(nonatomic) NSInteger brushCategory;
@property(nonatomic) NSInteger lastPresetIndex;
@property(nonatomic, strong) NSTextField* activeLayerLabel;
@property(nonatomic, strong) NSTextField* frameCounter;
@property(nonatomic, strong) ChipButton* pressureToggle;
@property(nonatomic, strong) ChipButton* symToggle;
@property(nonatomic, strong) ChipButton* guideToggle;
@property(nonatomic, strong) ChipButton* refToggle;
@property(nonatomic, strong) NSView* colorCard;
@property(nonatomic, strong) NSMutableArray* colorModes;
@property(nonatomic, strong) NSMutableArray* colorTabs;
@property(nonatomic) NSInteger colorTab;
@property(nonatomic, strong) NSView* colorMixSwatch;
@property(nonatomic, strong) NSMutableArray* colorMixButtons;
@property(nonatomic, strong) NSMutableArray* colorHarmonyButtons;
@property(nonatomic, strong) NSButton* undoButton;
@property(nonatomic, strong) NSButton* redoButton;
@end

@implementation AppDelegate

- (void)applicationDidFinishLaunching:(NSNotification*)note {
  (void)note;
  NSString* language = [NSUserDefaults.standardUserDefaults stringForKey:@"language"];
  LSetLanguage(language.length ? language : @"es");
  ThemeRegisterFonts(NSBundle.mainBundle);
  [self.window setAppearance:nil];
  // La interfaz de referencia es clara: no se hereda el modo oscuro del sistema.
  NSApp.appearance = [NSAppearance appearanceNamed:NSAppearanceNameAqua];
  [self buildMenu];

  self.window = [[CanvasWindow alloc]
      initWithContentRect:NSMakeRect(0, 0, 1720, 1000)
                styleMask:NSWindowStyleMaskBorderless
                  backing:NSBackingStoreBuffered
                    defer:NO];
  self.window.minSize = NSMakeSize(1440, 800);
  self.window.hasShadow = YES;
  self.window.backgroundColor = NSColor.whiteColor;
  self.window.titlebarAppearsTransparent = NO;
  self.window.movableByWindowBackground = NO;
  [self.window center];

  NSView* root = [[NSView alloc] initWithFrame:NSMakeRect(0, 0, 1720, 1000)];
  root.wantsLayer = YES;
  root.layer.backgroundColor = ThemeApp().CGColor;

  self.sliders = [NSMutableDictionary dictionary];
  self.values = [NSMutableDictionary dictionary];
  self.ctxSliders = [NSMutableDictionary dictionary];
  self.ctxValues = [NSMutableDictionary dictionary];
  self.brushCategory = -1;
  self.lastPresetIndex = -1;

  self.canvas = [[CanvasView alloc] initWithFrame:NSMakeRect(0, 0, 800, 700)];
  [self.canvas applyBrushPresetAtIndex:1];
  [self.canvas setColor:[NSColor colorWithSRGBRed:194 / 255.0 green:85 / 255.0
                                             blue:46 / 255.0 alpha:1.0]];
  self.lastPresetIndex = 1;
  [self applyTheme:[NSUserDefaults.standardUserDefaults stringForKey:@"theme"] ?: @"light"];
  __weak AppDelegate* weakSelf = self;
  self.canvas.onStatus = ^(NSString* text) { weakSelf.status.stringValue = text; };
  self.canvas.onToolChanged = ^{ [weakSelf syncToolButtons]; [weakSelf syncControls]; };
  self.canvas.onBrushChanged = ^{ [weakSelf syncControls]; };
  self.canvas.onViewChanged = ^{ [weakSelf.navigator setNeedsDisplay:YES]; };
  self.canvas.onHistoryChanged = ^{ [weakSelf reloadHistory]; };
  self.canvas.onRadialMenu = ^(NSEvent* event) {
    (void)event;
    [weakSelf showRadialMenu:nil];
  };
  self.canvas.onColorPicked = ^(NSColor* color) {
    weakSelf.colorWell.color = color;
    [weakSelf.canvas setColor:color];
    [weakSelf syncColorControls];
  };

  NSView* header = [self buildHeader];
  header.translatesAutoresizingMaskIntoConstraints = NO;
  [root addSubview:header];
  NSView* line1 = Hairline();
  [root addSubview:line1];
  NSView* contextBar = [self buildContextBar];
  contextBar.translatesAutoresizingMaskIntoConstraints = NO;
  [root addSubview:contextBar];
  NSView* line2 = Hairline();
  [root addSubview:line2];

  NSStackView* body = [[NSStackView alloc] init];
  body.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  body.spacing = 8;
  body.edgeInsets = NSEdgeInsetsMake(8, 8, 8, 8);
  body.translatesAutoresizingMaskIntoConstraints = NO;
  [root addSubview:body];
  self.railCard = [self buildRailCard];
  self.leftCard = [self buildLeftCard];
  self.canvasCard = [self buildCanvasCard];
  self.rightCard = [self buildRightColumn];
  [body addArrangedSubview:self.railCard];
  [body addArrangedSubview:self.leftCard];
  [body addArrangedSubview:self.canvasCard];
  [body addArrangedSubview:self.rightCard];
  [body setContentHuggingPriority:1 forOrientation:NSLayoutConstraintOrientationVertical];
  [body setContentCompressionResistancePriority:1 forOrientation:NSLayoutConstraintOrientationVertical];

  NSView* footer = [self buildFooter];
  footer.translatesAutoresizingMaskIntoConstraints = NO;
  [root addSubview:footer];

  [self.canvas setContentHuggingPriority:1 forOrientation:NSLayoutConstraintOrientationVertical];
  [self.canvas setContentHuggingPriority:1 forOrientation:NSLayoutConstraintOrientationVertical];
  [self.canvas setContentCompressionResistancePriority:1 forOrientation:NSLayoutConstraintOrientationVertical];
  [self.canvasCard setContentHuggingPriority:1 forOrientation:NSLayoutConstraintOrientationHorizontal];

  [NSLayoutConstraint activateConstraints:@[
    [header.topAnchor constraintEqualToAnchor:root.topAnchor],
    [header.heightAnchor constraintEqualToConstant:100],
    [header.leadingAnchor constraintEqualToAnchor:root.leadingAnchor],
    [header.trailingAnchor constraintEqualToAnchor:root.trailingAnchor],
    [line1.leadingAnchor constraintEqualToAnchor:root.leadingAnchor],
    [line1.trailingAnchor constraintEqualToAnchor:root.trailingAnchor],
    [line1.topAnchor constraintEqualToAnchor:header.bottomAnchor],
    [contextBar.topAnchor constraintEqualToAnchor:line1.bottomAnchor],
    [contextBar.leadingAnchor constraintEqualToAnchor:root.leadingAnchor],
    [contextBar.trailingAnchor constraintEqualToAnchor:root.trailingAnchor],
    [line2.leadingAnchor constraintEqualToAnchor:root.leadingAnchor],
    [line2.trailingAnchor constraintEqualToAnchor:root.trailingAnchor],
    [contextBar.heightAnchor constraintEqualToConstant:42],
    [line2.topAnchor constraintEqualToAnchor:contextBar.bottomAnchor],
    [body.topAnchor constraintEqualToAnchor:line2.bottomAnchor],
    [body.leadingAnchor constraintEqualToAnchor:root.leadingAnchor],
    [body.trailingAnchor constraintEqualToAnchor:root.trailingAnchor],
    [body.bottomAnchor constraintEqualToAnchor:footer.topAnchor],
    [footer.leadingAnchor constraintEqualToAnchor:root.leadingAnchor],
    [footer.trailingAnchor constraintEqualToAnchor:root.trailingAnchor],
    [footer.bottomAnchor constraintEqualToAnchor:root.bottomAnchor],
    [self.railCard.widthAnchor constraintEqualToConstant:52],
    [self.leftCard.widthAnchor constraintEqualToConstant:272],
    [self.rightCard.widthAnchor constraintEqualToConstant:300],
    [footer.heightAnchor constraintEqualToConstant:48],
  ]];

  self.window.contentView = root;
  self.window.autorecalculatesKeyViewLoop = NO;
  self.retired = [NSMutableArray array];
  if (getenv("CSP_NOSTACK")) [(NSView*)header.subviews.firstObject removeFromSuperview];
  if (getenv("CSP_HIDEHDR")) header.hidden = YES;
  if (getenv("CSP_HIDEBODY")) { body.hidden = YES; footer.hidden = YES; }
  if (getenv("CSP_HIDECTX")) contextBar.hidden = YES;
  if (getenv("CSP_HIDELEFT")) self.leftCard.hidden = YES;
  if (getenv("CSP_HIDERIGHT")) self.rightCard.hidden = YES;
  if (getenv("CSP_NARROW")) [self.window setContentSize:NSMakeSize(1440, 800)];
  if (getenv("CSP_BLANK")) {
    for (NSView* v in root.subviews) v.hidden = YES;
    root.layer.backgroundColor = NSColor.whiteColor.CGColor;
  }
  [[NSNotificationCenter defaultCenter] addObserver:self
                                           selector:@selector(windowResized:)
                                               name:NSWindowDidResizeNotification
                                             object:self.window];
  [self adaptHeader];
  [self.window makeKeyAndOrderFront:nil];
  [NSApp activateIgnoringOtherApps:YES];
  [self.window makeFirstResponder:self.canvas];
  [self.canvas fitToWindow];
  [self buildKeyLoop];
  [self syncToolButtons];
  [self tintSlidersIn:root];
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
    [self.canvas loadArtworkNamed:@"artwork"];
    [self.canvas runVisualDemo];
    if (std::getenv("CSP_LEFTTAB")) [self leftTabPressed:self.leftAdjustTab];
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
    [self.canvas selectLayer:[self.canvas layerCount] - 1];
    [self reloadLayers];
    [self syncControls];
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
  if (std::getenv("CSP_DEMO_TOOLBAR")) {
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 300 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{
      [self configureToolbar:nil];
    });
  }
  if (const char* pf = std::getenv("CSP_DEMO_PREFS")) {
      dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 200 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{
      [self showPreferences:nil];
      if (strcmp(pf, "keys") == 0) [self prefsTabPressed:self.prefsTabs[1]];
    });
  }
  if (const char* ct = std::getenv("CSP_COLORTAB")) {
    NSInteger tab = strcmp(ct, "mix") == 0 ? 1 : strcmp(ct, "harmony") == 0 ? 2 : 0;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 300 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{
          NSView* group = self.colorModes[tab];
      for (NSView* v in ((NSStackView*)self.colorModes[0]).superview.subviews) (void)v;
      (void)group;
      [self colorTabPressed:(ChipButton*)self.colorTabs[(NSUInteger)tab]];
    });
  }
  if (std::getenv("CSP_DEMO_RADIAL")) {
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 300 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{
      [self showRadialMenu:nil];
    });
  }
  if (std::getenv("CSP_DEMO_HELP")) {
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 300 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{
      [self showHelp:nil];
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
      (void)shot;
      [view layoutSubtreeIfNeeded];
      [view displayIfNeeded];
      NSBitmapImageRep* rep = [view bitmapImageRepForCachingDisplayInRect:view.bounds];
      [view cacheDisplayInRect:view.bounds toBitmapImageRep:rep];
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
      if (const char* hv = std::getenv("CSP_SNAPSHOT_HEADER")) {
        NSView* h = self.headerTitle.superview.superview;
        [h layoutSubtreeIfNeeded];
        NSBitmapImageRep* hr = [h bitmapImageRepForCachingDisplayInRect:h.bounds];
        [h cacheDisplayInRect:h.bounds toBitmapImageRep:hr];
        [[hr representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:
            [NSString stringWithUTF8String:hv] atomically:YES];
      }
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

#pragma mark - Cromo de la ventana

- (ChipButton*)chip:(NSString*)title action:(SEL)action {
  ChipButton* b = [ChipButton buttonWithTitle:title target:self action:action];
  b.translatesAutoresizingMaskIntoConstraints = NO;
  b.chipFontSize = 12;
  b.chipPadding = 10;
  b.accessibilityLabel = title;
  [b.heightAnchor constraintEqualToConstant:28].active = YES;
  return b;
}

- (ChipButton*)tab:(NSString*)title action:(SEL)action {
  ChipButton* b = [self chip:title action:action];
  b.fillColor = NSColor.clearColor;
  b.activeFillColor = ThemeInk();
  b.activeTextColor = NSColor.whiteColor;
  b.chipBorderColor = NSColor.clearColor;
  b.activeBorderColor = NSColor.clearColor;
  b.chipRadius = 8;
  b.accessibilityLabel = title;
  return b;
}

- (ChipButton*)underlineTab:(NSString*)title action:(SEL)action {
  ChipButton* b = [self tab:title action:action];
  b.chipRadius = 0;
  b.chipPadding = 8;
  b.chipFontSize = 13;
  b.activeFillColor = NSColor.clearColor;
  b.activeTextColor = ThemeInk();
  b.fillColor = NSColor.clearColor;
  b.chipBorderColor = NSColor.clearColor;
  b.activeBorderColor = NSColor.clearColor;
  [b.heightAnchor constraintEqualToConstant:34].active = YES;
  NSView* line = [NSView new];
  line.identifier = @"underline";
  line.wantsLayer = YES;
  line.layer.backgroundColor = ThemeAccent().CGColor;
  [line setHidden:YES];
  line.translatesAutoresizingMaskIntoConstraints = NO;
  [b addSubview:line];
  [NSLayoutConstraint activateConstraints:@[
    [line.leadingAnchor constraintEqualToAnchor:b.leadingAnchor constant:6],
    [line.trailingAnchor constraintEqualToAnchor:b.trailingAnchor constant:-6],
    [line.bottomAnchor constraintEqualToAnchor:b.bottomAnchor],
    [line.heightAnchor constraintEqualToConstant:2],
  ]];
  return b;
}

- (void)setTabActive:(NSArray<ChipButton*>*)tabs active:(ChipButton*)active {
  for (ChipButton* b in tabs) {
    b.state = b == active ? NSControlStateValueOn : NSControlStateValueOff;
    [[b.subviews lastObject] setHidden:b != active];
    [b setNeedsDisplay:YES];
  }
}

- (NSButton*)roundIcon:(NSString*)symbol tip:(NSString*)tip action:(SEL)action {
  NSImage* image = [NSImage imageWithSystemSymbolName:symbol accessibilityDescription:tip];
  NSButton* b = [RingButton buttonWithImage:image target:self action:action];
  b.translatesAutoresizingMaskIntoConstraints = NO;
  b.bordered = NO;
  b.imagePosition = NSImageOnly;
  b.toolTip = tip;
  b.accessibilityLabel = tip;
  b.wantsLayer = YES;
  b.layer.backgroundColor = ThemeCard().CGColor;
  b.layer.borderColor = ThemeBorder().CGColor;
  b.layer.borderWidth = 1;
  b.layer.cornerRadius = 17;
  b.contentTintColor = ThemeInk();
  [b.widthAnchor constraintEqualToConstant:34].active = YES;
  [b.heightAnchor constraintEqualToConstant:34].active = YES;
  return b;
}

- (NSTextField*)pill:(NSString*)text bg:(NSColor*)bg fg:(NSColor*)fg size:(CGFloat)size {
  NSTextField* l = [NSTextField labelWithString:text];
  NSFont* font = ThemeFont(size, NSFontWeightSemibold);
  CGFloat tw = ceil([text sizeWithAttributes:@{NSFontAttributeName : font}].width) + 18;
  l.font = font;
  l.textColor = fg;
  l.alignment = NSTextAlignmentCenter;
  l.wantsLayer = YES;
  l.layer.backgroundColor = bg.CGColor;
  l.layer.cornerRadius = 5;
  l.translatesAutoresizingMaskIntoConstraints = NO;
  [l.heightAnchor constraintEqualToConstant:20].active = YES;
  [l.widthAnchor constraintGreaterThanOrEqualToConstant:MAX(40, tw)].active = YES;
  return l;
}

- (NSView*)buildHeader {
  // macOS 27 aplica un efecto de extensión (copia espejada y desenfocada) a
  // los NSStackView que tocan el borde superior de la ventana. La cabecera se
  // compone con restricciones planas para conservar el cromo opaco del prototipo.
  HeaderView* header = [HeaderView new];
  header.translatesAutoresizingMaskIntoConstraints = NO;
  PaperView* hbg = [PaperView new];
  // macOS 27 pinta un material opaco (#E9E8E0) sobre el borde superior, con una
  // forma fija; si el papel del encabezado es de ese mismo tono, desaparece.
  hbg.paperColor = [NSColor colorWithSRGBRed:0.926 green:0.922 blue:0.890 alpha:1];
  [header addSubview:hbg];
  [NSLayoutConstraint activateConstraints:@[
    [hbg.topAnchor constraintEqualToAnchor:header.topAnchor],
    [hbg.bottomAnchor constraintEqualToAnchor:header.bottomAnchor],
    [hbg.leadingAnchor constraintEqualToAnchor:header.leadingAnchor],
    [hbg.trailingAnchor constraintEqualToAnchor:header.trailingAnchor],
  ]];

  NSArray* dotColors = @[ [NSColor colorWithSRGBRed:0.949 green:0.42 blue:0.369 alpha:1],
                          [NSColor colorWithSRGBRed:0.961 green:0.745 blue:0.31 alpha:1],
                          [NSColor colorWithSRGBRed:0.38 green:0.769 blue:0.329 alpha:1] ];
  NSArray* dotActions = @[ @"closeWindow:", @"miniaturizeWindow:", @"zoomWindow:" ];
  NSArray* dotNames = @[ L(@"Cerrar ventana"), L(@"Minimizar"), L(@"Zoom") ];
  NSMutableArray* dots = [NSMutableArray array];
  for (NSUInteger i = 0; i < 3; ++i) {
    NSView* dot = [NSView new];
    dot.wantsLayer = YES;
    dot.layer.backgroundColor = ((NSColor*)dotColors[i]).CGColor;
    dot.layer.cornerRadius = 6;
    dot.translatesAutoresizingMaskIntoConstraints = NO;
    [dot.widthAnchor constraintEqualToConstant:12].active = YES;
    [dot.heightAnchor constraintEqualToConstant:12].active = YES;
    NSButton* hit = [RingButton buttonWithTitle:@"" target:self
                                        action:NSSelectorFromString(dotActions[i])];
    hit.bordered = NO;
    hit.translatesAutoresizingMaskIntoConstraints = NO;
    hit.accessibilityLabel = dotNames[i];
    [dot addSubview:hit];
    [NSLayoutConstraint activateConstraints:@[
      [hit.topAnchor constraintEqualToAnchor:dot.topAnchor],
      [hit.bottomAnchor constraintEqualToAnchor:dot.bottomAnchor],
      [hit.leadingAnchor constraintEqualToAnchor:dot.leadingAnchor],
      [hit.trailingAnchor constraintEqualToAnchor:dot.trailingAnchor],
    ]];
    [header addSubview:dot];
    [dots addObject:dot];
  }

  ChipButton* back = [ChipButton buttonWithTitle:@"‹  Storyboard" target:self
                                          action:@selector(backToStoryboard:)];
  back.translatesAutoresizingMaskIntoConstraints = NO;
  back.chipRadius = 10;
  back.chipPadding = 10;
  back.chipFontSize = 13;
  back.chipTextColor = ThemeMuted();
  back.chipBorderColor = ThemeBorder();
  back.accessibilityLabel = L(@"Volver a Storyboard");
  [back.heightAnchor constraintEqualToConstant:34].active = YES;
  [header addSubview:back];

  NSTextField* tag = [self pill:@"PL 02" bg:ThemeLime() fg:ThemeInk() size:11];
  [header addSubview:tag];

  self.headerTitle = [StripeLabel new];
  self.headerTitle.text = @"El sendero";
  self.headerTitle.font = ThemeSerif(22);
  self.headerTitle.textColor = ThemeInk();
  [self.headerTitle setContentCompressionResistancePriority:999
                                                   forOrientation:NSLayoutConstraintOrientationHorizontal];
  [self.headerTitle setContentHuggingPriority:999
                                       forOrientation:NSLayoutConstraintOrientationHorizontal];
  [header addSubview:self.headerTitle];

  self.headerMeta = [StripeLabel new];
  self.headerMeta.text = @"· La hora dorada · 2400×1800";
  self.headerMeta.font = ThemeFont(12, NSFontWeightRegular);
  self.headerMeta.textColor = ThemeMuted();
  NSLayoutConstraint* metaMin =
      [self.headerMeta.widthAnchor constraintGreaterThanOrEqualToConstant:150];
  metaMin.priority = 750;
  metaMin.active = YES;
  [self.headerMeta setContentCompressionResistancePriority:999
                                                   forOrientation:NSLayoutConstraintOrientationHorizontal];
  [header addSubview:self.headerMeta];

  NSStackView* modes = [[NSStackView alloc] init];
  modes.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  modes.spacing = 2;
  modes.edgeInsets = NSEdgeInsetsMake(3, 3, 3, 3);
  modes.wantsLayer = YES;
  modes.layer.backgroundColor = ThemeBorderSoft().CGColor;
  modes.layer.cornerRadius = 999;
  modes.translatesAutoresizingMaskIntoConstraints = NO;
  for (NSString* name in @[ @"Dibujo", @"Tablero", @"Secuencias", @"Postproducción" ]) {
    ChipButton* tab = [self tab:name action:@selector(modeTab:)];
    tab.chipRadius = 999;
    tab.chipPadding = 12;
    tab.chipFontSize = 13;
    tab.state = [name isEqualToString:@"Dibujo"] ? NSControlStateValueOn : NSControlStateValueOff;
    [tab.heightAnchor constraintEqualToConstant:32].active = YES;
    [tab setContentCompressionResistancePriority:999
                                  forOrientation:NSLayoutConstraintOrientationHorizontal];
    [modes addArrangedSubview:tab];
  }
  [modes setContentHuggingPriority:999 forOrientation:NSLayoutConstraintOrientationHorizontal];
  [modes setContentCompressionResistancePriority:999
                                   forOrientation:NSLayoutConstraintOrientationHorizontal];
  [header addSubview:modes];

  NSStackView* presets = [[NSStackView alloc] init];
  presets.detachesHiddenViews = YES;
  presets.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  presets.spacing = 2;
  presets.edgeInsets = NSEdgeInsetsMake(2, 2, 2, 2);
  presets.wantsLayer = YES;
  presets.layer.backgroundColor = ThemeCard().CGColor;
  presets.layer.borderColor = ThemeBorder().CGColor;
  presets.layer.borderWidth = 1;
  presets.layer.cornerRadius = 10;
  presets.translatesAutoresizingMaskIntoConstraints = NO;
  NSArray* stages = @[ @"Boceto", @"Entintado", @"Color" ];
  for (NSUInteger i = 0; i < stages.count; ++i) {
    ChipButton* b = [self chip:stages[i] action:@selector(stagePreset:)];
    b.tag = (NSInteger)i;
    b.chipRadius = 8;
    b.chipPadding = 10;
    b.chipFontSize = 12;
    [b setContentCompressionResistancePriority:250 forOrientation:NSLayoutConstraintOrientationHorizontal];
    b.chipBorderColor = NSColor.clearColor;
    b.activeBorderColor = NSColor.clearColor;
    [b.heightAnchor constraintEqualToConstant:28].active = YES;
    [presets addArrangedSubview:b];
  }
  NSView* presetsSlot = [NSView new];
  presetsSlot.translatesAutoresizingMaskIntoConstraints = NO;
  presetsSlot.wantsLayer = YES;
  presetsSlot.layer.masksToBounds = YES;
  [presetsSlot addSubview:presets];
  [header addSubview:presetsSlot];

  self.undoButton = [self roundIcon:@"arrow.uturn.backward" tip:L(@"Deshacer (⌘Z)")
                             action:@selector(undo:)];
  [header addSubview:self.undoButton];
  self.redoButton = [self roundIcon:@"arrow.uturn.forward" tip:L(@"Rehacer (⇧⌘Z)")
                             action:@selector(redo:)];
  [header addSubview:self.redoButton];

  ChipButton* focus = [self chip:L(@"Enfoque") action:@selector(toggleFocus:)];
  focus.chipRadius = 10;
  focus.chipPadding = 12;
  focus.chipFontSize = 13;
  focus.bold = YES;
  focus.chipTextColor = ThemeInk();
  focus.chipBorderColor = ThemeInk();
  [focus.heightAnchor constraintEqualToConstant:34].active = YES;
  focus.toolTip = L(@"Modo enfoque · Tab");
  self.focusButton = focus;
  [header addSubview:focus];

  NSView* dot0 = dots[0];
  NSView* dot1 = dots[1];
  NSView* dot2 = dots[2];
  NSLayoutConstraint* tight = [self.headerTitle.trailingAnchor
      constraintLessThanOrEqualToAnchor:modes.leadingAnchor constant:-12];
  tight.priority = NSLayoutPriorityRequired - 1;
  [NSLayoutConstraint activateConstraints:@[
    [dot0.leadingAnchor constraintEqualToAnchor:header.leadingAnchor constant:16],
    [dot0.topAnchor constraintEqualToAnchor:header.topAnchor constant:10],
    [dot1.leadingAnchor constraintEqualToAnchor:dot0.trailingAnchor constant:5],
    [dot1.topAnchor constraintEqualToAnchor:header.topAnchor constant:10],
    [dot2.leadingAnchor constraintEqualToAnchor:dot1.trailingAnchor constant:5],
    [dot2.topAnchor constraintEqualToAnchor:header.topAnchor constant:10],
    [back.leadingAnchor constraintEqualToAnchor:dot2.trailingAnchor constant:12],
    [back.topAnchor constraintEqualToAnchor:header.topAnchor constant:5],

    [self.headerTitle.leadingAnchor constraintEqualToAnchor:back.trailingAnchor constant:14],
    [self.headerTitle.topAnchor constraintEqualToAnchor:header.topAnchor constant:40],
    [self.headerTitle.heightAnchor constraintEqualToConstant:30],
    [self.headerMeta.leadingAnchor constraintEqualToAnchor:self.headerTitle.leadingAnchor],
    [self.headerMeta.topAnchor constraintEqualToAnchor:self.headerTitle.bottomAnchor constant:4],
    [self.headerMeta.widthAnchor constraintLessThanOrEqualToConstant:260],
    tight,
    [modes.topAnchor constraintEqualToAnchor:header.topAnchor constant:40],

    [self.undoButton.leadingAnchor constraintEqualToAnchor:presetsSlot.trailingAnchor constant:14],
    [self.undoButton.topAnchor constraintEqualToAnchor:header.topAnchor constant:40],
    [self.redoButton.leadingAnchor constraintEqualToAnchor:self.undoButton.trailingAnchor constant:14],
    [self.redoButton.topAnchor constraintEqualToAnchor:header.topAnchor constant:40],
    [focus.leadingAnchor constraintEqualToAnchor:self.redoButton.trailingAnchor constant:14],
    [focus.topAnchor constraintEqualToAnchor:header.topAnchor constant:40],
    [focus.trailingAnchor constraintEqualToAnchor:header.trailingAnchor constant:-14],
    [modes.leadingAnchor constraintGreaterThanOrEqualToAnchor:self.headerMeta.trailingAnchor constant:12],
    [modes.leadingAnchor constraintGreaterThanOrEqualToAnchor:self.headerTitle.trailingAnchor constant:12],
  ]];
  NSView* tagSlot = [NSView new];
  tagSlot.translatesAutoresizingMaskIntoConstraints = NO;
  tagSlot.wantsLayer = YES;
  tagSlot.layer.masksToBounds = YES;
  [tagSlot addSubview:tag];
  [header addSubview:tagSlot];
  self.headerTag = tagSlot;
  NSLayoutConstraint* tagFit = [tagSlot.widthAnchor constraintEqualToAnchor:tag.widthAnchor];
  tagFit.priority = 999;
  self.tagConstraints = @[
    [tagSlot.leadingAnchor constraintEqualToAnchor:self.headerTitle.trailingAnchor constant:10],
    [tagSlot.topAnchor constraintEqualToAnchor:header.topAnchor constant:45],
    [tagSlot.heightAnchor constraintEqualToAnchor:tag.heightAnchor],
    [tag.leadingAnchor constraintEqualToAnchor:tagSlot.leadingAnchor],
    [tag.topAnchor constraintEqualToAnchor:tagSlot.topAnchor],
    tagFit,
  ];
  self.headerPresets = presetsSlot;
  // El slot recorta el contenido: al ocultarse mide 0 y la fila derecha se
  // corre, aunque la pila conserve su ancho natural por dentro.
  NSLayoutConstraint* presetsFit = [presetsSlot.widthAnchor constraintEqualToAnchor:presets.widthAnchor];
  presetsFit.priority = 999;
  self.presetsConstraints = @[
    [presetsSlot.leadingAnchor constraintEqualToAnchor:modes.trailingAnchor constant:14],
    [presetsSlot.topAnchor constraintEqualToAnchor:header.topAnchor constant:40],
    [presetsSlot.heightAnchor constraintEqualToAnchor:presets.heightAnchor],
    [presets.leadingAnchor constraintEqualToAnchor:presetsSlot.leadingAnchor],
    [presets.topAnchor constraintEqualToAnchor:presetsSlot.topAnchor],
    presetsFit,
  ];
  [NSLayoutConstraint activateConstraints:self.tagConstraints];
  [NSLayoutConstraint activateConstraints:self.presetsConstraints];
  self.headerModes = modes;
  self.presetsZero = [presetsSlot.widthAnchor constraintEqualToConstant:0];
  self.tagZero = [tagSlot.widthAnchor constraintEqualToConstant:0];
  presetsSlot.hidden = YES;
  tagSlot.hidden = YES;
  self.presetsZero.active = YES;
  self.tagZero.active = YES;
  [presets setContentCompressionResistancePriority:250
                                     forOrientation:NSLayoutConstraintOrientationHorizontal];
  [tag setContentCompressionResistancePriority:250
                                 forOrientation:NSLayoutConstraintOrientationHorizontal];
  [presetsSlot setContentCompressionResistancePriority:250
                                         forOrientation:NSLayoutConstraintOrientationHorizontal];
  [tagSlot setContentCompressionResistancePriority:250
                                     forOrientation:NSLayoutConstraintOrientationHorizontal];
  __weak HeaderView* weakHeader = header;
  header.onLayout = ^(void) {
    if (weakHeader) [weakHeader.window.delegate performSelector:@selector(adaptHeader)];
  };
  [self.headerTitle.superview addSubview:self.headerTitle];
  [self.headerTitle.superview addSubview:self.headerMeta];
  return header;
}

- (NSSlider*)contextSlider:(SEL)action min:(double)min max:(double)max value:(double)value
                    width:(CGFloat)width key:(NSInteger)key {
  NSStackView* holder = [[NSStackView alloc] init];
  holder.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  holder.alignment = NSLayoutAttributeCenterY;
  holder.distribution = NSStackViewDistributionFill;
  holder.spacing = 6;
  NSSlider* s = [NSSlider sliderWithValue:value minValue:min maxValue:max target:self
                                   action:action];
  s.continuous = YES;
  s.translatesAutoresizingMaskIntoConstraints = NO;
  s.accessibilityLabel = key == 0 ? L(@"Tamaño") : key == 2 ? L(@"Opacidad")
                          : key == 3 ? L(@"Flujo") : L(@"Estabilizador");
  [s.widthAnchor constraintEqualToConstant:width].active = YES;
  self.ctxSliders[@(key)] = s;
  [holder addArrangedSubview:s];
  NSTextField* v = [NSTextField labelWithString:@""];
  v.font = ThemeFont(12, NSFontWeightMedium);
  v.textColor = ThemeInk();
  v.alignment = NSTextAlignmentLeft;
  v.translatesAutoresizingMaskIntoConstraints = NO;
  [v.widthAnchor constraintEqualToConstant:40].active = YES;
  self.ctxValues[@(key)] = v;
  [holder addArrangedSubview:v];
  [holder.widthAnchor constraintEqualToConstant:width + 48].active = YES;
  [holder setContentHuggingPriority:999 forOrientation:NSLayoutConstraintOrientationHorizontal];
  [self.contextStack addArrangedSubview:holder];
  return s;
}

- (NSView*)buildContextBar {
  NSStackView* bar = [[NSStackView alloc] init];
  bar.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  bar.alignment = NSLayoutAttributeCenterY;
  bar.spacing = 12;
  bar.edgeInsets = NSEdgeInsetsMake(6, 14, 6, 14);
  bar.wantsLayer = YES;
  bar.layer.backgroundColor = NSColor.whiteColor.CGColor;
  self.contextStack = bar;

  NSView* iconBox = [[NSView alloc] init];
  iconBox.wantsLayer = YES;
  iconBox.layer.backgroundColor = ThemeInk().CGColor;
  iconBox.layer.cornerRadius = 9;
  iconBox.translatesAutoresizingMaskIntoConstraints = NO;
  [iconBox.widthAnchor constraintEqualToConstant:28].active = YES;
  [iconBox.heightAnchor constraintEqualToConstant:28].active = YES;
  self.contextIcon = [[NSImageView alloc] init];
  self.contextIcon.translatesAutoresizingMaskIntoConstraints = NO;
  self.contextIcon.contentTintColor = ThemeLime();
  [iconBox addSubview:self.contextIcon];
  [NSLayoutConstraint activateConstraints:@[
    [self.contextIcon.centerXAnchor constraintEqualToAnchor:iconBox.centerXAnchor],
    [self.contextIcon.centerYAnchor constraintEqualToAnchor:iconBox.centerYAnchor],
    [self.contextIcon.widthAnchor constraintEqualToConstant:15],
    [self.contextIcon.heightAnchor constraintEqualToConstant:15],
  ]];
  [bar addArrangedSubview:iconBox];

  self.contextTool = [NSTextField labelWithString:L(@"Pincel")];
  self.contextTool.font = ThemeFont(13, NSFontWeightMedium);
  self.contextTool.textColor = ThemeInk();
  [bar addArrangedSubview:self.contextTool];
  self.contextBrush = [NSTextField labelWithString:@"· gouache"];
  self.contextBrush.font = ThemeFont(13, NSFontWeightRegular);
  self.contextBrush.textColor = ThemeMuted();
  [bar addArrangedSubview:self.contextBrush];

  [bar addArrangedSubview:[self barDivider]];

  [bar addArrangedSubview:[self barLabel:@"Tamaño"]];
  [self contextSlider:@selector(quickSizeChanged:) min:0.5 max:400 value:18 width:84 key:0];
  [bar addArrangedSubview:[self barLabel:@"Opacidad"]];
  [self contextSlider:@selector(opacityChanged:) min:0.01 max:1 value:1 width:70 key:2];
  [bar addArrangedSubview:[self barLabel:@"Flujo"]];
  [self contextSlider:@selector(flowChanged:) min:0.02 max:1 value:1 width:60 key:3];
  [bar addArrangedSubview:[self barLabel:@"Estabilizador"]];
  [self contextSlider:@selector(smoothingChanged:) min:0 max:0.95 value:0.35 width:60 key:5];

  NSTextField* blendLabel = [self barLabel:@"Fusión"];
  [bar addArrangedSubview:blendLabel];
  NSPopUpButton* blend = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(0, 0, 112, 28) pullsDown:NO];
  [blend addItemsWithTitles:@[ @"Normal", @"Multiplicar", @"Trama", @"Superponer", @"Color",
                               @"Detrás" ]];
  blend.font = ThemeFont(12, NSFontWeightRegular);
  blend.target = self;
  blend.action = @selector(brushBlendChanged:);
  blend.accessibilityLabel = L(@"Modo de fusión del pincel");
  blend.translatesAutoresizingMaskIntoConstraints = NO;
  [blend.heightAnchor constraintEqualToConstant:28].active = YES;
  [bar addArrangedSubview:blend];

  [bar addArrangedSubview:[self barDivider]];

  self.pressureToggle = [self chip:L(@"Presión") action:@selector(togglePressure:)];
  self.pressureToggle.chipRadius = 999;
  self.pressureToggle.fillColor = ThemeCard();
  self.pressureToggle.chipTextColor = ThemeInk();
  self.pressureToggle.activeFillColor = ThemeAccentTint();
  self.pressureToggle.activeTextColor = ThemeAccent();
  self.pressureToggle.activeBorderColor = ThemeAccentBorder();
  [bar addArrangedSubview:self.pressureToggle];
  self.symToggle = [self chip:L(@"Simetría") action:@selector(toggleSymmetry:)];
  self.symToggle.chipRadius = 999;
  self.symToggle.fillColor = ThemeCard();
  self.symToggle.chipTextColor = ThemeInk();
  self.symToggle.activeFillColor = ThemeAccentTint();
  self.symToggle.activeTextColor = ThemeAccent();
  self.symToggle.activeBorderColor = ThemeAccentBorder();
  [bar addArrangedSubview:self.symToggle];
  self.guideToggle = [self chip:L(@"Guías") action:@selector(toggleGuides:)];
  self.guideToggle.chipRadius = 999;
  self.guideToggle.fillColor = ThemeCard();
  self.guideToggle.chipTextColor = ThemeInk();
  self.guideToggle.activeFillColor = ThemeAccentTint();
  self.guideToggle.activeTextColor = ThemeAccent();
  self.guideToggle.activeBorderColor = ThemeAccentBorder();
  [bar addArrangedSubview:self.guideToggle];
  self.refToggle = [self chip:L(@"Referencia") action:@selector(toggleReference:)];
  self.refToggle.chipRadius = 999;
  self.refToggle.fillColor = ThemeCard();
  self.refToggle.chipTextColor = ThemeInk();
  self.refToggle.activeFillColor = ThemeAccentTint();
  self.refToggle.activeTextColor = ThemeAccent();
  self.refToggle.activeBorderColor = ThemeAccentBorder();
  [bar addArrangedSubview:self.refToggle];

  NSView* filler = [NSView new];
  [filler setContentHuggingPriority:1 forOrientation:NSLayoutConstraintOrientationHorizontal];
  [bar addArrangedSubview:filler];
  self.status = [NSTextField labelWithString:L(@"listo")];
  self.status.font = ThemeFont(11, NSFontWeightRegular);
  self.status.textColor = ThemeMuted();
  self.status.lineBreakMode = NSLineBreakByTruncatingTail;
  [self.status setContentCompressionResistancePriority:1
                                              forOrientation:NSLayoutConstraintOrientationHorizontal];
  [bar addArrangedSubview:self.status];

  return bar;
}

- (NSTextField*)barLabel:(NSString*)text {
  NSTextField* l = [NSTextField labelWithString:text];
  l.font = ThemeFont(12, NSFontWeightRegular);
  l.textColor = ThemeInk();
  return l;
}

- (NSView*)barDivider {
  NSView* v = [NSView new];
  v.wantsLayer = YES;
  v.layer.backgroundColor = ThemeBorder().CGColor;
  v.translatesAutoresizingMaskIntoConstraints = NO;
  [v.widthAnchor constraintEqualToConstant:1].active = YES;
  [v.heightAnchor constraintEqualToConstant:22].active = YES;
  return v;
}

- (NSView*)buildRailCard {
  NSView* card = [[NSView alloc] init];
  ThemeCard(card, 18);
  card.translatesAutoresizingMaskIntoConstraints = NO;

  self.railStack = [[NSStackView alloc] init];
  self.railStack.orientation = NSUserInterfaceLayoutOrientationVertical;
  self.railStack.alignment = NSLayoutAttributeCenterX;
  self.railStack.spacing = 2;
  self.railStack.edgeInsets = NSEdgeInsetsMake(8, 0, 8, 0);
  self.railStack.translatesAutoresizingMaskIntoConstraints = NO;
  [card addSubview:self.railStack];
  [NSLayoutConstraint activateConstraints:@[
    [self.railStack.topAnchor constraintEqualToAnchor:card.topAnchor],
    [self.railStack.leadingAnchor constraintEqualToAnchor:card.leadingAnchor],
    [self.railStack.trailingAnchor constraintEqualToAnchor:card.trailingAnchor],
  ]];

  NSArray* tools = @[
    @[ @"rectangle.dashed", @"Seleccionar", @"V", @(CanvasToolSelectRect), @0 ],
    @[ @"hand.raised", @"Mover", @"M", @(-7), @0 ],
    @[ @"arrow.up.and.down.and.arrow.left.and.right", @"Transformar", @"T", @(CanvasToolTransform), @0 ],
    @[ @"lasso", @"Lazo", @"L", @(CanvasToolLasso), @0 ],
    @[ @"wand.and.stars", @"Varita mágica", @"W", @(CanvasToolWand), @1 ],
    @[ @"pencil", @"Lápiz", @"P", @(CanvasToolPencil), @1 ],
    @[ @"paintbrush.pointed.fill", @"Pincel", @"B", @(CanvasToolBrush), @0 ],
    @[ @"pencil.tip", @"Tinta", @"N", @(-8), @0 ],
    @[ @"aqi.medium", @"Aerógrafo", @"A", @(-9), @0 ],
    @[ @"drop", @"Difuminar", @"S", @(-10), @0 ],
    @[ @"eraser", @"Borrador", @"E", @(CanvasToolEraser), @0 ],
    @[ @"paintbucket", @"Relleno", @"G", @(CanvasToolFill), @1 ],
    @[ @"circle.lefthalf.filled", @"Degradado", @"⇧G", @(-5), @0 ],
    @[ @"square.on.circle", @"Formas", @"U", @(CanvasToolRect), @1 ],
    @[ @"ruler", @"Regla y perspectiva", @"R", @(-2), @0 ],
    @[ @"textformat", @"Texto", @"X", @(-4), @1 ],
    @[ @"eyedropper", @"Cuentagotas", @"I", @(CanvasToolPicker), @0 ],
    @[ @"hand.raised.fill", @"Mano", @"H", @(CanvasToolHand), @1 ],
    @[ @"magnifyingglass", @"Zoom", @"Z", @(-3), @0 ],
    @[ @"camera", @"Cámara", @"C", @(-6), @1 ],
  ];
  self.toolButtons = [NSMutableArray array];
  for (NSArray* item in tools) {
    if ([item[4] integerValue] == 1) {
      NSView* sep = [NSView new];
      sep.wantsLayer = YES;
      sep.layer.backgroundColor = ThemeBorderSoft().CGColor;
      sep.translatesAutoresizingMaskIntoConstraints = NO;
      [sep.widthAnchor constraintEqualToConstant:26].active = YES;
      [sep.heightAnchor constraintEqualToConstant:1].active = YES;
      [self.railStack addArrangedSubview:sep];
      NSView* pad = [NSView new];
      [pad.heightAnchor constraintEqualToConstant:3].active = YES;
      [self.railStack addArrangedSubview:pad];
    }
    NSImage* image = [NSImage imageWithSystemSymbolName:item[0] accessibilityDescription:item[1]];
    ToolButton* b = [[ToolButton alloc] initWithFrame:NSMakeRect(0, 0, 38, 31)];
    b.image = image;
    b.tag = [item[3] integerValue];
    b.keyText = item[2];
    b.toolTip = [NSString stringWithFormat:@"%@ · %@", item[1], item[2]];
    b.accessibilityLabel = item[1];
    b.target = self;
    b.action = @selector(railPressed:);
    b.contentTintColor = ThemeInk();
    b.translatesAutoresizingMaskIntoConstraints = NO;
    [b.widthAnchor constraintEqualToConstant:38].active = YES;
    [b.heightAnchor constraintEqualToConstant:31].active = YES;
    [self.railStack addArrangedSubview:b];
    if (b.tag >= 0) [self.toolButtons addObject:b];
  }
  NSView* filler = [NSView new];
  [filler setContentHuggingPriority:1 forOrientation:NSLayoutConstraintOrientationVertical];
  [self.railStack addArrangedSubview:filler];
  ToolButton* fit = [[ToolButton alloc] initWithFrame:NSMakeRect(0, 0, 38, 31)];
  fit.image = [NSImage imageWithSystemSymbolName:@"arrow.up.left.and.arrow.down.right"
                        accessibilityDescription:L(@"Ajustar")];
  fit.keyText = @"⌘0";
  fit.toolTip = L(@"Ajustar (⌘0)");
  fit.accessibilityLabel = L(@"Ajustar");
  fit.target = self;
  fit.action = @selector(fitToWindow:);
  fit.contentTintColor = ThemeInk();
  fit.translatesAutoresizingMaskIntoConstraints = NO;
  [fit.widthAnchor constraintEqualToConstant:38].active = YES;
  [fit.heightAnchor constraintEqualToConstant:31].active = YES;
  [self.railStack addArrangedSubview:fit];
  return card;
}

- (NSView*)buildLeftCard {
  NSView* card = [[NSView alloc] init];
  ThemeCard(card, 18);
  card.translatesAutoresizingMaskIntoConstraints = NO;

  NSStackView* col = [[NSStackView alloc] init];
  col.orientation = NSUserInterfaceLayoutOrientationVertical;
  col.spacing = 0;
  col.edgeInsets = NSEdgeInsetsMake(6, 10, 10, 10);
  col.translatesAutoresizingMaskIntoConstraints = NO;
  [card addSubview:col];
  [NSLayoutConstraint activateConstraints:@[
    [col.topAnchor constraintEqualToAnchor:card.topAnchor],
    [col.bottomAnchor constraintEqualToAnchor:card.bottomAnchor],
    [col.leadingAnchor constraintEqualToAnchor:card.leadingAnchor],
    [col.trailingAnchor constraintEqualToAnchor:card.trailingAnchor],
  ]];

  NSStackView* tabs = [[NSStackView alloc] init];
  tabs.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  tabs.spacing = 4;
  tabs.edgeInsets = NSEdgeInsetsMake(2, 0, 8, 0);
  self.leftBrushesTab = [self underlineTab:L(@"Pinceles") action:@selector(leftTabPressed:)];
  self.leftBrushesTab.tag = 0;
  self.leftBrushesTab.state = NSControlStateValueOn;
  [self.leftBrushesTab.subviews.lastObject setHidden:NO];
  [self.leftBrushesTab.widthAnchor constraintEqualToConstant:110].active = YES;
  self.leftAdjustTab = [self underlineTab:L(@"Ajustes") action:@selector(leftTabPressed:)];
  self.leftAdjustTab.tag = 1;
  [self.leftAdjustTab.widthAnchor constraintEqualToConstant:110].active = YES;
  [tabs addArrangedSubview:self.leftBrushesTab];
  [tabs addArrangedSubview:self.leftAdjustTab];
  [col addArrangedSubview:tabs];
  [col addArrangedSubview:Hairline()];

  self.brushPane = [self buildBrushPane];
  [col addArrangedSubview:self.brushPane];
  self.adjustPane = [self buildInspector];
  self.adjustPane.hidden = YES;
  [col addArrangedSubview:self.adjustPane];
  return card;
}

- (NSView*)buildBrushPane {
  NSView* pane = [[NSView alloc] init];
  pane.translatesAutoresizingMaskIntoConstraints = NO;

  NSStackView* cap = [[NSStackView alloc] init];
  cap.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  NSTextField* t = [NSTextField labelWithString:L(@"ACCESO RÁPIDO")];
  t.font = ThemeFont(11, NSFontWeightSemibold);
  t.textColor = ThemeInk();
  [cap addArrangedSubview:t];
  NSView* fill = [NSView new];
  [fill setContentHuggingPriority:1 forOrientation:NSLayoutConstraintOrientationHorizontal];
  [cap addArrangedSubview:fill];
  NSTextField* hint = [NSTextField labelWithString:L(@"clic derecho = menú radial")];
  hint.font = ThemeFont(10, NSFontWeightRegular);
  hint.textColor = ThemeMuted();
  [cap addArrangedSubview:hint];
  cap.translatesAutoresizingMaskIntoConstraints = NO;
  [pane addSubview:cap];

  NSStackView* favs = [[NSStackView alloc] init];
  favs.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  favs.spacing = 4;
  favs.distribution = NSStackViewDistributionFillEqually;
  self.brushFavs = favs;
  favs.translatesAutoresizingMaskIntoConstraints = NO;
  [pane addSubview:favs];
  [favs.widthAnchor constraintEqualToConstant:252].active = YES;
  [favs.heightAnchor constraintEqualToConstant:38].active = YES;

  self.brushCats = [[NSStackView alloc] init];
  self.brushCats.orientation = NSUserInterfaceLayoutOrientationVertical;
  self.brushCats.alignment = NSLayoutAttributeLeading;
  self.brushCats.spacing = 4;
  self.brushCats.translatesAutoresizingMaskIntoConstraints = NO;
  [pane addSubview:self.brushCats];

  NSScrollView* scroll = [[NSScrollView alloc] init];
  scroll.hasVerticalScroller = YES;
  scroll.autohidesScrollers = YES;
  scroll.scrollerStyle = NSScrollerStyleOverlay;
  scroll.drawsBackground = NO;
  scroll.translatesAutoresizingMaskIntoConstraints = NO;
  [pane addSubview:scroll];

  FlippedView* doc = [[FlippedView alloc] initWithFrame:NSMakeRect(0, 0, 248, 200)];
  doc.translatesAutoresizingMaskIntoConstraints = NO;
  self.brushList = [[NSStackView alloc] init];
  self.brushList.orientation = NSUserInterfaceLayoutOrientationVertical;
  self.brushList.alignment = NSLayoutAttributeWidth;
  self.brushList.spacing = 4;
  self.brushList.edgeInsets = NSEdgeInsetsMake(2, 0, 6, 0);
  self.brushList.translatesAutoresizingMaskIntoConstraints = NO;
  [doc addSubview:self.brushList];
  [NSLayoutConstraint activateConstraints:@[
    [self.brushList.topAnchor constraintEqualToAnchor:doc.topAnchor],
    [self.brushList.leadingAnchor constraintEqualToAnchor:doc.leadingAnchor],
    [self.brushList.trailingAnchor constraintEqualToAnchor:doc.trailingAnchor],
    [doc.widthAnchor constraintEqualToConstant:252],
  ]];
  scroll.documentView = doc;

  FadeView* fade = [[FadeView alloc] init];
  fade.translatesAutoresizingMaskIntoConstraints = NO;
  [pane addSubview:fade];

  NSStackView* foot = [[NSStackView alloc] init];
  foot.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  foot.spacing = 4;
  NSButton* save = [self textButton:L(@"Guardar…") action:@selector(savePreset:)];
  save.font = ThemeFont(11, NSFontWeightRegular);
  self.presetDelete = [self textButton:L(@"Eliminar") action:@selector(deletePreset:)];
  self.presetDelete.font = ThemeFont(11, NSFontWeightRegular);
  [foot addArrangedSubview:save];
  [foot addArrangedSubview:self.presetDelete];
  foot.translatesAutoresizingMaskIntoConstraints = NO;
  [pane addSubview:foot];
  [NSLayoutConstraint activateConstraints:@[
    [cap.topAnchor constraintEqualToAnchor:pane.topAnchor],
    [cap.leadingAnchor constraintEqualToAnchor:pane.leadingAnchor],
    [cap.trailingAnchor constraintEqualToAnchor:pane.trailingAnchor],
    [favs.topAnchor constraintEqualToAnchor:cap.bottomAnchor constant:8],
    [favs.leadingAnchor constraintEqualToAnchor:pane.leadingAnchor],
    [self.brushCats.topAnchor constraintEqualToAnchor:favs.bottomAnchor constant:8],
    [self.brushCats.leadingAnchor constraintEqualToAnchor:pane.leadingAnchor],
    [scroll.topAnchor constraintEqualToAnchor:self.brushCats.bottomAnchor constant:8],
    [scroll.leadingAnchor constraintEqualToAnchor:pane.leadingAnchor],
    [scroll.trailingAnchor constraintEqualToAnchor:pane.trailingAnchor],
    [scroll.bottomAnchor constraintEqualToAnchor:foot.topAnchor constant:-6],
    [scroll.heightAnchor constraintGreaterThanOrEqualToConstant:80],
    [foot.leadingAnchor constraintEqualToAnchor:pane.leadingAnchor],
    [foot.bottomAnchor constraintEqualToAnchor:pane.bottomAnchor constant:-8],
    [fade.leadingAnchor constraintEqualToAnchor:pane.leadingAnchor],
    [fade.trailingAnchor constraintEqualToAnchor:pane.trailingAnchor],
    [fade.bottomAnchor constraintEqualToAnchor:scroll.bottomAnchor],
    [fade.heightAnchor constraintEqualToConstant:24],
  ]];

  [self rebuildBrushCategories];
  [self reloadBrushPanel];
  return pane;
}

- (NSView*)buildAdjustPane {
  NSView* pane = [[NSView alloc] init];
  pane.translatesAutoresizingMaskIntoConstraints = NO;
  NSScrollView* scroll = [[NSScrollView alloc] init];
  scroll.hasVerticalScroller = YES;
  scroll.autohidesScrollers = YES;
  scroll.scrollerStyle = NSScrollerStyleOverlay;
  scroll.drawsBackground = NO;
  scroll.translatesAutoresizingMaskIntoConstraints = NO;
  [pane addSubview:scroll];
  [NSLayoutConstraint activateConstraints:@[
    [scroll.topAnchor constraintEqualToAnchor:pane.topAnchor],
    [scroll.bottomAnchor constraintEqualToAnchor:pane.bottomAnchor],
    [scroll.leadingAnchor constraintEqualToAnchor:pane.leadingAnchor],
    [scroll.trailingAnchor constraintEqualToAnchor:pane.trailingAnchor],
  ]];
  self.inspectorScroll = scroll;
  return pane;
}

- (NSView*)buildCanvasCard {
  NSView* card = [[NSView alloc] init];
  card.wantsLayer = YES;
  card.layer.backgroundColor = ThemeWorkspace().CGColor;
  card.layer.borderColor = ThemeBorder().CGColor;
  card.layer.borderWidth = 1;
  card.layer.cornerRadius = 20;
  card.layer.masksToBounds = YES;
  card.translatesAutoresizingMaskIntoConstraints = NO;

  self.canvas.translatesAutoresizingMaskIntoConstraints = NO;
  [card addSubview:self.canvas];
  [NSLayoutConstraint activateConstraints:@[
    [self.canvas.topAnchor constraintEqualToAnchor:card.topAnchor],
    [self.canvas.bottomAnchor constraintEqualToAnchor:card.bottomAnchor],
    [self.canvas.leadingAnchor constraintEqualToAnchor:card.leadingAnchor],
    [self.canvas.trailingAnchor constraintEqualToAnchor:card.trailingAnchor],
  ]];

  NSStackView* hud = [[NSStackView alloc] init];
  hud.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  hud.alignment = NSLayoutAttributeCenterY;
  hud.spacing = 6;
  hud.translatesAutoresizingMaskIntoConstraints = NO;
  [card addSubview:hud positioned:NSWindowAbove relativeTo:self.canvas];

  NSTextField* badge = [self pill:L(@"LIENZO") bg:NSColor.whiteColor fg:ThemeInk() size:10];
  [hud addArrangedSubview:badge];

  self.activeLayerLabel = [self pill:L(@"Capa activa: Color") bg:[NSColor colorWithWhite:0.11 alpha:0.82]
                                 fg:NSColor.whiteColor size:11];
  [hud addArrangedSubview:self.activeLayerLabel];

  NSTextField* hint = [self pill:L(@"Espacio: mover · Alt: cuentagotas")
                             bg:[NSColor colorWithWhite:1 alpha:0.8] fg:ThemeInkSoft() size:11];
  hint.lineBreakMode = NSLineBreakByClipping;
  [hint setContentCompressionResistancePriority:250
                                  forOrientation:NSLayoutConstraintOrientationHorizontal];
  [hud addArrangedSubview:hint];
  [NSLayoutConstraint activateConstraints:@[
    [hud.leadingAnchor constraintEqualToAnchor:card.leadingAnchor constant:18],
    [hud.topAnchor constraintEqualToAnchor:card.topAnchor constant:16],
    [hud.trailingAnchor constraintLessThanOrEqualToAnchor:card.trailingAnchor constant:-18],
  ]];

  // Barra de vista flotante.
  NSStackView* viewBar = [[NSStackView alloc] init];
  viewBar.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  viewBar.spacing = 2;
  viewBar.edgeInsets = NSEdgeInsetsMake(4, 4, 4, 4);
  viewBar.wantsLayer = YES;
  viewBar.layer.backgroundColor = NSColor.whiteColor.CGColor;
  viewBar.layer.borderColor = ThemeBorder().CGColor;
  viewBar.layer.borderWidth = 1;
  viewBar.layer.cornerRadius = 14;
  viewBar.translatesAutoresizingMaskIntoConstraints = NO;
  [card addSubview:viewBar];
  [NSLayoutConstraint activateConstraints:@[
    [viewBar.leadingAnchor constraintEqualToAnchor:card.leadingAnchor constant:12],
    [viewBar.bottomAnchor constraintEqualToAnchor:card.bottomAnchor constant:-12],
  ]];

  NSArray* viewDefs = @[
    @[ @"−", L(@"Alejar"), @"zoomOut:" ],
    @[ @"+", L(@"Acercar"), @"zoomIn:" ],
  ];
  ChipButton* minus = nil;
  for (NSArray* d in viewDefs) {
    ChipButton* b = [ChipButton buttonWithTitle:d[0] target:self action:NSSelectorFromString(d[2])];
    b.translatesAutoresizingMaskIntoConstraints = NO;
    b.chipRadius = 9;
    b.chipFontSize = 16;
    b.chipPadding = 0;
    b.chipBorderColor = NSColor.clearColor;
    b.activeBorderColor = NSColor.clearColor;
    b.accessibilityLabel = d[1];
    [b.widthAnchor constraintEqualToConstant:32].active = YES;
    [b.heightAnchor constraintEqualToConstant:32].active = YES;
    [viewBar addArrangedSubview:b];
    if (!minus) minus = b;
  }
  self.zoomLabel = [NSTextField labelWithString:@"100 %"];
  self.zoomLabel.font = ThemeFont(12, NSFontWeightRegular);
  self.zoomLabel.alignment = NSTextAlignmentCenter;
  [self.zoomLabel.widthAnchor constraintEqualToConstant:46].active = YES;
  [viewBar addArrangedSubview:self.zoomLabel];

  NSView* div = [NSView new];
  div.wantsLayer = YES;
  div.layer.backgroundColor = ThemeBorder().CGColor;
  div.translatesAutoresizingMaskIntoConstraints = NO;
  [div.widthAnchor constraintEqualToConstant:1].active = YES;
  [div.heightAnchor constraintEqualToConstant:20].active = YES;
  [viewBar addArrangedSubview:div];

  NSImage* rotateImg = [NSImage imageWithSystemSymbolName:@"arrow.clockwise"
                                accessibilityDescription:L(@"Rotar lienzo 15°")];
  NSButton* rotate = [RingButton buttonWithImage:rotateImg target:self action:@selector(rotateView:)];
  rotate.translatesAutoresizingMaskIntoConstraints = NO;
  rotate.bordered = NO;
  rotate.contentTintColor = ThemeInk();
  rotate.accessibilityLabel = L(@"Rotar lienzo 15°");
  rotate.toolTip = L(@"Rotar · R");
  [rotate.widthAnchor constraintEqualToConstant:32].active = YES;
  [rotate.heightAnchor constraintEqualToConstant:32].active = YES;
  [viewBar addArrangedSubview:rotate];

  self.rotationLabel = [NSTextField labelWithString:@"0°"];
  self.rotationLabel.font = ThemeFont(12, NSFontWeightRegular);
  self.rotationLabel.alignment = NSTextAlignmentCenter;
  [self.rotationLabel.widthAnchor constraintEqualToConstant:32].active = YES;
  [viewBar addArrangedSubview:self.rotationLabel];

  NSImage* flipImg = [NSImage imageWithSystemSymbolName:@"arrow.left.and.right"
                               accessibilityDescription:L(@"Voltear vista")];
  NSButton* flip = [RingButton buttonWithImage:flipImg target:self action:@selector(flipView:)];
  flip.translatesAutoresizingMaskIntoConstraints = NO;
  flip.bordered = NO;
  flip.contentTintColor = ThemeInk();
  flip.accessibilityLabel = L(@"Voltear vista");
  flip.toolTip = L(@"Voltear vista · H");
  [flip.widthAnchor constraintEqualToConstant:32].active = YES;
  [flip.heightAnchor constraintEqualToConstant:32].active = YES;
  [viewBar addArrangedSubview:flip];

  ChipButton* fit = [ChipButton buttonWithTitle:L(@"Ajustar") target:self action:@selector(fitToWindow:)];
  fit.translatesAutoresizingMaskIntoConstraints = NO;
  fit.chipRadius = 9;
  fit.chipFontSize = 12;
  fit.chipPadding = 8;
  fit.chipBorderColor = NSColor.clearColor;
  fit.activeBorderColor = NSColor.clearColor;
  [fit.heightAnchor constraintEqualToConstant:32].active = YES;
  [viewBar addArrangedSubview:fit];

  ChipButton* radial = [ChipButton buttonWithTitle:L(@"Menú radial") target:self
                                           action:@selector(showRadialMenu:)];
  radial.showsWheel = YES;
  radial.chipPadding = 10;
  radial.translatesAutoresizingMaskIntoConstraints = NO;
  radial.chipRadius = 999;
  radial.chipFontSize = 13;
  radial.bold = YES;
  radial.chipPadding = 14;
  radial.fillColor = ThemeInk();
  radial.activeFillColor = ThemeInk();
  radial.chipTextColor = NSColor.whiteColor;
  radial.activeTextColor = NSColor.whiteColor;
  radial.chipBorderColor = NSColor.clearColor;
  radial.activeBorderColor = NSColor.clearColor;
  [radial.heightAnchor constraintEqualToConstant:40].active = YES;
  [card addSubview:radial];
  self.radialButton = radial;
  [NSLayoutConstraint activateConstraints:@[
    [radial.trailingAnchor constraintEqualToAnchor:card.trailingAnchor constant:-12],
    [radial.bottomAnchor constraintEqualToAnchor:card.bottomAnchor constant:-12],
  ]];
  return card;
}

- (NSView*)buildRightColumn {
  NSView* col = [[NSView alloc] init];
  col.translatesAutoresizingMaskIntoConstraints = NO;
  NSStackView* stack = [[NSStackView alloc] init];
  stack.orientation = NSUserInterfaceLayoutOrientationVertical;
  stack.spacing = 8;
  stack.translatesAutoresizingMaskIntoConstraints = NO;
  [col addSubview:stack];
  [NSLayoutConstraint activateConstraints:@[
    [stack.topAnchor constraintEqualToAnchor:col.topAnchor],
    [stack.bottomAnchor constraintEqualToAnchor:col.bottomAnchor],
    [stack.leadingAnchor constraintEqualToAnchor:col.leadingAnchor],
    [stack.trailingAnchor constraintEqualToAnchor:col.trailingAnchor],
  ]];

  NSView* color = [self buildColorCard];
  self.colorCard = color;
  [stack addArrangedSubview:color];

  NSView* panels = [[NSView alloc] init];
  ThemeCard(panels, 18);
  panels.translatesAutoresizingMaskIntoConstraints = NO;
  [stack addArrangedSubview:panels];

  NSStackView* tabs = [[NSStackView alloc] init];
  tabs.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  tabs.spacing = 2;
  tabs.edgeInsets = NSEdgeInsetsMake(6, 8, 0, 8);
  tabs.translatesAutoresizingMaskIntoConstraints = NO;
  [panels addSubview:tabs];
  self.tabLayers = [self underlineTab:L(@"Capas") action:@selector(rightTabPressed:)];
  self.tabLayers.tag = 0;
  self.tabLayers.state = NSControlStateValueOn;
  [self.tabLayers.subviews.lastObject setHidden:NO];
  self.tabHistory = [self underlineTab:L(@"Historial") action:@selector(rightTabPressed:)];
  self.tabHistory.tag = 1;
  self.tabNav = [self underlineTab:L(@"Navegador") action:@selector(rightTabPressed:)];
  self.tabNav.tag = 2;
  [tabs addArrangedSubview:self.tabLayers];
  [tabs addArrangedSubview:self.tabHistory];
  [tabs addArrangedSubview:self.tabNav];

  NSView* rule = Hairline();
  [panels addSubview:rule];
  [NSLayoutConstraint activateConstraints:@[
    [tabs.topAnchor constraintEqualToAnchor:panels.topAnchor],
    [tabs.leadingAnchor constraintEqualToAnchor:panels.leadingAnchor],
    [tabs.trailingAnchor constraintEqualToAnchor:panels.trailingAnchor],
    [rule.topAnchor constraintEqualToAnchor:tabs.bottomAnchor constant:6],
    [rule.leadingAnchor constraintEqualToAnchor:panels.leadingAnchor],
    [rule.trailingAnchor constraintEqualToAnchor:panels.trailingAnchor],
  ]];

  NSView* host = [[NSView alloc] init];
  host.translatesAutoresizingMaskIntoConstraints = NO;
  [panels addSubview:host];
  [NSLayoutConstraint activateConstraints:@[
    [host.topAnchor constraintEqualToAnchor:rule.bottomAnchor],
    [host.bottomAnchor constraintEqualToAnchor:panels.bottomAnchor],
    [host.leadingAnchor constraintEqualToAnchor:panels.leadingAnchor],
    [host.trailingAnchor constraintEqualToAnchor:panels.trailingAnchor],
  ]];

  self.layersPane = [self buildLayersPane];
  [host addSubview:self.layersPane];
  self.historyPane = [self buildHistoryPane];
  self.historyPane.hidden = YES;
  [host addSubview:self.historyPane];
  self.navPane = [self buildNavPane];
  self.navPane.hidden = YES;
  [host addSubview:self.navPane];
  for (NSView* v in @[ self.layersPane, self.historyPane, self.navPane ]) {
    v.translatesAutoresizingMaskIntoConstraints = NO;
    [NSLayoutConstraint activateConstraints:@[
      [v.topAnchor constraintEqualToAnchor:host.topAnchor],
      [v.bottomAnchor constraintEqualToAnchor:host.bottomAnchor],
      [v.leadingAnchor constraintEqualToAnchor:host.leadingAnchor],
      [v.trailingAnchor constraintEqualToAnchor:host.trailingAnchor],
    ]];
  }
  return col;
}

- (NSView*)buildColorCard {
  NSView* card = [[NSView alloc] init];
  ThemeCard(card, 18);
  card.translatesAutoresizingMaskIntoConstraints = NO;
  NSStackView* col = [[NSStackView alloc] init];
  col.orientation = NSUserInterfaceLayoutOrientationVertical;
  col.spacing = 8;
  col.edgeInsets = NSEdgeInsetsMake(10, 12, 10, 12);
  col.translatesAutoresizingMaskIntoConstraints = NO;
  [card addSubview:col];
  [NSLayoutConstraint activateConstraints:@[
    [col.topAnchor constraintEqualToAnchor:card.topAnchor],
    [col.bottomAnchor constraintEqualToAnchor:card.bottomAnchor],
    [col.leadingAnchor constraintEqualToAnchor:card.leadingAnchor],
    [col.trailingAnchor constraintEqualToAnchor:card.trailingAnchor],
  ]];

  NSStackView* head = [[NSStackView alloc] init];
  head.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  head.spacing = 4;
  NSTextField* title = [NSTextField labelWithString:L(@"COLOR")];
  title.font = ThemeFont(11, NSFontWeightSemibold);
  title.textColor = ThemeInk();
  [head addArrangedSubview:title];
  NSView* fill = [NSView new];
  [fill setContentHuggingPriority:1 forOrientation:NSLayoutConstraintOrientationHorizontal];
  [head addArrangedSubview:fill];
  self.colorTabs = [NSMutableArray array];
  NSArray* colorTabs = @[ L(@"Rueda"), L(@"Mezcla"), L(@"Armonía") ];
  for (NSUInteger t = 0; t < colorTabs.count; ++t) {
    ChipButton* b = [self tab:colorTabs[t] action:@selector(colorTabPressed:)];
    b.tag = (NSInteger)t;
    b.state = t == 0 ? NSControlStateValueOn : NSControlStateValueOff;
    [self.colorTabs addObject:b];
    b.chipFontSize = 11;
    b.chipPadding = 8;
    b.chipRadius = 999;
    [b.heightAnchor constraintEqualToConstant:22].active = YES;
    [head addArrangedSubview:b];
  }
  [col addArrangedSubview:head];

  NSStackView* body = [[NSStackView alloc] init];
  body.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  body.spacing = 12;
  [col addArrangedSubview:body];
  self.colorModes = [NSMutableArray arrayWithObject:body];

  self.wheel = [[ColorWheel alloc] initWithFrame:NSMakeRect(0, 0, 112, 112)];
  __weak AppDelegate* weakWheel = self;
  self.wheel.onHue = ^(CGFloat hue) { [weakWheel huePicked:hue]; };
  [self.wheel.widthAnchor constraintEqualToConstant:112].active = YES;
  [self.wheel.heightAnchor constraintEqualToConstant:112].active = YES;
  [body addArrangedSubview:self.wheel];

  NSStackView* side = [[NSStackView alloc] init];
  side.orientation = NSUserInterfaceLayoutOrientationVertical;
  side.spacing = 6;
  [body addArrangedSubview:side];

  NSView* chips = [[NSView alloc] init];
  chips.translatesAutoresizingMaskIntoConstraints = NO;
  [chips.heightAnchor constraintEqualToConstant:52].active = YES;
  [side addArrangedSubview:chips];

  NSView* bgChip = [[NSView alloc] init];
  bgChip.wantsLayer = YES;
  bgChip.layer.backgroundColor = ThemeApp().CGColor;
  bgChip.layer.borderColor = ThemeBorder().CGColor;
  bgChip.layer.borderWidth = 1;
  bgChip.layer.cornerRadius = 9;
  bgChip.translatesAutoresizingMaskIntoConstraints = NO;
  [chips addSubview:bgChip];
  [NSLayoutConstraint activateConstraints:@[
    [bgChip.leadingAnchor constraintEqualToAnchor:chips.leadingAnchor constant:20],
    [bgChip.topAnchor constraintEqualToAnchor:chips.topAnchor constant:16],
    [bgChip.widthAnchor constraintEqualToConstant:34],
    [bgChip.heightAnchor constraintEqualToConstant:34],
  ]];

  self.colorWell = [[NSColorWell alloc] initWithFrame:NSMakeRect(0, 0, 40, 40)];
  self.colorWell.color = ThemeOrange();
  self.colorWell.target = self;
  self.colorWell.action = @selector(colorChanged:);
  self.colorWell.accessibilityLabel = L(@"Color");
  self.colorWell.translatesAutoresizingMaskIntoConstraints = NO;
  [chips addSubview:self.colorWell];
  [NSLayoutConstraint activateConstraints:@[
    [self.colorWell.leadingAnchor constraintEqualToAnchor:chips.leadingAnchor],
    [self.colorWell.topAnchor constraintEqualToAnchor:chips.topAnchor],
    [self.colorWell.widthAnchor constraintEqualToConstant:40],
    [self.colorWell.heightAnchor constraintEqualToConstant:40],
  ]];

  ChipButton* swap = [self chip:@"⇄" action:@selector(swapColors:)];
  swap.chipPadding = 0;
  swap.chipRadius = 8;
  swap.chipFontSize = 12;
  [swap.widthAnchor constraintEqualToConstant:26].active = YES;
  [swap.heightAnchor constraintEqualToConstant:26].active = YES;
  swap.toolTip = L(@"Intercambiar colores (X)");
  [chips addSubview:swap];
  [NSLayoutConstraint activateConstraints:@[
    [swap.leadingAnchor constraintEqualToAnchor:chips.leadingAnchor constant:52],
    [swap.topAnchor constraintEqualToAnchor:chips.topAnchor constant:2],
  ]];

  self.hueLabel = [NSTextField labelWithString:L(@"Tono 0°")];
  self.hueLabel.font = ThemeFont(11, NSFontWeightRegular);
  self.hueLabel.textColor = ThemeMuted();
  [side addArrangedSubview:self.hueLabel];
  self.hueSlider = [NSSlider sliderWithValue:18 minValue:0 maxValue:359 target:self
                                      action:@selector(hueChanged:)];
  self.hueSlider.continuous = YES;
  self.hueSlider.accessibilityLabel = L(@"Tono");
  [side addArrangedSubview:self.hueSlider];
  self.hexField = [[NSTextField alloc] initWithFrame:NSMakeRect(0, 0, 110, 24)];
  self.hexField.placeholderString = @"#RRGGBB";
  self.hexField.font = [NSFont monospacedSystemFontOfSize:12 weight:NSFontWeightMedium];
  self.hexField.alignment = NSTextAlignmentCenter;
  self.hexField.bordered = NO;
  self.hexField.drawsBackground = YES;
  self.hexField.backgroundColor = ThemeApp();
  self.hexField.wantsLayer = YES;
  self.hexField.layer.cornerRadius = 8;
  self.hexField.layer.borderColor = ThemeBorder().CGColor;
  self.hexField.layer.borderWidth = 1;
  self.hexField.target = self;
  self.hexField.action = @selector(hexChanged:);
  self.hexField.accessibilityLabel = L(@"Color hexadecimal");
  [self.hexField.widthAnchor constraintEqualToConstant:110].active = YES;
  [self.hexField.heightAnchor constraintEqualToConstant:24].active = YES;
  [side addArrangedSubview:self.hexField];

  self.colorSliders = [NSMutableArray array];
  self.colorValues = [NSMutableArray array];
  for (NSString* name in @[ @"R", @"G", @"B" ]) {
    NSStackView* row = [[NSStackView alloc] init];
    row.orientation = NSUserInterfaceLayoutOrientationHorizontal;
    row.spacing = 4;
    NSTextField* tag = [NSTextField labelWithString:name];
    tag.font = ThemeFont(10, NSFontWeightRegular);
    tag.textColor = ThemeMuted();
    [tag.widthAnchor constraintEqualToConstant:10].active = YES;
    NSSlider* slider = [NSSlider sliderWithValue:0 minValue:0 maxValue:255 target:self
                                          action:@selector(colorComponentChanged:)];
    slider.continuous = YES;
    slider.controlSize = NSControlSizeMini;
    slider.accessibilityLabel = [NSString stringWithFormat:@"%@ %@", L(@"Componente"), name];
    [slider.widthAnchor constraintGreaterThanOrEqualToConstant:70].active = YES;
    NSTextField* value = [NSTextField labelWithString:@"0"];
    value.font = ThemeFont(9, NSFontWeightRegular);
    value.textColor = ThemeMuted();
    value.alignment = NSTextAlignmentRight;
    [value.widthAnchor constraintEqualToConstant:24].active = YES;
    [row addArrangedSubview:tag];
    [row addArrangedSubview:slider];
    [row addArrangedSubview:value];
    [self.colorSliders addObject:slider];
    [self.colorValues addObject:value];
    [side addArrangedSubview:row];
  }

  self.swatchGrid = [[NSStackView alloc] init];
  self.swatchGrid.orientation = NSUserInterfaceLayoutOrientationVertical;
  self.swatchGrid.alignment = NSLayoutAttributeLeading;
  self.swatchGrid.spacing = 4;
  [col addArrangedSubview:self.swatchGrid];
  [self rebuildSwatches];

  NSStackView* recent = [[NSStackView alloc] init];
  recent.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  recent.spacing = 5;
  NSTextField* rl = [NSTextField labelWithString:L(@"Recientes")];
  rl.font = ThemeFont(11, NSFontWeightRegular);
  rl.textColor = ThemeMuted();
  [recent addArrangedSubview:rl];
  self.swatchRow = [[NSStackView alloc] init];
  self.swatchRow.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  self.swatchRow.spacing = 4;
  [recent addArrangedSubview:self.swatchRow];
  NSView* rf = [NSView new];
  [rf setContentHuggingPriority:1 forOrientation:NSLayoutConstraintOrientationHorizontal];
  [recent addArrangedSubview:rf];
  ChipButton* palettes = [self tab:L(@"Paletas →") action:@selector(showPalettes:)];
  palettes.chipFontSize = 11;
  [recent addArrangedSubview:palettes];
  [col addArrangedSubview:recent];
  [self rebuildRecents];

  // Modos «Mezcla» y «Armonía»: variantes del color activo.
  FlippedView* mix = [[FlippedView alloc] initWithFrame:NSMakeRect(0, 0, 252, 96)];
  mix.translatesAutoresizingMaskIntoConstraints = NO;
  mix.hidden = YES;
  [mix.heightAnchor constraintEqualToConstant:96].active = YES;
  [mix.widthAnchor constraintEqualToConstant:252].active = YES;
  self.colorMixSwatch = [[NSView alloc] initWithFrame:NSMakeRect(0, 0, 64, 64)];
  self.colorMixSwatch.wantsLayer = YES;
  self.colorMixSwatch.layer.cornerRadius = 12;
  self.colorMixSwatch.layer.borderWidth = 1;
  self.colorMixSwatch.layer.borderColor = ThemeBorder().CGColor;
  [mix addSubview:self.colorMixSwatch];
  NSTextField* mixHint = [NSTextField labelWithString:L(@"Aclara u oscurece")];
  mixHint.font = ThemeFont(11, NSFontWeightRegular);
  mixHint.textColor = ThemeMuted();
  mixHint.frame = NSMakeRect(76, 0, 170, 16);
  [mix addSubview:mixHint];
  NSArray* mixNames = @[ L(@"10 % blanco"), L(@"30 % blanco"), L(@"15 % negro"), L(@"40 % negro") ];
  self.colorMixButtons = [NSMutableArray array];
  for (NSUInteger i = 0; i < mixNames.count; ++i) {
    ChipButton* b = [ChipButton buttonWithTitle:mixNames[i] target:self
                                         action:@selector(mixColorPressed:)];
    b.tag = (NSInteger)i;
    b.chipFontSize = 10;
    b.chipPadding = 8;
    b.chipRadius = 8;
    b.frame = NSMakeRect(76 + (i % 2) * 86, 22 + (i / 2) * 30, 80, 26);
    b.accessibilityLabel = mixNames[i];
    [mix addSubview:b];
    [self.colorMixButtons addObject:b];
  }
  // Los modos ocupan el lugar de la rueda, no el pie de la tarjeta.
  [col insertArrangedSubview:mix atIndex:2];
  [self.colorModes addObject:mix];

  FlippedView* harmony = [[FlippedView alloc] initWithFrame:NSMakeRect(0, 0, 252, 108)];
  harmony.translatesAutoresizingMaskIntoConstraints = NO;
  harmony.hidden = YES;
  [harmony.heightAnchor constraintEqualToConstant:108].active = YES;
  [harmony.widthAnchor constraintEqualToConstant:252].active = YES;
  NSTextField* harmonyHint = [NSTextField labelWithString:L(@"Relaciones del tono actual")];
  harmonyHint.font = ThemeFont(11, NSFontWeightRegular);
  harmonyHint.textColor = ThemeMuted();
  harmonyHint.frame = NSMakeRect(0, 0, 252, 16);
  [harmony addSubview:harmonyHint];
  NSArray* harmonyNames = @[ L(@"Análogo frío"), L(@"Análogo cálido"), L(@"Complemento"),
                             L(@"Tríada fría"), L(@"Tríada cálida") ];
  NSArray* harmonyShort = @[ L(@"Frío"), L(@"Cálido"), L(@"Comp."),
                             L(@"Tríada fría"), L(@"Tríada cálida") ];
  self.colorHarmonyButtons = [NSMutableArray array];
  for (NSUInteger i = 0; i < harmonyNames.count; ++i) {
    RingButton* b = [RingButton buttonWithTitle:@"" target:self
                                        action:@selector(harmonyColorPressed:)];
    b.tag = (NSInteger)i;
    b.bordered = NO;
    b.wantsLayer = YES;
    b.frame = NSMakeRect((CGFloat)i * 46, 20, 36, 36);
    b.layer.cornerRadius = 10;
    b.layer.borderWidth = 1;
    b.layer.borderColor = ThemeBorder().CGColor;
    b.accessibilityLabel = harmonyNames[i];
    b.toolTip = harmonyNames[i];
    [harmony addSubview:b];
    [self.colorHarmonyButtons addObject:b];
    NSTextField* cap = [NSTextField labelWithString:harmonyShort[i]];
    cap.font = ThemeFont(9, NSFontWeightRegular);
    cap.textColor = ThemeMuted();
    cap.alignment = NSTextAlignmentCenter;
    cap.lineBreakMode = NSLineBreakByWordWrapping;
    cap.maximumNumberOfLines = 2;
    cap.frame = NSMakeRect((CGFloat)i * 46 - 3, 60, 42, 24);
    [harmony addSubview:cap];
  }
  NSTextField* harmonyNote = [NSTextField labelWithString:L(@"Toca una muestra para aplicarla")];
  harmonyNote.font = ThemeFont(10, NSFontWeightRegular);
  harmonyNote.textColor = ThemeFaint();
  harmonyNote.frame = NSMakeRect(0, 88, 252, 14);
  [harmony addSubview:harmonyNote];
  [col insertArrangedSubview:harmony atIndex:3];
  [self.colorModes addObject:harmony];

  [self syncColorModes];
  return card;
}

- (NSView*)buildLayersPane {
  NSView* pane = [[NSView alloc] init];
  NSStackView* col = [[NSStackView alloc] init];
  col.orientation = NSUserInterfaceLayoutOrientationVertical;
  col.spacing = 6;
  col.edgeInsets = NSEdgeInsetsMake(8, 10, 8, 10);
  col.translatesAutoresizingMaskIntoConstraints = NO;
  [pane addSubview:col];
  [NSLayoutConstraint activateConstraints:@[
    [col.topAnchor constraintEqualToAnchor:pane.topAnchor],
    [col.bottomAnchor constraintEqualToAnchor:pane.bottomAnchor],
    [col.leadingAnchor constraintEqualToAnchor:pane.leadingAnchor],
    [col.trailingAnchor constraintEqualToAnchor:pane.trailingAnchor],
  ]];

  NSStackView* head = [[NSStackView alloc] init];
  head.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  head.spacing = 6;
  self.activeBlendPopup = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(0, 0, 120, 28)
                                                    pullsDown:NO];
  [self.activeBlendPopup addItemsWithTitles:@[ @"Normal", @"Multiplicar", @"Trama", @"Borrar",
                                               @"Gris" ]];
  self.activeBlendPopup.target = self;
  self.activeBlendPopup.action = @selector(activeBlendChanged:);
  self.activeBlendPopup.accessibilityLabel = L(@"Modo de fusión de la capa");
  self.activeBlendPopup.font = ThemeFont(12, NSFontWeightRegular);
  self.activeBlendPopup.translatesAutoresizingMaskIntoConstraints = NO;
  [self.activeBlendPopup.widthAnchor constraintEqualToConstant:132].active = YES;
  [head addArrangedSubview:self.activeBlendPopup];
  self.activeOpacityLabel = [self pill:@"100 %" bg:ThemeApp() fg:ThemeInk() size:11];
  [head addArrangedSubview:self.activeOpacityLabel];
  [col addArrangedSubview:head];

  self.activeOpacitySlider = [NSSlider sliderWithValue:1 minValue:0.05 maxValue:1 target:self
                                                action:@selector(activeOpacityChanged:)];
  self.activeOpacitySlider.continuous = YES;
  self.activeOpacitySlider.accessibilityLabel = L(@"Opacidad de la capa");
  [col addArrangedSubview:self.activeOpacitySlider];

  NSStackView* tools = [[NSStackView alloc] init];
  tools.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  tools.alignment = NSLayoutAttributeCenterY;
  tools.spacing = 8;
  self.quickMaskButton = [self checkbox:@"◐" action:@selector(quickMaskAction:)];
  self.quickMaskButton.accessibilityLabel = L(@"Máscara rápida");
  [tools addArrangedSubview:self.quickMaskButton];
  NSView* toolsFill = [NSView new];
  [toolsFill setContentHuggingPriority:1 forOrientation:NSLayoutConstraintOrientationHorizontal];
  [tools addArrangedSubview:toolsFill];

  NSStackView* order = [[NSStackView alloc] init];
  order.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  order.spacing = 1;
  order.edgeInsets = NSEdgeInsetsMake(1, 1, 1, 1);
  order.wantsLayer = YES;
  order.layer.backgroundColor = ThemeCard().CGColor;
  order.layer.borderColor = ThemeBorder().CGColor;
  order.layer.borderWidth = 1;
  order.layer.cornerRadius = 8;
  for (NSString* glyph in @[ @"↑", @"↓" ]) {
    NSButton* b = [self textButton:glyph
                            action:[glyph isEqualToString:@"↑"] ? @selector(raiseLayer:) : @selector(lowerLayer:)];
    b.font = ThemeFont(12, NSFontWeightSemibold);
    b.bordered = NO;
    b.wantsLayer = YES;
    b.layer.cornerRadius = 7;
    b.accessibilityLabel = [glyph isEqualToString:@"↑"] ? L(@"Subir capa") : L(@"Bajar capa");
    b.toolTip = b.accessibilityLabel;
    [b.widthAnchor constraintEqualToConstant:27].active = YES;
    [b.heightAnchor constraintEqualToConstant:23].active = YES;
    [order addArrangedSubview:b];
  }
  [tools addArrangedSubview:order];
  [col addArrangedSubview:tools];

  NSScrollView* scroll = [[NSScrollView alloc] init];
  scroll.hasVerticalScroller = YES;
  scroll.drawsBackground = NO;
  scroll.translatesAutoresizingMaskIntoConstraints = NO;
  [col addArrangedSubview:scroll];

  FlippedView* doc = [[FlippedView alloc] initWithFrame:NSMakeRect(0, 0, 276, 200)];
  doc.translatesAutoresizingMaskIntoConstraints = NO;
  self.layerList = [[NSStackView alloc] init];
  self.layerList.orientation = NSUserInterfaceLayoutOrientationVertical;
  self.layerList.alignment = NSLayoutAttributeLeading;
  self.layerList.spacing = 4;
  self.layerList.edgeInsets = NSEdgeInsetsMake(2, 0, 4, 0);
  self.layerList.translatesAutoresizingMaskIntoConstraints = NO;
  [doc addSubview:self.layerList];
  [NSLayoutConstraint activateConstraints:@[
    [self.layerList.topAnchor constraintEqualToAnchor:doc.topAnchor],
    [self.layerList.leadingAnchor constraintEqualToAnchor:doc.leadingAnchor],
    [self.layerList.widthAnchor constraintEqualToConstant:276],
  ]];
  scroll.documentView = doc;

  FadeView* fade = [[FadeView alloc] init];
  fade.translatesAutoresizingMaskIntoConstraints = NO;
  [pane addSubview:fade];

  NSStackView* foot = [[NSStackView alloc] init];
  foot.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  foot.spacing = 4;
  ChipButton* add = [self chip:L(@"+ Capa") action:@selector(addLayer:)];
  add.chipRadius = 8;
  add.chipFontSize = 12;
  add.bold = YES;
  add.chipPadding = 10;
  add.fillColor = ThemeInk();
  add.activeFillColor = ThemeInk();
  add.chipTextColor = NSColor.whiteColor;
  add.activeTextColor = NSColor.whiteColor;
  add.chipBorderColor = NSColor.clearColor;
  add.activeBorderColor = NSColor.clearColor;
  add.accessibilityLabel = L(@"Nueva capa");
  [foot addArrangedSubview:add];
  NSButton* dup = [self textButton:L(@"Duplicar") action:@selector(duplicateLayer:)];
  dup.font = ThemeFont(12, NSFontWeightRegular);
  NSButton* del = [self textButton:L(@"Eliminar") action:@selector(deleteLayer:)];
  del.font = ThemeFont(12, NSFontWeightRegular);
  [foot addArrangedSubview:dup];
  [foot addArrangedSubview:del];
  [col addArrangedSubview:foot];
  return pane;
}

- (NSView*)buildHistoryPane {
  NSView* pane = [[NSView alloc] init];
  NSScrollView* scroll = [[NSScrollView alloc] init];
  scroll.hasVerticalScroller = YES;
  scroll.autohidesScrollers = YES;
  scroll.scrollerStyle = NSScrollerStyleOverlay;
  scroll.drawsBackground = NO;
  scroll.translatesAutoresizingMaskIntoConstraints = NO;
  [pane addSubview:scroll];
  [NSLayoutConstraint activateConstraints:@[
    [scroll.topAnchor constraintEqualToAnchor:pane.topAnchor],
    [scroll.bottomAnchor constraintEqualToAnchor:pane.bottomAnchor],
    [scroll.leadingAnchor constraintEqualToAnchor:pane.leadingAnchor],
    [scroll.trailingAnchor constraintEqualToAnchor:pane.trailingAnchor],
  ]];
  FlippedView* doc = [[FlippedView alloc] initWithFrame:NSMakeRect(0, 0, 276, 200)];
  doc.translatesAutoresizingMaskIntoConstraints = NO;
  self.historyStack = [[NSStackView alloc] init];
  self.historyStack.orientation = NSUserInterfaceLayoutOrientationVertical;
  self.historyStack.alignment = NSLayoutAttributeLeading;
  self.historyStack.spacing = 2;
  self.historyStack.translatesAutoresizingMaskIntoConstraints = NO;
  [doc addSubview:self.historyStack];
  [NSLayoutConstraint activateConstraints:@[
    [self.historyStack.topAnchor constraintEqualToAnchor:doc.topAnchor],
    [self.historyStack.leadingAnchor constraintEqualToAnchor:doc.leadingAnchor],
    [self.historyStack.widthAnchor constraintEqualToConstant:276],
  ]];
  scroll.documentView = doc;
  return pane;
}

- (NSView*)buildNavPane {
  NSView* pane = [[NSView alloc] init];
  NSStackView* col = [[NSStackView alloc] init];
  col.orientation = NSUserInterfaceLayoutOrientationVertical;
  col.spacing = 8;
  col.edgeInsets = NSEdgeInsetsMake(10, 10, 10, 10);
  col.translatesAutoresizingMaskIntoConstraints = NO;
  [pane addSubview:col];
  [NSLayoutConstraint activateConstraints:@[
    [col.topAnchor constraintEqualToAnchor:pane.topAnchor],
    [col.bottomAnchor constraintEqualToAnchor:pane.bottomAnchor],
    [col.leadingAnchor constraintEqualToAnchor:pane.leadingAnchor],
    [col.trailingAnchor constraintEqualToAnchor:pane.trailingAnchor],
  ]];
  self.navigator = [[NavigatorView alloc] initWithFrame:NSMakeRect(0, 0, 240, 150)];
  self.navigator.canvas = self.canvas;
  self.navigator.translatesAutoresizingMaskIntoConstraints = NO;
  [self.navigator.heightAnchor constraintEqualToConstant:220].active = YES;
  [col addArrangedSubview:self.navigator];
  NSTextField* hint = [NSTextField labelWithString:L(@"El recuadro blanco es lo que ves en el lienzo.")];
  hint.font = ThemeFont(12, NSFontWeightRegular);
  hint.textColor = ThemeMuted();
  hint.lineBreakMode = NSLineBreakByWordWrapping;
  hint.maximumNumberOfLines = 3;
  [col addArrangedSubview:hint];
  return pane;
}

- (NSView*)buildFooter {
  NSStackView* f = [[NSStackView alloc] init];
  f.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  f.alignment = NSLayoutAttributeCenterY;
  f.spacing = 10;
  f.edgeInsets = NSEdgeInsetsMake(0, 12, 8, 12);
  f.wantsLayer = YES;
  f.layer.backgroundColor = ThemeApp().CGColor;

  self.onionButton = [self chip:L(@"Cebolla") action:@selector(toggleOnion:)];
  self.onionButton.chipRadius = 10;
  self.onionButton.chipFontSize = 12;
  [self.onionButton.heightAnchor constraintEqualToConstant:40].active = YES;
  [f addArrangedSubview:self.onionButton];

  NSScrollView* strip = [[NSScrollView alloc] init];
  strip.hasHorizontalScroller = NO;
  strip.drawsBackground = NO;
  strip.translatesAutoresizingMaskIntoConstraints = NO;
  [f addArrangedSubview:strip];

  NSStackView* frames = [[NSStackView alloc] init];
  frames.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  frames.spacing = 6;
  frames.translatesAutoresizingMaskIntoConstraints = NO;
  NSView* doc = [[NSView alloc] init];
  doc.translatesAutoresizingMaskIntoConstraints = NO;
  [doc addSubview:frames];
  [NSLayoutConstraint activateConstraints:@[
    [frames.topAnchor constraintEqualToAnchor:doc.topAnchor],
    [frames.bottomAnchor constraintEqualToAnchor:doc.bottomAnchor],
    [frames.leadingAnchor constraintEqualToAnchor:doc.leadingAnchor],
    [frames.trailingAnchor constraintEqualToAnchor:doc.trailingAnchor],
    [frames.heightAnchor constraintEqualToConstant:40],
  ]];
  strip.documentView = doc;

  NSArray* names = @[ @"El lago", @"El sendero", @"Mochila", @"Claro", @"La mirada", @"Ventana",
                      @"Dibujo", @"Tren" ];
  NSArray* files = @[ @"pl01", @"pl02", @"", @"", @"pl05", @"", @"pl07", @"" ];
  NSSize size = NSMakeSize(1440, 900);
  for (NSUInteger i = 0; i < names.count; ++i) {
    BOOL on = i == 1;
    NSButton* b = [RingButton buttonWithTitle:@"" target:self action:@selector(framePressed:)];
    b.tag = (NSInteger)i;
    b.bordered = NO;
    b.wantsLayer = YES;
    b.layer.cornerRadius = 8;
    b.layer.borderWidth = on ? 2 : 1;
    b.layer.borderColor = on ? ThemeAccent().CGColor : NSColor.clearColor.CGColor;
    b.layer.backgroundColor = (i == 7 ? ThemeAccentTint() : ThemeCard()).CGColor;
    b.layer.masksToBounds = YES;
    b.accessibilityLabel = [NSString stringWithFormat:@"%@ %@", L(@"Cuadro"), names[i]];
    b.translatesAutoresizingMaskIntoConstraints = NO;
    [b.widthAnchor constraintEqualToConstant:on ? 92 : 70].active = YES;
    [b.heightAnchor constraintEqualToConstant:40].active = YES;
    NSString* file = files[i];
    if (file.length) {
      NSString* path = [NSBundle.mainBundle pathForResource:file ofType:@"jpg" inDirectory:@"frames"];
      NSImage* img = path ? [[NSImage alloc] initWithContentsOfFile:path] : nil;
      if (img) {
        b.image = img;
        b.imageScaling = NSImageScaleAxesIndependently;
      }
    }
    NSTextField* tag = [NSTextField labelWithString:[NSString stringWithFormat:@"PL %02lu",
                                                                             (unsigned long)i + 1]];
    tag.font = ThemeFont(9, NSFontWeightSemibold);
    tag.textColor = ThemeInk();
    tag.wantsLayer = YES;
    tag.layer.backgroundColor = ThemeLime().CGColor;
    tag.layer.cornerRadius = 3;
    tag.alignment = NSTextAlignmentCenter;
    tag.translatesAutoresizingMaskIntoConstraints = NO;
    [b addSubview:tag];
    [NSLayoutConstraint activateConstraints:@[
      [tag.leadingAnchor constraintEqualToAnchor:b.leadingAnchor constant:3],
      [tag.bottomAnchor constraintEqualToAnchor:b.bottomAnchor constant:-3],
      [tag.widthAnchor constraintEqualToConstant:28],
      [tag.heightAnchor constraintEqualToConstant:13],
    ]];
    [frames addArrangedSubview:b];
    (void)size;
  }

  self.frameCounter = [NSTextField labelWithString:L(@"Cuadro 2 de 10 · 0:04 de 0:34")];
  self.frameCounter.font = ThemeFont(12, NSFontWeightRegular);
  self.frameCounter.textColor = ThemeMuted();
  [f addArrangedSubview:self.frameCounter];

  ChipButton* anim = [self chip:L(@"▶  Animática") action:@selector(showAnimatic:)];
  anim.chipRadius = 10;
  anim.bold = YES;
  anim.fillColor = ThemeLime();
  anim.activeFillColor = ThemeLime();
  anim.chipTextColor = ThemeInk();
  anim.activeTextColor = ThemeInk();
  anim.chipBorderColor = ThemeLime();
  anim.activeBorderColor = ThemeLime();
  [anim.heightAnchor constraintEqualToConstant:40].active = YES;
  [f addArrangedSubview:anim];
  return f;
}

#pragma mark - Acciones del cromo

- (void)backToStoryboard:(id)sender {
  (void)sender;
  self.status.stringValue = L(@"Storyboard · el cuadro sigue abierto");
}

- (void)modeTab:(ChipButton*)sender {
  NSStackView* group = (NSStackView*)sender.superview;
  for (NSView* v in group.arrangedSubviews)
    if ([v isKindOfClass:NSButton.class]) ((NSButton*)v).state = NSControlStateValueOff;
  sender.state = NSControlStateValueOn;
  self.status.stringValue = [NSString stringWithFormat:@"%@ · %@", L(@"Modo"), sender.title];
}

- (void)applyPresetNamed:(NSString*)preset {
  for (int i = 0; i < [self.canvas brushPresetCount]; ++i) {
    if ([[self.canvas brushPresetNameAtIndex:i] caseInsensitiveCompare:preset] == NSOrderedSame) {
      [self.canvas applyBrushPresetAtIndex:i];
      self.lastPresetIndex = i;
      [self syncControls];
      [self reloadBrushPanel];
      return;
    }
  }
}

- (void)stagePreset:(ChipButton*)sender {
  NSStackView* group = (NSStackView*)sender.superview;
  for (NSView* v in group.arrangedSubviews)
    if ([v isKindOfClass:NSButton.class]) ((NSButton*)v).state = NSControlStateValueOff;
  sender.state = NSControlStateValueOn;
  if (sender.tag == 0) {
    self.canvas.tool = CanvasToolPencil;
    [self applyPresetNamed:@"Lápiz"];
  } else if (sender.tag == 1) {
    self.canvas.tool = CanvasToolBrush;
    [self applyPresetNamed:@"Pincel"];
  } else {
    self.canvas.tool = CanvasToolBrush;
    [self applyPresetNamed:@"Pincel"];
  }
  [self syncToolButtons];
}

- (void)toggleFocus:(id)sender {
  (void)sender;
  self.focusMode = !self.focusMode;
  [NSAnimationContext runAnimationGroup:^(NSAnimationContext* c) {
    c.duration = 0.16;
    self.leftCard.animator.hidden = self.focusMode;
    self.rightCard.animator.hidden = self.focusMode;
    self.focusButton.state = self.focusMode ? NSControlStateValueOn : NSControlStateValueOff;
  }];
  self.focusButton.title = self.focusMode ? L(@"Salir de enfoque") : L(@"Enfoque");
  self.focusButton.activeFillColor = ThemeInk();
  self.focusButton.activeTextColor = NSColor.whiteColor;
  [self scheduleKeyLoop];
}

- (void)togglePressure:(ChipButton*)sender {
  BOOL on = sender.state != NSControlStateValueOn;
  sender.state = on ? NSControlStateValueOn : NSControlStateValueOff;
  if (on) {
    self.savedPressureSize = 0.6;
    self.savedPressureOpacity = 0.5;
    [self.canvas setPressureSize:0.6];
    [self.canvas setPressureOpacity:0.5];
  } else {
    [self.canvas setPressureSize:0];
    [self.canvas setPressureOpacity:0];
  }
  [self syncControls];
}

- (void)toggleSymmetry:(ChipButton*)sender {
  (void)sender;
  self.canvas.guideMode = self.canvas.guideMode == GuideSymmetryV ? GuideNone : GuideSymmetryV;
  [self.canvas demoGuide];
  [self syncControls];
}

- (void)toggleGuides:(ChipButton*)sender {
  (void)sender;
  self.canvas.guideMode = self.canvas.guideMode == GuidePerspective ? GuideNone : GuidePerspective;
  [self.canvas demoGuide];
  [self syncControls];
}

- (void)toggleReference:(ChipButton*)sender {
  (void)sender;
  self.canvas.fillReference = !self.canvas.fillReference;
  [self syncControls];
}

- (void)brushBlendChanged:(NSPopUpButton*)sender {
  (void)sender;
  self.status.stringValue = [NSString stringWithFormat:@"%@ · %@", L(@"Fusión"), sender.titleOfSelectedItem];
}

- (void)railPressed:(ToolButton*)sender {
  NSInteger tag = sender.tag;
  if (tag >= 0) {
    self.canvas.tool = (CanvasTool)tag;
  } else if (tag == -2) {
    [self toggleGuides:nil];
  } else if (tag == -3) {
    [self.canvas zoomBy:1.25];
    [self syncControls];
  } else if (tag == -4) {
    self.status.stringValue = L(@"Texto · pendiente del motor de texto");
  } else if (tag == -5) {
    self.status.stringValue = L(@"Degradado · pendiente del motor de degradados");
  } else if (tag == -6) {
    self.status.stringValue = L(@"Cámara · el encuadre no toca el dibujo");
  } else if (tag == -7) {
    self.canvas.tool = CanvasToolHand;
  } else if (tag == -8) {
    self.canvas.tool = CanvasToolBrush;
    [self applyPresetNamed:@"Lápiz"];
  } else if (tag == -9) {
    self.canvas.tool = CanvasToolBrush;
    [self applyPresetNamed:@"Aerógrafo"];
  } else if (tag == -10) {
    self.canvas.tool = CanvasToolBrush;
    [self applyPresetNamed:@"Dedo"];
  }
  if (tag >= 0) [self syncControls];
  [self syncToolButtons];
}

- (void)leftTabPressed:(ChipButton*)sender {
  BOOL adjust = sender.tag == 1;
  [self setTabActive:@[ self.leftBrushesTab, self.leftAdjustTab ]
              active:adjust ? self.leftAdjustTab : self.leftBrushesTab];
  self.brushPane.hidden = adjust;
  self.adjustPane.hidden = !adjust;
  [self scheduleKeyLoop];
}

- (void)rightTabPressed:(ChipButton*)sender {
  [self setTabActive:@[ self.tabLayers, self.tabHistory, self.tabNav ] active:sender];
  self.layersPane.hidden = sender.tag != 0;
  self.historyPane.hidden = sender.tag != 1;
  self.navPane.hidden = sender.tag != 2;
  [self scheduleKeyLoop];
}

- (void)colorTabPressed:(ChipButton*)sender {
  NSStackView* group = (NSStackView*)sender.superview;
  for (NSView* v in group.arrangedSubviews)
    if ([v isKindOfClass:NSButton.class]) ((NSButton*)v).state = NSControlStateValueOff;
  sender.state = NSControlStateValueOn;
  self.colorTab = sender.tag;
  for (NSUInteger i = 0; i < self.colorModes.count; ++i)
    ((NSView*)self.colorModes[i]).hidden = (NSInteger)i != self.colorTab;
  [self scheduleKeyLoop];
}

- (NSColor*)shiftedColorHue:(CGFloat)delta lighten:(CGFloat)lighten {
  NSColor* c = [self.canvas.currentColor colorUsingColorSpace:NSColorSpace.sRGBColorSpace];
  if (!c) return NSColor.blackColor;
  CGFloat h = 0, sat = 0, bri = 0, a = 1;
  [c getHue:&h saturation:&sat brightness:&bri alpha:&a];
  h = fmod(h + delta + 1.0, 1.0);
  if (lighten > 0) {
    sat *= 1.0 - lighten;
    bri = MIN(1.0, bri + (1.0 - bri) * lighten);
  }
  return [NSColor colorWithHue:h saturation:sat brightness:bri alpha:a];
}

- (void)mixColorPressed:(ChipButton*)sender {
  CGFloat white[4] = { 0.10, 0.30, 0, 0 };
  CGFloat black[4] = { 0, 0, 0.15, 0.40 };
  if (sender.tag < 2) {
    [self applyColor:[self shiftedColorHue:0 lighten:white[sender.tag]]];
  } else {
    NSColor* c = [self.canvas.currentColor colorUsingColorSpace:NSColorSpace.sRGBColorSpace];
    CGFloat r = 0, g = 0, b = 0, a = 1;
    [c getRed:&r green:&g blue:&b alpha:&a];
    CGFloat k = 1.0 - black[sender.tag];
    [self applyColor:[NSColor colorWithSRGBRed:r * k green:g * k blue:b * k alpha:a]];
  }
}

- (void)harmonyColorPressed:(NSButton*)sender {
  CGFloat offsets[5] = { -30.0 / 360.0, 30.0 / 360.0, 0.5, -120.0 / 360.0, 120.0 / 360.0 };
  [self applyColor:[self shiftedColorHue:offsets[sender.tag] lighten:0]];
}

- (void)syncColorModes {
  NSColor* c = self.canvas.currentColor;
  self.colorMixSwatch.layer.backgroundColor = c.CGColor;
  CGFloat offsets[5] = { -30.0 / 360.0, 30.0 / 360.0, 0.5, -120.0 / 360.0, 120.0 / 360.0 };
  for (NSUInteger i = 0; i < self.colorHarmonyButtons.count; ++i)
    ((NSButton*)self.colorHarmonyButtons[i]).layer.backgroundColor =
        [self shiftedColorHue:offsets[i] lighten:0].CGColor;
}

- (void)huePicked:(CGFloat)hue {
  NSColor* c = [self.canvas.currentColor colorUsingColorSpace:NSColorSpace.sRGBColorSpace];
  CGFloat h = 0, s = 0, b = 0, a = 1;
  if (c) [c getHue:&h saturation:&s brightness:&b alpha:&a];
  if (s < 0.05) s = 0.7;
  if (b < 0.15) b = 0.85;
  [self applyColor:[NSColor colorWithHue:hue saturation:s brightness:b alpha:a]];
}

- (void)hueChanged:(NSSlider*)sender { [self huePicked:sender.doubleValue / 359.0]; }

- (void)swapColors:(id)sender {
  (void)sender;
  NSColor* c = [self.canvas.currentColor copy];
  NSColor* bg = self.colorWell.color;
  [self applyColor:bg];
  self.colorWell.color = c;
}

- (void)showPalettes:(id)sender {
  (void)sender;
  self.status.stringValue = L(@"Paletas del documento · pendiente");
}

- (void)activeBlendChanged:(NSPopUpButton*)sender {
  [self.canvas setLayerBlend:(int)sender.indexOfSelectedItem atIndex:[self.canvas activeLayerIndex]];
  [self reloadLayers];
}

- (void)activeOpacityChanged:(NSSlider*)sender {
  [self.canvas setLayerOpacity:sender.doubleValue atIndex:[self.canvas activeLayerIndex]];
  self.activeOpacityLabel.stringValue = [NSString stringWithFormat:@"%.0f %%", sender.doubleValue * 100];
}

- (void)rotateView:(id)sender {
  (void)sender;
  CGFloat next = self.canvas.rotation >= 45 ? -45 : self.canvas.rotation + 15;
  self.canvas.rotation = next;
  [self syncControls];
}

- (void)flipView:(id)sender {
  (void)sender;
  self.status.stringValue = L(@"Voltear vista · pendiente del espejo de cámara");
}

- (void)framePressed:(NSButton*)sender {
  for (NSView* v in ((NSStackView*)sender.superview).arrangedSubviews) {
    if (![v isKindOfClass:NSButton.class]) continue;
    NSButton* b = (NSButton*)v;
    BOOL on = b == sender;
    b.layer.borderWidth = on ? 2 : 1;
    b.layer.borderColor = (on ? ThemeAccent() : NSColor.clearColor).CGColor;
  }
  self.frameCounter.stringValue =
      [NSString stringWithFormat:L(@"Cuadro %d de 10 · 0:04 de 0:34"), (int)sender.tag + 1];
}

- (void)showAnimatic:(id)sender {
  (void)sender;
  self.status.stringValue = L(@"Animática · pendiente del reproductor");
}

- (void)toggleOnion:(ChipButton*)sender {
  self.onionOn = !self.onionOn;
  sender.state = self.onionOn ? NSControlStateValueOn : NSControlStateValueOff;
}

- (void)showRadialMenu:(NSButton*)sender {
  (void)sender;
  if (self.radialOverlay) {
    [self closeRadialMenu];
    return;
  }
  NSView* host = self.canvas.superview;
  if (!host) return;

  RadialOverlay* overlay = [[RadialOverlay alloc] init];
  overlay.translatesAutoresizingMaskIntoConstraints = NO;
  overlay.wantsLayer = YES;
  overlay.layer.backgroundColor = [NSColor colorWithWhite:0.11 alpha:0.18].CGColor;
  __weak AppDelegate* weakSelf = self;
  overlay.onClose = ^{ [weakSelf closeRadialMenu]; };
  [host addSubview:overlay positioned:NSWindowAbove relativeTo:nil];
  [NSLayoutConstraint activateConstraints:@[
    [overlay.topAnchor constraintEqualToAnchor:host.topAnchor],
    [overlay.bottomAnchor constraintEqualToAnchor:host.bottomAnchor],
    [overlay.leadingAnchor constraintEqualToAnchor:host.leadingAnchor],
    [overlay.trailingAnchor constraintEqualToAnchor:host.trailingAnchor],
  ]];

  NSView* wheel = [[NSView alloc] init];
  wheel.wantsLayer = YES;
  wheel.layer.backgroundColor = [NSColor.whiteColor colorWithAlphaComponent:0.97].CGColor;
  wheel.layer.borderColor = ThemeBorder().CGColor;
  wheel.layer.borderWidth = 1;
  wheel.layer.cornerRadius = 180;
  wheel.layer.shadowColor = NSColor.blackColor.CGColor;
  wheel.layer.shadowOpacity = 0.22;
  wheel.layer.shadowRadius = 30;
  wheel.layer.shadowOffset = CGSizeMake(0, -18);
  wheel.translatesAutoresizingMaskIntoConstraints = NO;
  [overlay addSubview:wheel];
  [NSLayoutConstraint activateConstraints:@[
    [wheel.widthAnchor constraintEqualToConstant:360],
    [wheel.heightAnchor constraintEqualToConstant:360],
    [wheel.centerXAnchor constraintEqualToAnchor:overlay.centerXAnchor],
    [wheel.centerYAnchor constraintEqualToAnchor:overlay.centerYAnchor constant:-16],
  ]];

  int count = MIN(8, [self.canvas brushPresetCount]);
  CGFloat ring = 124;
  for (int i = 0; i < count; ++i) {
    CGFloat a = (CGFloat)i / 8.0 * M_PI * 2 - M_PI / 2;
    BOOL on = i == self.lastPresetIndex;
    RingButton* b = [RingButton buttonWithTitle:@"" target:self
                                         action:@selector(radialPresetAtIndex:)];
    b.tag = i;
    b.frame = NSMakeRect(180 + ring * cos(a) - 36, 180 + ring * sin(a) - 36, 72, 72);
    b.autoresizingMask = NSViewNotSizable;
    b.bordered = NO;
    b.wantsLayer = YES;
    b.layer.cornerRadius = 36;
    b.layer.borderWidth = 1;
    b.layer.borderColor = (on ? ThemeAccent() : ThemeBorder()).CGColor;
    b.layer.backgroundColor = (on ? ThemeAccentTint() : NSColor.whiteColor).CGColor;
    b.accessibilityLabel = [self.canvas brushPresetNameAtIndex:i];
    [wheel addSubview:b];

    StrokePreview* p = [[StrokePreview alloc] initWithFrame:NSMakeRect(13, 9, 46, 22)];
    p.strokeWidth = 2 + (i % 4) * 1.5;
    p.soft = i % 3 == 0;
    p.autoresizingMask = NSViewNotSizable;
    [b addSubview:p];

    NSTextField* name = [NSTextField labelWithString:[self.canvas brushPresetNameAtIndex:i]];
    name.font = ThemeFont(9, NSFontWeightMedium);
    name.textColor = ThemeInk();
    name.alignment = NSTextAlignmentCenter;
    name.lineBreakMode = NSLineBreakByWordWrapping;
    name.maximumNumberOfLines = 2;
    name.frame = NSMakeRect(5, 34, 62, 26);
    name.autoresizingMask = NSViewNotSizable;
    [b addSubview:name];
  }

  ConicDiscView* disc = [[ConicDiscView alloc] initWithFrame:NSMakeRect(105, 105, 150, 150)];
  disc.autoresizingMask = NSViewNotSizable;
  [wheel addSubview:disc];

  NSView* chip = [[NSView alloc] initWithFrame:NSMakeRect(158, 128, 44, 44)];
  chip.wantsLayer = YES;
  chip.layer.backgroundColor = self.colorWell.color.CGColor;
  chip.layer.cornerRadius = 22;
  chip.layer.borderColor = NSColor.whiteColor.CGColor;
  chip.layer.borderWidth = 3;
  [wheel addSubview:chip];

  NSString* meta = [NSString stringWithFormat:@"%d px · %d %%", (int)round(self.canvas.brushRadius * 2),
                    (int)round(self.canvas.brushOpacity * 100)];
  NSTextField* info = [NSTextField labelWithString:meta];
  info.font = ThemeFont(10, NSFontWeightRegular);
  info.textColor = ThemeMuted();
  info.alignment = NSTextAlignmentCenter;
  info.frame = NSMakeRect(128, 178, 104, 14);
  [wheel addSubview:info];

  self.radialOverlay = overlay;
  [self.window makeFirstResponder:overlay];
}

- (void)radialPresetAtIndex:(NSButton*)sender {
  [self.canvas applyBrushPresetAtIndex:(int)sender.tag];
  self.lastPresetIndex = sender.tag;
  [self closeRadialMenu];
  [self syncControls];
  [self reloadBrushPanel];
}

- (void)closeRadialMenu {
  NSView* overlay = self.radialOverlay;
  if (!overlay) return;
  self.radialOverlay = nil;
  [overlay removeFromSuperview];
  [self.window makeFirstResponder:self.canvas];
}

- (void)rebuildBrushCategories {
  if (!self.brushCats) return;
  [self retire:self.brushCats.arrangedSubviews];
  NSArray* names = @[ @"Todo", @"Pincel", @"Lápiz", @"Aerógrafo", @"Tiza", @"Rociado",
                      @"Acuarela", @"Dedo", @"Borrador" ];
  NSStackView* row = nil;
  for (NSUInteger i = 0; i < names.count; ++i) {
    if (i % 3 == 0) {
      row = [[NSStackView alloc] init];
      row.orientation = NSUserInterfaceLayoutOrientationHorizontal;
      row.spacing = 4;
      [self.brushCats addArrangedSubview:row];
    }
    ChipButton* b = [self chip:L(names[i]) action:@selector(brushCategoryPressed:)];
    b.tag = (NSInteger)i - 1;
    b.chipFontSize = 12;
    [b setContentCompressionResistancePriority:250 forOrientation:NSLayoutConstraintOrientationHorizontal];
    b.chipPadding = 10;
    b.chipRadius = 999;
    b.state = self.brushCategory == (NSInteger)i - 1 ? NSControlStateValueOn
                                                     : NSControlStateValueOff;
    [row addArrangedSubview:b];
  }
}

- (NSString*)presetHint:(int)index {
  NSString* name = [[self.canvas brushPresetNameAtIndex:index] lowercaseString];
  if ([name containsString:@"redondo"]) return @"mezcla";
  if ([name containsString:@"gouache"]) return @"cubre";
  if ([name containsString:@"óleo"] || [name containsString:@"oleo"]) return @"carga";
  if ([name containsString:@"acuarela"]) return @"bordes";
  if ([name containsString:@"mezclador"]) return @"arrastra";
  if ([name containsString:@"borrador"]) return @"borra";
  return L(@"del núcleo");
}

- (BOOL)preset:(int)index matchesCategory:(NSInteger)category {
  if (category < 0) return YES;
  NSArray* ids = @[ @"pincel", @"lapiz", @"aerografo", @"tiza", @"rociado", @"acuarela",
                    @"dedo", @"borrador" ];
  if (category >= (NSInteger)ids.count) return YES;
  NSString* id = ids[(NSUInteger)category];
  NSString* name = [self.canvas brushPresetNameAtIndex:index];
  NSString* lowered = name.lowercaseString;
  if ([id isEqualToString:@"borrador"]) return [lowered containsString:@"borrador"];
  if ([id isEqualToString:@"lapiz"]) return [lowered containsString:@"lápiz"] || [lowered containsString:@"lapiz"];
  if ([id isEqualToString:@"pincel"]) return [lowered containsString:@"pincel"];
  if ([id isEqualToString:@"acuarela"]) return [lowered containsString:@"acuarela"];
  if ([id isEqualToString:@"aerografo"]) return [lowered containsString:@"aerógrafo"] || [lowered containsString:@"aerografo"];
  if ([id isEqualToString:@"tiza"]) return [lowered containsString:@"tiza"];
  if ([id isEqualToString:@"rociado"]) return [lowered containsString:@"rociado"];
  if ([id isEqualToString:@"dedo"]) return [lowered containsString:@"dedo"];
  return YES;
}

- (void)brushCategoryPressed:(ChipButton*)sender {
  self.brushCategory = sender.tag;
  [self rebuildBrushCategories];
  [self reloadBrushPanel];
}

- (void)reloadBrushPanel {
  if (!self.brushList) return;
  [self retire:self.brushList.arrangedSubviews];
  [self retire:self.brushFavs.arrangedSubviews];

  // Acceso rápido: los primeros pinceles de la lista filtrada.
  NSMutableArray<NSNumber*>* shown = [NSMutableArray array];
  for (int i = 0; i < [self.canvas brushPresetCount]; ++i)
    if ([self preset:i matchesCategory:self.brushCategory]) [shown addObject:@(i)];

  for (NSUInteger i = 0; i < MIN((NSUInteger)6, shown.count); ++i) {
    int index = shown[i].intValue;
    NSButton* b = [RingButton buttonWithTitle:@"" target:self action:@selector(brushCardPressed:)];
    b.tag = index;
    b.bordered = NO;
    b.wantsLayer = YES;
    b.layer.backgroundColor = ThemeCard().CGColor;
    b.layer.borderColor = (index == self.lastPresetIndex ? ThemeInk() : ThemeBorder()).CGColor;
    b.layer.borderWidth = index == self.lastPresetIndex ? 2 : 1;
    b.layer.cornerRadius = 10;
    b.accessibilityLabel = [self.canvas brushPresetNameAtIndex:index];
    StrokePreview* p = [[StrokePreview alloc] initWithFrame:NSMakeRect(0, 0, 24, 14)];
    p.translatesAutoresizingMaskIntoConstraints = NO;
    p.strokeWidth = 3 + (index % 4) * 2;
    p.soft = index % 3 == 0;
    [b addSubview:p];
    [NSLayoutConstraint activateConstraints:@[
      [p.centerXAnchor constraintEqualToAnchor:b.centerXAnchor],
      [p.centerYAnchor constraintEqualToAnchor:b.centerYAnchor],
      [p.widthAnchor constraintEqualToConstant:24],
      [p.heightAnchor constraintEqualToConstant:16],
    ]];
    [self.brushFavs addArrangedSubview:b];
    [b.heightAnchor constraintEqualToConstant:38].active = YES;
  }

  for (int i = 0; i < [self.canvas brushPresetCount]; ++i) {
    if (![self preset:i matchesCategory:self.brushCategory]) continue;
    BOOL on = i == self.lastPresetIndex;
    ChipButton* card = [ChipButton buttonWithTitle:@"" target:self action:@selector(brushCardPressed:)];
    card.tag = i;
    card.chipRadius = 14;
    card.chipPadding = 10;
    card.fillColor = on ? ThemeApp() : ThemeCard();
    card.activeFillColor = card.fillColor;
    card.chipBorderColor = on ? ThemeAccent() : ThemeBorderSoft();
    card.activeBorderColor = card.chipBorderColor;
    if (on) {
      card.layer.shadowColor = ThemeAccent().CGColor;
      card.layer.shadowRadius = 0;
      card.layer.shadowOpacity = 0.85;
      card.layer.shadowOffset = CGSizeZero;
    }
    card.translatesAutoresizingMaskIntoConstraints = NO;
    [card.widthAnchor constraintEqualToConstant:252].active = YES;
    card.accessibilityLabel = [self.canvas brushPresetNameAtIndex:i];

    NSStackView* inner = [[NSStackView alloc] init];
    inner.orientation = NSUserInterfaceLayoutOrientationVertical;
    inner.alignment = NSLayoutAttributeLeading;
    inner.spacing = 3;
    inner.edgeInsets = NSEdgeInsetsMake(8, 10, 8, 10);
    inner.translatesAutoresizingMaskIntoConstraints = NO;
    [card addSubview:inner];
    [NSLayoutConstraint activateConstraints:@[
      [inner.topAnchor constraintEqualToAnchor:card.topAnchor],
      [inner.bottomAnchor constraintEqualToAnchor:card.bottomAnchor],
      [inner.leadingAnchor constraintEqualToAnchor:card.leadingAnchor],
      [inner.trailingAnchor constraintEqualToAnchor:card.trailingAnchor],
    ]];
    NSStackView* titleRow = [[NSStackView alloc] init];
    titleRow.orientation = NSUserInterfaceLayoutOrientationHorizontal;
    titleRow.spacing = 6;
    NSTextField* name = [NSTextField labelWithString:[self.canvas brushPresetNameAtIndex:i]];
    name.font = ThemeFont(13, NSFontWeightMedium);
    name.textColor = ThemeInk();
    [titleRow addArrangedSubview:name];
    NSView* fill = [NSView new];
    [fill setContentHuggingPriority:1 forOrientation:NSLayoutConstraintOrientationHorizontal];
    [titleRow addArrangedSubview:fill];
    NSTextField* hint = [NSTextField labelWithString:[self presetHint:i]];
    hint.font = ThemeFont(11, NSFontWeightRegular);
    hint.textColor = ThemeMuted();
    hint.lineBreakMode = NSLineBreakByTruncatingTail;
    [hint setContentCompressionResistancePriority:250
                                    forOrientation:NSLayoutConstraintOrientationHorizontal];
    [titleRow addArrangedSubview:hint];
    [inner addArrangedSubview:titleRow];
    [titleRow.widthAnchor constraintEqualToAnchor:inner.widthAnchor constant:-20].active = YES;
    StrokePreview* stroke = [[StrokePreview alloc] initWithFrame:NSMakeRect(0, 0, 226, 30)];
    stroke.strokeWidth = 3 + (i % 5) * 2.4;
    stroke.strokeOpacity = 0.85;
    stroke.soft = i % 3 == 0;
    stroke.translatesAutoresizingMaskIntoConstraints = NO;
    [stroke.widthAnchor constraintEqualToConstant:226].active = YES;
    [stroke.heightAnchor constraintEqualToConstant:30].active = YES;
    [inner addArrangedSubview:stroke];
    [self.brushList addArrangedSubview:card];
  }
  [self scheduleKeyLoop];
}

- (void)brushCardPressed:(NSButton*)sender {
  [self.canvas applyBrushPresetAtIndex:(int)sender.tag];
  self.lastPresetIndex = (int)sender.tag;
  [self syncControls];
  [self reloadBrushPanel];
}

- (void)rebuildRecents {
  if (!self.swatchRow) return;
  [self retire:self.swatchRow.arrangedSubviews];
  NSArray* list = [self swatchList];
  for (NSUInteger i = 0; i < MIN((NSUInteger)6, list.count); ++i) {
    unsigned value = 0;
    NSString* hex = list[i];
    [[NSScanner scannerWithString:[hex hasPrefix:@"#"] ? [hex substringFromIndex:1] : hex]
        scanHexInt:&value];
    NSButton* b = [RingButton buttonWithTitle:@"" target:self action:@selector(swatchClicked:)];
    b.identifier = hex;
    b.bordered = NO;
    b.wantsLayer = YES;
    b.layer.cornerRadius = 8;
    b.layer.backgroundColor = [NSColor colorWithSRGBRed:((value >> 16) & 0xFF) / 255.0
                                                 green:((value >> 8) & 0xFF) / 255.0
                                                  blue:(value & 0xFF) / 255.0
                                                 alpha:1.0].CGColor;
    b.accessibilityLabel = hex;
    b.translatesAutoresizingMaskIntoConstraints = NO;
    [b.widthAnchor constraintEqualToConstant:16].active = YES;
    [b.heightAnchor constraintEqualToConstant:16].active = YES;
    [self.swatchRow addArrangedSubview:b];
  }
}

#pragma mark - Construcción de controles

- (NSTextField*)label:(NSString*)text size:(CGFloat)size mono:(BOOL)mono {
  NSTextField* l = [NSTextField labelWithString:text];
  l.font = mono ? [NSFont monospacedSystemFontOfSize:size weight:NSFontWeightMedium]
                : ThemeFont(size, NSFontWeightRegular);
  l.textColor = (mono && size <= 10) ? ThemeMuted() : ThemeInkSoft();
  return l;
}

- (NSButton*)checkbox:(NSString*)title action:(SEL)action {
  NSButton* b = [RingCheckbox buttonWithTitle:title target:self action:action];
  b.buttonType = NSButtonTypeSwitch;
  b.controlSize = NSControlSizeSmall;
  b.font = ThemeFont(11, NSFontWeightRegular);
  b.contentTintColor = ThemeInk();
  if (title.length) b.accessibilityLabel = title;
  return b;
}

- (NSButton*)textButton:(NSString*)title action:(SEL)action {
  NSButton* b = [RingButton buttonWithTitle:title target:self action:action];
  b.bordered = NO;
  b.font = ThemeFont(12, NSFontWeightRegular);
  b.contentTintColor = ThemeInk();
  b.wantsLayer = YES;
  b.layer.backgroundColor = ThemeCard().CGColor;
  b.layer.borderColor = ThemeBorder().CGColor;
  b.layer.borderWidth = 1;
  b.layer.cornerRadius = 8;
  b.frame = NSMakeRect(0, 0, 0, 26);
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
    v.textColor = ThemeMuted();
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
  NSView* container = [[NSView alloc] init];
  container.wantsLayer = YES;
  container.layer.backgroundColor = ThemeCard().CGColor;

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
  NSPopUpButton* preset = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(0, 0, 226, 26) pullsDown:NO];
  preset.target = self;
  preset.action = @selector(brushPresetChanged:);
  preset.accessibilityLabel = L(@"Preset de pincel");
  preset.controlSize = NSControlSizeSmall;
  preset.font = ThemeFont(12, NSFontWeightRegular);
  [preset.heightAnchor constraintEqualToConstant:26].active = YES;
  [preset.widthAnchor constraintEqualToConstant:226].active = YES;
  self.presetPopup = preset;
  [stack addArrangedSubview:preset];

  NSStackView* presetRow = [[NSStackView alloc] init];
  presetRow.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  presetRow.spacing = 6;
  NSButton* savePreset = [self textButton:L(@"Guardar…") action:@selector(savePreset:)];
  savePreset.font = ThemeFont(11, NSFontWeightRegular);
  [savePreset.widthAnchor constraintEqualToConstant:100].active = YES;
  [savePreset.heightAnchor constraintEqualToConstant:24].active = YES;
  NSButton* deletePreset = [self textButton:L(@"Eliminar") action:@selector(deletePreset:)];
  deletePreset.font = ThemeFont(11, NSFontWeightRegular);
  [deletePreset.widthAnchor constraintEqualToConstant:88].active = YES;
  [deletePreset.heightAnchor constraintEqualToConstant:24].active = YES;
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
  loadPaper.font = ThemeFont(11, NSFontWeightRegular);
  [loadPaper.widthAnchor constraintEqualToConstant:110].active = YES;
  [loadPaper.heightAnchor constraintEqualToConstant:24].active = YES;
  NSButton* clearPaper = [self textButton:L(@"Quitar papel") action:@selector(clearPaper:)];
  clearPaper.font = ThemeFont(11, NSFontWeightRegular);
  [clearPaper.widthAnchor constraintEqualToConstant:96].active = YES;
  [clearPaper.heightAnchor constraintEqualToConstant:24].active = YES;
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
  curveHint.font = ThemeFont(9, NSFontWeightRegular);
  curveHint.textColor = ThemeFaint();
  [stack addArrangedSubview:curveHint];

  NSButton* curveReset = [self textButton:L(@"Restablecer curva") action:@selector(curveReset:)];
  curveReset.font = ThemeFont(11, NSFontWeightRegular);
  [stack addArrangedSubview:curveReset];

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
  // El historial vive en la pestaña del panel derecho; aquí se duplicaba vacío.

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

- (NSColor*)layerTint:(NSString*)name {
  unsigned hash = 0;
  for (NSUInteger i = 0; i < name.length; ++i) hash = hash * 31 + [name characterAtIndex:i];
  CGFloat hues[5] = { 0.03, 0.55, 0.72, 0.12, 0.88 };
  return [NSColor colorWithHue:hues[hash % 5] saturation:0.22 brightness:0.96 alpha:1];
}

- (void)reloadLayers {
  if (!self.layerList) return;
  [self retire:self.layerList.arrangedSubviews];
  int count = [self.canvas layerCount];
  int active = [self.canvas activeLayerIndex];
  for (int i = count - 1; i >= 0; --i) {
    BOOL on = i == active;
    NSString* name = [self.canvas layerNameAtIndex:i];
    NSStackView* row = [[NSStackView alloc] init];
    row.orientation = NSUserInterfaceLayoutOrientationHorizontal;
    row.alignment = NSLayoutAttributeCenterY;
    row.spacing = 6;
    row.wantsLayer = YES;
    row.layer.cornerRadius = 12;
    row.layer.backgroundColor = (on ? ThemeAccentTint() : ThemeCard()).CGColor;
    row.layer.borderWidth = 1;
    row.layer.borderColor = (on ? ThemeAccent() : ThemeBorderSoft()).CGColor;
    row.edgeInsets = NSEdgeInsetsMake(4, 5, 4, 6);
    row.translatesAutoresizingMaskIntoConstraints = NO;
    [row.widthAnchor constraintEqualToConstant:276].active = YES;

    NSImage* eyeImage = [NSImage imageWithSystemSymbolName:
        ([self.canvas layerVisibleAtIndex:i] ? @"eye" : @"eye.slash")
        accessibilityDescription:L(@"Visible")];
    NSButton* eye = [RingButton buttonWithImage:eyeImage target:self
                                         action:@selector(layerVisibility:)];
    eye.tag = i;
    eye.bordered = NO;
    eye.contentTintColor = [self.canvas layerVisibleAtIndex:i] ? ThemeInk() : ThemeFaint();
    eye.accessibilityLabel = [NSString stringWithFormat:@"%@ %d", L(@"Visible"), i + 1];
    eye.translatesAutoresizingMaskIntoConstraints = NO;
    [eye.widthAnchor constraintEqualToConstant:24].active = YES;
    [eye.heightAnchor constraintEqualToConstant:26].active = YES;
    [row addArrangedSubview:eye];

    ChipButton* body = [ChipButton buttonWithTitle:@"" target:self action:@selector(selectLayer:)];
    body.tag = i;
    body.chipRadius = 9;
    body.chipPadding = 0;
    body.fillColor = NSColor.clearColor;
    body.activeFillColor = NSColor.clearColor;
    body.chipBorderColor = NSColor.clearColor;
    body.activeBorderColor = NSColor.clearColor;
    body.accessibilityLabel = name;
    body.translatesAutoresizingMaskIntoConstraints = NO;
    NSStackView* bodyStack = [[NSStackView alloc] init];
    bodyStack.orientation = NSUserInterfaceLayoutOrientationHorizontal;
    bodyStack.alignment = NSLayoutAttributeCenterY;
    bodyStack.spacing = 8;
    bodyStack.edgeInsets = NSEdgeInsetsMake(0, 2, 0, 0);
    bodyStack.translatesAutoresizingMaskIntoConstraints = NO;
    [body addSubview:bodyStack];
    [NSLayoutConstraint activateConstraints:@[
      [bodyStack.topAnchor constraintEqualToAnchor:body.topAnchor],
      [bodyStack.bottomAnchor constraintEqualToAnchor:body.bottomAnchor],
      [bodyStack.leadingAnchor constraintEqualToAnchor:body.leadingAnchor],
      [bodyStack.trailingAnchor constraintEqualToAnchor:body.trailingAnchor],
    ]];
    NSView* thumb = [[NSView alloc] init];
    thumb.wantsLayer = YES;
    thumb.layer.backgroundColor = [self layerTint:name].CGColor;
    thumb.layer.borderColor = ThemeBorder().CGColor;
    thumb.layer.borderWidth = 1;
    thumb.layer.cornerRadius = 6;
    thumb.translatesAutoresizingMaskIntoConstraints = NO;
    [thumb.widthAnchor constraintEqualToConstant:48].active = YES;
    [thumb.heightAnchor constraintEqualToConstant:28].active = YES;
    [bodyStack addArrangedSubview:thumb];
    NSStackView* text = [[NSStackView alloc] init];
    text.orientation = NSUserInterfaceLayoutOrientationVertical;
    text.spacing = 1;
    text.alignment = NSLayoutAttributeLeading;
    NSTextField* field = [NSTextField textFieldWithString:name];
    field.tag = i;
    field.bordered = NO;
    field.drawsBackground = NO;
    field.font = ThemeFont(13, NSFontWeightRegular);
    field.textColor = ThemeInk();
    field.target = self;
    field.action = @selector(layerName:);
    field.accessibilityLabel = [NSString stringWithFormat:@"%@ %d", L(@"Nombre de capa"), i + 1];
    [field.widthAnchor constraintGreaterThanOrEqualToConstant:96].active = YES;
    [text addArrangedSubview:field];
    NSArray* blends = @[ @"Normal", @"Multiplicar", @"Trama", @"Borrar", @"Gris" ];
    int blend = [self.canvas layerBlendAtIndex:i];
    NSString* meta = [NSString stringWithFormat:@"%@ · %.0f %%", blends[MIN(MAX(blend, 0), 4)],
                                                [self.canvas layerOpacityAtIndex:i] * 100];
    if ([self.canvas layerHasMaskAtIndex:i]) meta = [meta stringByAppendingString:L(@" · máscara")];
    NSTextField* sub = [NSTextField labelWithString:meta];
    sub.font = ThemeFont(10, NSFontWeightRegular);
    sub.textColor = ThemeMuted();
    [text addArrangedSubview:sub];
    [bodyStack addArrangedSubview:text];
    [body addSubview:bodyStack];
    [row addArrangedSubview:body];

    if ([self.canvas layerHasMaskAtIndex:i]) {
      NSTextField* mask = [NSTextField labelWithString:@"◐"];
      mask.font = ThemeFont(11, NSFontWeightRegular);
      mask.textColor = ThemeAccent();
      [row addArrangedSubview:mask];
    }

    LayerGripView* grip = [[LayerGripView alloc] initWithFrame:NSMakeRect(0, 0, 10, 16)];
    grip.row = i;
    grip.translatesAutoresizingMaskIntoConstraints = NO;
    [grip.widthAnchor constraintEqualToConstant:10].active = YES;
    [grip.heightAnchor constraintEqualToConstant:16].active = YES;
    grip.toolTip = L(@"Arrastrar para reordenar");
    grip.accessibilityLabel = [NSString stringWithFormat:@"%@ %d", L(@"Reordenar capa"), i + 1];
    __weak AppDelegate* weakRows = self;
    grip.onStep = ^(NSInteger row, int delta) {
      int to = (int)row + (delta > 0 ? 1 : -1);
      if ([weakRows.canvas moveLayerFrom:(int)row to:to]) [weakRows reloadLayers];
    };
    [row addArrangedSubview:grip];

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
  CGFloat sheetHeight = 150 + 30 * names.count;
  NSWindow* w = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, 320, sheetHeight)
                                            styleMask:NSWindowStyleMaskTitled
                                              backing:NSBackingStoreBuffered
                                                defer:NO];
  w.title = L(@"Barra de herramientas");
  w.appearance = [NSAppearance appearanceNamed:NSAppearanceNameAqua];
  NSView* content = w.contentView;
  content.wantsLayer = YES;
  content.layer.backgroundColor = ThemeApp().CGColor;

  NSTextField* heading = [NSTextField labelWithString:L(@"Barra de herramientas")];
  heading.font = ThemeSerif(21);
  heading.textColor = ThemeInk();
  heading.frame = NSMakeRect(20, sheetHeight - 40, 280, 26);
  [content addSubview:heading];

  NSTextField* note = [NSTextField labelWithString:L(@"Marca las que quieras en el raíl.")];
  note.font = ThemeFont(10, NSFontWeightRegular);
  note.textColor = ThemeMuted();
  note.frame = NSMakeRect(20, sheetHeight - 60, 280, 18);
  note.lineBreakMode = NSLineBreakByTruncatingTail;
  [content addSubview:note];

  CGFloat cardH = sheetHeight - 140;
  NSView* card = [[NSView alloc] initWithFrame:NSMakeRect(12, 48, 296, cardH)];
  card.wantsLayer = YES;
  card.layer.backgroundColor = ThemeCard().CGColor;
  card.layer.cornerRadius = 18;
  card.layer.borderWidth = 1;
  card.layer.borderColor = ThemeBorder().CGColor;
  [content addSubview:card];

  NSScrollView* scroll = [[NSScrollView alloc] initWithFrame:NSMakeRect(0, 0, 296, cardH)];
  scroll.hasVerticalScroller = YES;
  scroll.drawsBackground = NO;
  FlippedView* doc = [[FlippedView alloc] initWithFrame:NSMakeRect(0, 0, 296, 30 * names.count + 8)];
  scroll.documentView = doc;
  [card addSubview:scroll];

  for (NSUInteger i = 0; i < names.count; ++i) {
    CGFloat y = 8 + 30 * i;
    NSButton* b = [self checkbox:L(names[i]) action:@selector(toolSwitchChanged:)];
    b.contentTintColor = ThemeAccent();
    b.tag = (NSInteger)i;
    b.frame = NSMakeRect(14, y, 240, 22);
    BOOL visible = YES;
    for (NSButton* railButton in self.toolButtons) if (railButton.tag == (NSInteger)i)
      visible = !railButton.hidden;
    b.state = visible ? NSControlStateValueOn : NSControlStateValueOff;
    b.accessibilityLabel = [NSString stringWithFormat:@"%@ %@", L(@"Mostrar"), L(names[i])];
    [doc addSubview:b];
  }

  ChipButton* all = [ChipButton buttonWithTitle:L(@"Mostrar todas") target:self
                                        action:@selector(showAllTools:)];
  all.frame = NSMakeRect(12, 14, 128, 28);
  all.chipFontSize = 12;
  all.chipPadding = 10;
  all.chipRadius = 9;
  all.accessibilityLabel = L(@"Mostrar todas");
  [content addSubview:all];
  ChipButton* close = [ChipButton buttonWithTitle:L(@"Cerrar") target:self
                                          action:@selector(closeToolSheet:)];
  close.frame = NSMakeRect(228, 14, 80, 28);
  close.chipFontSize = 12;
  close.chipPadding = 10;
  close.chipRadius = 9;
  close.fillColor = ThemeInk();
  close.activeFillColor = ThemeInk();
  close.chipTextColor = NSColor.whiteColor;
  close.activeTextColor = NSColor.whiteColor;
  close.chipBorderColor = NSColor.clearColor;
  close.activeBorderColor = NSColor.clearColor;
  close.accessibilityLabel = L(@"Cerrar");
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

- (NSButton*)historyRow:(NSString*)title tag:(NSInteger)tag redo:(BOOL)redo first:(BOOL)first {
  NSButton* b = [RingButton buttonWithTitle:@"" target:self action:@selector(jumpHistory:)];
  b.tag = tag;
  b.bordered = NO;
  b.wantsLayer = YES;
  b.layer.cornerRadius = 10;
  b.layer.backgroundColor = (first ? ThemeApp() : NSColor.clearColor).CGColor;
  b.translatesAutoresizingMaskIntoConstraints = NO;
  [b.widthAnchor constraintEqualToConstant:276].active = YES;
  [b.heightAnchor constraintEqualToConstant:30].active = YES;
  NSView* dot = [[NSView alloc] init];
  dot.wantsLayer = YES;
  dot.layer.cornerRadius = 2;
  dot.layer.backgroundColor = (redo ? ThemeFaint() : first ? ThemeOrange() : ThemeBorder()).CGColor;
  dot.translatesAutoresizingMaskIntoConstraints = NO;
  [dot.widthAnchor constraintEqualToConstant:7].active = YES;
  [dot.heightAnchor constraintEqualToConstant:7].active = YES;
  [b addSubview:dot];
  [NSLayoutConstraint activateConstraints:@[
    [dot.leadingAnchor constraintEqualToAnchor:b.leadingAnchor constant:10],
    [dot.centerYAnchor constraintEqualToAnchor:b.centerYAnchor],
  ]];
  NSTextField* label = [NSTextField labelWithString:title];
  label.font = ThemeFont(12, NSFontWeightRegular);
  label.textColor = redo ? ThemeFaint() : ThemeInk();
  label.lineBreakMode = NSLineBreakByTruncatingTail;
  label.translatesAutoresizingMaskIntoConstraints = NO;
  [b addSubview:label];
  [NSLayoutConstraint activateConstraints:@[
    [label.leadingAnchor constraintEqualToAnchor:b.leadingAnchor constant:24],
    [label.trailingAnchor constraintEqualToAnchor:b.trailingAnchor constant:-8],
    [label.centerYAnchor constraintEqualToAnchor:b.centerYAnchor],
  ]];
  b.accessibilityLabel = title;
  return b;
}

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
    [self.historyStack addArrangedSubview:[self historyRow:title tag:total redo:YES first:NO]];
  }
  for (NSInteger i = total - 1; i >= from; --i) {
    NSString* title = [NSString stringWithFormat:@"%ld  %@", (long)i + 1,
                                                 [self.canvas historyTitleAtIndex:i]];
    [self.historyStack addArrangedSubview:
        [self historyRow:title tag:i + 1 redo:NO first:i == total - 1]];
  }
  if (total == 0) {
    NSTextField* empty = [NSTextField labelWithString:L(@"Sin pasos todavía")];
    empty.font = ThemeFont(12, NSFontWeightRegular);
    empty.textColor = ThemeMuted();
    empty.alignment = NSTextAlignmentCenter;
    [empty.widthAnchor constraintEqualToConstant:276].active = YES;
    [self.historyStack addArrangedSubview:empty];
  }
  [self.historyStack.superview layoutSubtreeIfNeeded];
  [self.historyStack.enclosingScrollView.contentView
      scrollToPoint:NSMakePoint(0, 0)];
  [self.historyStack.enclosingScrollView reflectScrolledClipView:
      self.historyStack.enclosingScrollView.contentView];
  if (getenv("CSP_KEYTRACE"))
    fprintf(stderr, "historial: %.1f ms\n", (CACurrentMediaTime() - t0) * 1000);
  self.undoButton.enabled = [self.canvas canUndo];
  self.redoButton.enabled = [self.canvas canRedo];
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
  (void)theme;
  // El cromo está dibujado con la paleta clara; la apariencia oscura del sistema
  // sólo cambiaría controles sueltos, así que se fija Aqua.
  self.window.appearance = [NSAppearance appearanceNamed:NSAppearanceNameAqua];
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
  NSWindow* w = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, 560, 300)
                                            styleMask:NSWindowStyleMaskTitled |
                                                      NSWindowStyleMaskClosable
                                              backing:NSBackingStoreBuffered
                                                defer:NO];
  w.title = L(@"Preferencias…");
  w.appearance = [NSAppearance appearanceNamed:NSAppearanceNameAqua];
  NSView* content = w.contentView;
  content.wantsLayer = YES;
  content.layer.backgroundColor = ThemeApp().CGColor;

  NSTextField* title = [NSTextField labelWithString:L(@"Preferencias")];
  title.font = ThemeSerif(22);
  title.textColor = ThemeInk();
  title.frame = NSMakeRect(18, 246, 400, 30);
  [content addSubview:title];

  NSTextField* sub = [NSTextField labelWithString:
      L(@"Ajustes de la aplicación. Los atajos se guardan al salir del campo.")];
  sub.font = ThemeFont(11, NSFontWeightRegular);
  sub.textColor = ThemeMuted();
  sub.frame = NSMakeRect(18, 226, 460, 18);
  [content addSubview:sub];

  NSMutableArray<ChipButton*>* tabs = [NSMutableArray array];
  NSArray* tabNames = @[ L(@"General"), L(@"Atajos") ];
  for (NSUInteger i = 0; i < tabNames.count; ++i) {
    ChipButton* tab = [ChipButton buttonWithTitle:tabNames[i] target:self
                                           action:@selector(prefsTabPressed:)];
    tab.tag = (NSInteger)i;
    tab.frame = NSMakeRect(18 + (CGFloat)i * 116, 186, 110, 30);
    tab.chipRadius = 9;
    tab.chipFontSize = 12;
    tab.chipPadding = 12;
    tab.state = i == 0 ? NSControlStateValueOn : NSControlStateValueOff;
    [content addSubview:tab];
    [tabs addObject:tab];
  }

  NSView* body = [[NSView alloc] initWithFrame:NSMakeRect(12, 12, 536, 164)];
  body.wantsLayer = YES;
  body.layer.backgroundColor = ThemeCard().CGColor;
  body.layer.cornerRadius = 18;
  body.layer.borderWidth = 1;
  body.layer.borderColor = ThemeBorder().CGColor;
  [content addSubview:body];

  NSView* gv = [[NSView alloc] initWithFrame:body.bounds];
  [body addSubview:gv];
  NSTextField* langLabel = [NSTextField labelWithString:L(@"Idioma")];
  langLabel.font = ThemeFont(12, NSFontWeightMedium);
  langLabel.textColor = ThemeInkSoft();
  langLabel.frame = NSMakeRect(16, 104, 120, 20);
  [gv addSubview:langLabel];
  NSPopUpButton* lang = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(150, 100, 200, 28)];
  [lang addItemsWithTitles:@[ @"Español", @"English" ]];
  NSString* current = [NSUserDefaults.standardUserDefaults stringForKey:@"language"] ?: @"es";
  [lang selectItemWithTag:[current isEqualToString:@"en"] ? 1 : 0];
  lang.accessibilityLabel = L(@"Idioma");
  lang.target = self;
  lang.action = @selector(prefsLanguageChanged:);
  lang.bordered = NO;
  lang.wantsLayer = YES;
  lang.layer.backgroundColor = ThemeCard().CGColor;
  lang.layer.borderColor = ThemeBorder().CGColor;
  lang.layer.borderWidth = 1;
  lang.layer.cornerRadius = 8;
  [gv addSubview:lang];

  NSTextField* paperLabel = [NSTextField labelWithString:L(@"Textura de papel")];
  paperLabel.font = ThemeFont(12, NSFontWeightMedium);
  paperLabel.textColor = ThemeInkSoft();
  paperLabel.frame = NSMakeRect(16, 56, 120, 20);
  [gv addSubview:paperLabel];

  ChipButton* loadPaperPrefs = [ChipButton buttonWithTitle:L(@"Cargar papel…")
                                                    target:self action:@selector(loadPaper:)];
  loadPaperPrefs.frame = NSMakeRect(150, 52, 116, 28);
  loadPaperPrefs.chipFontSize = 12;
  loadPaperPrefs.chipPadding = 10;
  loadPaperPrefs.chipRadius = 9;
  loadPaperPrefs.accessibilityLabel = L(@"Cargar papel");
  [gv addSubview:loadPaperPrefs];

  ChipButton* clearPaperPrefs = [ChipButton buttonWithTitle:L(@"Quitar papel")
                                                     target:self action:@selector(clearPaper:)];
  clearPaperPrefs.frame = NSMakeRect(272, 52, 108, 28);
  clearPaperPrefs.chipFontSize = 12;
  clearPaperPrefs.chipPadding = 10;
  clearPaperPrefs.chipRadius = 9;
  clearPaperPrefs.accessibilityLabel = L(@"Quitar papel");
  [gv addSubview:clearPaperPrefs];
  self.prefsPaperClear = clearPaperPrefs;
  [self syncPaperButton];

  NSView* kv = [[NSView alloc] initWithFrame:body.bounds];
  kv.hidden = YES;
  [body addSubview:kv];
  NSScrollView* scroll = [[NSScrollView alloc] initWithFrame:NSMakeRect(14, 52, 508, 96)];
  scroll.hasVerticalScroller = YES;
  scroll.drawsBackground = NO;
  NSStackView* rows = [[NSStackView alloc] init];
  rows.orientation = NSUserInterfaceLayoutOrientationVertical;
  rows.alignment = NSLayoutAttributeLeading;
  rows.spacing = 4;
  rows.translatesAutoresizingMaskIntoConstraints = NO;
  NSArray<NSString*>* actions = KMActionList();
  for (NSUInteger i = 0; i < actions.count; ++i) {
    NSStackView* row = [[NSStackView alloc] init];
    row.orientation = NSUserInterfaceLayoutOrientationHorizontal;
    row.spacing = 8;
    NSTextField* name = [NSTextField labelWithString:KMNameForAction(actions[i])];
    name.font = ThemeFont(12, NSFontWeightRegular);
    name.textColor = ThemeInk();
    [name.widthAnchor constraintEqualToConstant:300].active = YES;
    NSTextField* field = [[NSTextField alloc] initWithFrame:NSMakeRect(0, 0, 46, 22)];
    field.stringValue = KMKeyForAction(actions[i]);
    field.alignment = NSTextAlignmentCenter;
    field.bordered = NO;
    field.drawsBackground = YES;
    field.backgroundColor = ThemeApp();
    field.wantsLayer = YES;
    field.layer.cornerRadius = 7;
    field.layer.borderColor = ThemeBorder().CGColor;
    field.layer.borderWidth = 1;
    field.font = ThemeFont(12, NSFontWeightMedium);
    field.tag = (NSInteger)i;
    field.accessibilityLabel = [NSString stringWithFormat:@"%@ (%@)", L(@"Atajo"),
                                                           KMNameForAction(actions[i])];
    field.target = self;
    field.action = @selector(shortcutChanged:);
    [field.widthAnchor constraintEqualToConstant:46].active = YES;
    [row.heightAnchor constraintEqualToConstant:26].active = YES;
    [row addArrangedSubview:name];
    [row addArrangedSubview:field];
    [rows addArrangedSubview:row];
  }
  [rows.widthAnchor constraintEqualToConstant:470].active = YES;
  FlippedView* doc = [[FlippedView alloc] initWithFrame:NSMakeRect(0, 0, 470, 700)];
  [doc addSubview:rows];
  [rows.topAnchor constraintEqualToAnchor:doc.topAnchor].active = YES;
  [rows.leadingAnchor constraintEqualToAnchor:doc.leadingAnchor].active = YES;
  scroll.documentView = doc;
  [kv addSubview:scroll];

  ChipButton* reset = [ChipButton buttonWithTitle:L(@"Restablecer atajos")
                                            target:self
                                            action:@selector(resetShortcuts:)];
  reset.frame = NSMakeRect(14, 12, 170, 28);
  reset.chipFontSize = 12;
  reset.chipPadding = 12;
  reset.chipRadius = 9;
  reset.accessibilityLabel = L(@"Restablecer atajos");
  [kv addSubview:reset];

  ChipButton* closePrefs = [ChipButton buttonWithTitle:L(@"Cerrar") target:self
                                              action:@selector(closePrefsSheet:)];
  closePrefs.frame = NSMakeRect(446, 12, 76, 28);
  closePrefs.chipFontSize = 12;
  closePrefs.chipPadding = 12;
  closePrefs.chipRadius = 9;
  closePrefs.fillColor = ThemeInk();
  closePrefs.activeFillColor = ThemeInk();
  closePrefs.chipTextColor = NSColor.whiteColor;
  closePrefs.activeTextColor = NSColor.whiteColor;
  closePrefs.chipBorderColor = NSColor.clearColor;
  closePrefs.activeBorderColor = NSColor.clearColor;
  closePrefs.accessibilityLabel = L(@"Cerrar preferencias");
  [body addSubview:closePrefs];
  self.prefsGeneral = gv;
  self.prefsKeys = kv;
  self.prefsTabs = tabs;
  self.prefsTab = 0;
  self.prefsSheet = w;
  [self.window beginSheet:w completionHandler:nil];
}

- (void)closePrefsSheet:(id)sender {
  (void)sender;
  if (self.prefsSheet) [self.window endSheet:self.prefsSheet];
  self.prefsSheet = nil;
}

- (void)prefsTabPressed:(ChipButton*)sender {
  self.prefsTab = sender.tag;
  for (ChipButton* t in self.prefsTabs) t.state = t == sender ? NSControlStateValueOn
                                                             : NSControlStateValueOff;
  self.prefsGeneral.hidden = self.prefsTab != 0;
  self.prefsKeys.hidden = self.prefsTab != 1;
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
  (void)sender;
  NSWindow* w = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, 566, 286)
                                            styleMask:NSWindowStyleMaskTitled
                                              backing:NSBackingStoreBuffered
                                                defer:NO];
  w.title = L(@"Atajos y gestos");
  w.appearance = [NSAppearance appearanceNamed:NSAppearanceNameAqua];
  NSView* content = w.contentView;
  content.wantsLayer = YES;
  content.layer.backgroundColor = ThemeApp().CGColor;

  NSTextField* title = [NSTextField labelWithString:L(@"Atajos y gestos")];
  title.font = ThemeSerif(21);
  title.textColor = ThemeInk();
  title.frame = NSMakeRect(20, 230, 500, 28);
  [content addSubview:title];

  NSView* card = [[NSView alloc] initWithFrame:NSMakeRect(12, 60, 542, 156)];
  card.wantsLayer = YES;
  card.layer.backgroundColor = ThemeCard().CGColor;
  card.layer.cornerRadius = 18;
  card.layer.borderWidth = 1;
  card.layer.borderColor = ThemeBorder().CGColor;
  [content addSubview:card];

  NSTextField* body = [NSTextField labelWithString:
      @"B pincel · N lápiz · E borrador · G relleno · L línea\n"
       "R rectángulo · O elipse · I cuentagotas · H mano · M marco\n"
       "Q lazo · W varita · T transformar · X intercambiar colores\n"
       "⌘Z/⌘⇧Z deshacer y rehacer · ⌘A/⌘D seleccionar y deseleccionar\n"
       "⇧⌘I invertir · ⌘K recortar · ⌘S guardar · ⌘O abrir · ⇧⌘E exportar\n"
       "⌥ o espacio + arrastrar mueve · rueda o pellizco zoom · ⌘0 ajustar\n\n"
       "Clic derecho en el lienzo abre el menú radial de herramientas."];
  body.font = [NSFont monospacedSystemFontOfSize:11 weight:NSFontWeightRegular];
  body.textColor = ThemeInkSoft();
  body.frame = NSMakeRect(18, 18, 506, 120);
  body.lineBreakMode = NSLineBreakByWordWrapping;
  body.maximumNumberOfLines = 0;
  [card addSubview:body];

  ChipButton* ok = [ChipButton buttonWithTitle:L(@"Entendido") target:self
                                       action:@selector(closeHelpSheet:)];
  ok.chipFontSize = 12;
  ok.chipPadding = 14;
  ok.chipRadius = 9;
  ok.fillColor = ThemeInk();
  ok.activeFillColor = ThemeInk();
  ok.chipTextColor = NSColor.whiteColor;
  ok.activeTextColor = NSColor.whiteColor;
  ok.chipBorderColor = NSColor.clearColor;
  ok.activeBorderColor = NSColor.clearColor;
  ok.keyEquivalent = @"\r";
  ok.frame = NSMakeRect(446, 16, 108, 30);
  ok.accessibilityLabel = L(@"Cerrar ayuda");
  [content addSubview:ok];

  self.helpSheet = w;
  [self.window beginSheet:w completionHandler:nil];
  [w makeFirstResponder:ok];
}

- (void)closeHelpSheet:(id)sender {
  (void)sender;
  if (self.helpSheet) [self.window endSheet:self.helpSheet];
  self.helpSheet = nil;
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

- (void)windowResized:(NSNotification*)note {
  (void)note;
  [self adaptHeader];
}

- (void)adaptHeader {
  NSView* header = self.headerTitle.superview;
  if (!header) return;
  CGFloat w = header.bounds.size.width;
  if (w <= 0) w = self.window.contentLayoutRect.size.width;
  // Los presets de cabecera y la etiqueta PL sólo caben en ventanas anchas.
  BOOL showPresets = w >= 1600;
  BOOL showTag = w >= 1460;
  if (self.headerPresets.hidden != !showPresets) {
    self.headerPresets.hidden = !showPresets;
    self.presetsZero.active = !showPresets;
  }
  if (self.headerTag.hidden != !showTag) {
    self.headerTag.hidden = !showTag;
    self.tagZero.active = !showTag;
  }
}

- (void)syncToolButtons {
  for (NSButton* b in self.toolButtons) {
    BOOL on = b.tag == self.canvas.tool;
    b.state = on ? NSControlStateValueOn : NSControlStateValueOff;
    b.contentTintColor = on ? ThemeLime() : ThemeInk();
  }
}

- (void)syncSelectionControls {
  [self.selectModePopup selectItemWithTag:self.canvas.selectMode];
  self.wandToleranceSlider.doubleValue = self.canvas.wandTolerance * 100.0;
  BOOL wand = self.canvas.tool == CanvasToolWand;
  self.wandToleranceSlider.enabled = wand;
}

- (void)tintSlidersIn:(NSView*)root {
  for (NSView* v in root.subviews) {
    if ([v isKindOfClass:NSSlider.class] && [v respondsToSelector:@selector(setTrackFillColor:)])
      [(NSSlider*)v setTrackFillColor:ThemeAccent()];
    [self tintSlidersIn:v];
  }
}

- (void)syncControls {
  [self adaptHeader];
  [self syncSelectionControls];
  self.zoomLabel.stringValue = [NSString stringWithFormat:@"%.0f %%", self.canvas.zoom * 100.0];
  self.rotationLabel.stringValue = [NSString stringWithFormat:@"%.0f°", self.canvas.rotation];
  self.radialButton.wheelColor = self.canvas.currentColor;
  [self.radialButton setNeedsDisplay:YES];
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
    double value = [map[key] doubleValue];
    NSString* text = @"";
    switch (key.integerValue) {
      case 0: text = [NSString stringWithFormat:@"%.0f px", value]; break;
      case 2: case 3: case 5: case 7: case 10:
        text = [NSString stringWithFormat:@"%.0f %%", value * 100]; break;
      default: text = [NSString stringWithFormat:@"%.2f", value]; break;
    }
    [(NSSlider*)self.sliders[key] setDoubleValue:value];
    [(NSSlider*)self.ctxSliders[key] setDoubleValue:value];
    [(NSTextField*)self.values[key] setStringValue:text];
    [(NSTextField*)self.ctxValues[key] setStringValue:text];
  }
  [self syncToolButtons];
  [self syncContext];
  self.colorWell.color = self.canvas.currentColor;
  [self syncColorControls];
  [self syncFollow:self.followButton];
  [self syncCurve];
  [self syncPaperButton];
  self.activeLayerLabel.stringValue =
      [NSString stringWithFormat:L(@"Capa activa: %@"), [self.canvas layerNameAtIndex:[self.canvas activeLayerIndex]]];
  self.activeOpacityLabel.stringValue = [NSString stringWithFormat:@"%.0f %%",
      [self.canvas layerOpacityAtIndex:[self.canvas activeLayerIndex]] * 100];
  self.activeOpacitySlider.doubleValue = [self.canvas layerOpacityAtIndex:[self.canvas activeLayerIndex]];
  [self.activeBlendPopup selectItemAtIndex:[self.canvas layerBlendAtIndex:[self.canvas activeLayerIndex]]];
  self.undoButton.enabled = [self.canvas canUndo];
  self.redoButton.enabled = [self.canvas canRedo];
  self.headerMeta.text = [NSString stringWithFormat:@"· La hora dorada · %d×%d",
      self.canvas.canvasWidth, self.canvas.canvasHeight];
}

- (void)syncContext {
  NSString* name = @"Pincel";
  NSString* symbol = @"paintbrush.pointed.fill";
  switch (self.canvas.tool) {
    case CanvasToolPencil: name = @"Lápiz"; symbol = @"pencil"; break;
    case CanvasToolEraser: name = @"Borrador"; symbol = @"eraser"; break;
    case CanvasToolFill: name = @"Relleno"; symbol = @"paintbucket"; break;
    case CanvasToolLine: name = @"Línea"; symbol = @"line.diagonal"; break;
    case CanvasToolRect: name = @"Formas"; symbol = @"square.on.circle"; break;
    case CanvasToolEllipse: name = @"Elipse"; symbol = @"circle"; break;
    case CanvasToolPicker: name = @"Cuentagotas"; symbol = @"eyedropper"; break;
    case CanvasToolHand: name = @"Mano"; symbol = @"hand.raised.fill"; break;
    case CanvasToolSelectRect: name = @"Seleccionar"; symbol = @"rectangle.dashed"; break;
    case CanvasToolLasso: name = @"Lazo"; symbol = @"lasso"; break;
    case CanvasToolWand: name = @"Varita mágica"; symbol = @"wand.and.stars"; break;
    case CanvasToolTransform: name = @"Transformar"; symbol = @"arrow.up.and.down.and.arrow.left.and.right"; break;
    default: break;
  }
  self.contextTool.stringValue = L(name);
  self.contextIcon.image = [NSImage imageWithSystemSymbolName:symbol accessibilityDescription:name];
  int preset = self.lastPresetIndex;
  self.contextBrush.stringValue = preset >= 0 && preset < [self.canvas brushPresetCount]
      ? [@"· " stringByAppendingString:[self.canvas brushPresetNameAtIndex:preset]] : @"";
  self.pressureToggle.state = self.canvas.pressureSize > 0.01 ? NSControlStateValueOn
                                                              : NSControlStateValueOff;
  self.symToggle.state = self.canvas.guideMode == GuideSymmetryV ? NSControlStateValueOn
                                                                : NSControlStateValueOff;
  self.guideToggle.state = self.canvas.guideMode == GuidePerspective ? NSControlStateValueOn
                                                                    : NSControlStateValueOff;
  self.refToggle.state = self.canvas.fillReference ? NSControlStateValueOn : NSControlStateValueOff;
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
  self.colorWell.color = c;
  CGFloat h = 0, sat = 0, bri = 0, alpha = 1;
  [c getHue:&h saturation:&sat brightness:&bri alpha:&alpha];
  self.hueSlider.doubleValue = h * 359.0;
  self.hueLabel.stringValue = [NSString stringWithFormat:L(@"Tono %.0f°"), h * 359.0];
  self.wheel.color = c;
  [self.wheel setNeedsDisplay:YES];
  [self syncColorModes];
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

- (void)syncPaperButton {
  BOOL has = [self.canvas hasPaperTexture];
  self.paperDelete.enabled = has;
  self.prefsPaperClear.enabled = has;
}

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

- (void)closeWindow:(id)sender { (void)sender; [self.window performClose:nil]; }
- (void)miniaturizeWindow:(id)sender { (void)sender; [self.window miniaturize:nil]; }
- (void)zoomWindow:(id)sender { (void)sender; [self.window zoom:nil]; }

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
  w.appearance = [NSAppearance appearanceNamed:NSAppearanceNameAqua];
  NSView* content = w.contentView;
  content.wantsLayer = YES;
  content.layer.backgroundColor = ThemeApp().CGColor;

  NSTextField* title = [NSTextField labelWithString:w.title];
  title.font = ThemeSerif(21);
  title.textColor = ThemeInk();
  title.frame = NSMakeRect(20, 258, 340, 26);
  [content addSubview:title];

  NSView* card = [[NSView alloc] initWithFrame:NSMakeRect(12, 56, 356, 170)];
  card.wantsLayer = YES;
  card.layer.backgroundColor = ThemeCard().CGColor;
  card.layer.cornerRadius = 18;
  card.layer.borderWidth = 1;
  card.layer.borderColor = ThemeBorder().CGColor;
  [content addSubview:card];

  NSTextField* note = [NSTextField labelWithString:
      replace ? L(@"Tamaño en píxeles (16–8000).")
              : L(@"Tamaño en píxeles (16–8000). Redimensionar no borra el contenido.")];
  note.font = ThemeFont(10, NSFontWeightRegular);
  note.textColor = ThemeMuted();
  note.frame = NSMakeRect(20, 236, 340, 18);
  note.lineBreakMode = NSLineBreakByTruncatingTail;
  [content addSubview:note];

  NSTextField* presetLabel = [NSTextField labelWithString:L(@"Tamaño predefinido")];
  presetLabel.font = ThemeFont(10, NSFontWeightMedium);
  presetLabel.textColor = ThemeMuted();
  presetLabel.frame = NSMakeRect(28, 196, 200, 14);
  [content addSubview:presetLabel];
  NSPopUpButton* preset = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(28, 166, 324, 26)];
  [preset addItemsWithTitles:@[ L(@"Personalizado"), L(@"Pantalla 1920×1080"), L(@"A4 300 ppp"),
                                L(@"Cuadrada 1500"), L(@"Pizarra 2400×1800") ]];
  preset.accessibilityLabel = L(@"Tamaño predefinido");
  preset.controlSize = NSControlSizeSmall;
  preset.font = ThemeFont(12, NSFontWeightRegular);
  preset.target = self;
  preset.action = @selector(sizePresetChanged:);
  preset.bordered = NO;
  preset.wantsLayer = YES;
  preset.layer.backgroundColor = ThemeCard().CGColor;
  preset.layer.borderColor = ThemeBorder().CGColor;
  preset.layer.borderWidth = 1;
  preset.layer.cornerRadius = 8;
  [content addSubview:preset];

  NSTextField* wl = [NSTextField labelWithString:L(@"Ancho")];
  NSTextField* hl = [NSTextField labelWithString:L(@"Alto")];
  wl.font = hl.font = ThemeFont(10, NSFontWeightMedium);
  wl.textColor = hl.textColor = ThemeMuted();
  wl.frame = NSMakeRect(28, 140, 160, 14);
  hl.frame = NSMakeRect(200, 140, 160, 14);
  NSTextField* wf = [[NSTextField alloc] initWithFrame:NSMakeRect(28, 110, 158, 26)];
  NSTextField* hf = [[NSTextField alloc] initWithFrame:NSMakeRect(200, 110, 152, 26)];
  wf.accessibilityLabel = L(@"Ancho");
  hf.accessibilityLabel = L(@"Alto");
  wf.stringValue = [NSString stringWithFormat:@"%d", replace ? 2400 : self.canvas.canvasWidth];
  for (NSTextField* f in @[ wf, hf ]) {
    f.font = [NSFont monospacedSystemFontOfSize:13 weight:NSFontWeightMedium];
    f.bordered = NO;
    f.drawsBackground = YES;
    f.backgroundColor = ThemeApp();
    f.wantsLayer = YES;
    f.layer.cornerRadius = 8;
    f.layer.borderColor = ThemeBorder().CGColor;
    f.layer.borderWidth = 1;
  }
  hf.stringValue = [NSString stringWithFormat:@"%d", replace ? 1800 : self.canvas.canvasHeight];
  [content addSubview:wl];
  [content addSubview:hl];
  [content addSubview:wf];
  [content addSubview:hf];

  NSMutableArray<ChipButton*>* orient = [NSMutableArray array];
  NSArray* orientNames = @[ L(@"Horizontal"), L(@"Vertical") ];
  for (NSUInteger i = 0; i < orientNames.count; ++i) {
    ChipButton* c = [ChipButton buttonWithTitle:orientNames[i] target:self
                                         action:@selector(sizeOrientationPressed:)];
    c.tag = (NSInteger)i;
    c.chipFontSize = 12;
    c.chipPadding = 12;
    c.chipRadius = 9;
    c.state = i == 0 ? NSControlStateValueOn : NSControlStateValueOff;
    c.frame = NSMakeRect(28 + (CGFloat)i * 166, 72, 158, 28);
    c.accessibilityLabel = [NSString stringWithFormat:@"%@ %@", L(@"Orientación"), orientNames[i]];
    [content addSubview:c];
    [orient addObject:c];
  }

  ChipButton* cancel = [ChipButton buttonWithTitle:L(@"Cancelar") target:self
                                           action:@selector(cancelSizeSheet:)];
  cancel.chipFontSize = 12;
  cancel.chipPadding = 12;
  cancel.chipRadius = 9;
  cancel.chipBorderColor = ThemeBorder();
  cancel.frame = NSMakeRect(186, 16, 86, 30);
  cancel.keyEquivalent = @"\e";
  [content addSubview:cancel];
  ChipButton* ok = [ChipButton buttonWithTitle:replace ? L(@"Crear") : L(@"Aplicar")
                                       target:self
                                       action:@selector(applySizeSheet:)];
  ok.chipFontSize = 12;
  ok.chipPadding = 12;
  ok.chipRadius = 9;
  ok.fillColor = ThemeInk();
  ok.activeFillColor = ThemeInk();
  ok.chipTextColor = NSColor.whiteColor;
  ok.activeTextColor = NSColor.whiteColor;
  ok.chipBorderColor = NSColor.clearColor;
  ok.activeBorderColor = NSColor.clearColor;
  ok.frame = NSMakeRect(278, 16, 86, 30);
  ok.keyEquivalent = @"\r";
  [content addSubview:ok];

  self.sizeSheet = w;
  self.sizeWidthField = wf;
  self.sizeHeightField = hf;
  self.sizeOrient = orient;
  self.sizePortrait = NO;
  self.sizeReplace = replace;
  [self.window beginSheet:w completionHandler:nil];
}

- (void)sizePresetChanged:(NSPopUpButton*)sender {
  int widths[] = {0, 1920, 2480, 1500, 2400};
  int heights[] = {0, 1080, 3508, 1500, 1800};
  NSInteger tag = sender.indexOfSelectedItem;
  if (tag <= 0 || tag >= 5) return;
  self.sizeWidthField.intValue = self.sizePortrait ? heights[tag] : widths[tag];
  self.sizeHeightField.intValue = self.sizePortrait ? widths[tag] : heights[tag];
}

- (void)sizeOrientationPressed:(ChipButton*)sender {
  BOOL portrait = sender.tag == 1;
  for (ChipButton* c in self.sizeOrient) c.state = c == sender ? NSControlStateValueOn
                                                              : NSControlStateValueOff;
  if (portrait == self.sizePortrait) return;
  self.sizePortrait = portrait;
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
  setvbuf(stderr, NULL, _IONBF, 0);
  setvbuf(stdout, NULL, _IONBF, 0);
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
