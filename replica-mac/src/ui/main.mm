#import <Cocoa/Cocoa.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>

#include <cmath>
#include <cstdlib>

#import "CanvasView.h"

@interface AppDelegate : NSObject <NSApplicationDelegate>
@property(nonatomic, strong) NSWindow* window;
@property(nonatomic, strong) CanvasView* canvas;
@property(nonatomic, strong) NSTextField* status;
@property(nonatomic, strong) NSButton* brushButton;
@property(nonatomic, strong) NSButton* eraserButton;
@end

@implementation AppDelegate

- (void)applicationDidFinishLaunching:(NSNotification*)note {
  (void)note;
  [self buildMenu];

  NSRect frame = NSMakeRect(0, 0, 1280, 820);
  self.window = [[NSWindow alloc]
      initWithContentRect:frame
                styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable |
                          NSWindowStyleMaskMiniaturizable | NSWindowStyleMaskResizable
                  backing:NSBackingStoreBuffered
                    defer:NO];
  self.window.title = @"Réplica CSP — F1 (B/E · [ ] · ⌥ o espacio mover · r rotar · ⌘0 ajustar · rueda zoom)";
  self.window.minSize = NSMakeSize(720, 520);
  [self.window center];

  NSView* root = [[NSView alloc] initWithFrame:frame];
  root.autoresizingMask = NSViewWidthSizable | NSViewHeightSizable;

  // Barra superior.
  NSStackView* bar = [[NSStackView alloc] initWithFrame:NSMakeRect(0, 780, 1280, 40)];
  bar.orientation = NSUserInterfaceLayoutOrientationHorizontal;
  bar.spacing = 10;
  bar.edgeInsets = NSEdgeInsetsMake(6, 12, 6, 12);
  bar.autoresizingMask = NSViewWidthSizable | NSViewMinYMargin;

  self.brushButton = [NSButton buttonWithTitle:@"Pincel" target:self action:@selector(useBrush:)];
  self.eraserButton = [NSButton buttonWithTitle:@"Borrador" target:self action:@selector(useEraser:)];
  self.brushButton.bezelStyle = NSBezelStyleRounded;
  self.eraserButton.bezelStyle = NSBezelStyleRounded;

  NSColorWell* well = [[NSColorWell alloc] initWithFrame:NSMakeRect(0, 0, 44, 28)];
  well.color = [NSColor colorWithSRGBRed:0.12 green:0.35 blue:0.85 alpha:1.0];
  [well setTarget:self];
  [well setAction:@selector(colorChanged:)];

  NSSlider* size = [NSSlider sliderWithValue:18 minValue:1 maxValue:200 target:self action:@selector(sizeChanged:)];
  size.frame = NSMakeRect(0, 0, 160, 24);
  NSSlider* hard = [NSSlider sliderWithValue:0.55 minValue:0 maxValue:1 target:self action:@selector(hardnessChanged:)];
  hard.frame = NSMakeRect(0, 0, 120, 24);

  [bar addArrangedSubview:self.brushButton];
  [bar addArrangedSubview:self.eraserButton];
  [bar addArrangedSubview:[self label:@"Color"]];
  [bar addArrangedSubview:well];
  [bar addArrangedSubview:[self label:@"Tamaño"]];
  [bar addArrangedSubview:size];
  [bar addArrangedSubview:[self label:@"Dureza"]];
  [bar addArrangedSubview:hard];

  self.canvas = [[CanvasView alloc] initWithFrame:NSMakeRect(0, 28, 1280, 752)];
  self.canvas.autoresizingMask = NSViewWidthSizable | NSViewHeightSizable;
  __weak AppDelegate* weakSelf = self;
  self.canvas.onStatus = ^(NSString* text) { weakSelf.status.stringValue = text; };
  self.canvas.onToolChanged = ^{ weakSelf.brushButton.state = weakSelf.canvas.eraserActive ? NSControlStateValueOff : NSControlStateValueOn; weakSelf.eraserButton.state = weakSelf.canvas.eraserActive ? NSControlStateValueOn : NSControlStateValueOff; };

  self.status = [self label:@"listo"];
  self.status.frame = NSMakeRect(12, 4, 1200, 20);
  self.status.autoresizingMask = NSViewWidthSizable | NSViewMaxYMargin;
  self.status.font = [NSFont monospacedSystemFontOfSize:11 weight:NSFontWeightRegular];

  [root addSubview:bar];
  [root addSubview:self.canvas];
  [root addSubview:self.status];

  self.window.contentView = root;
  [self.window makeKeyAndOrderFront:nil];
  [NSApp activateIgnoringOtherApps:YES];
  [self.window makeFirstResponder:self.canvas];
  [self.canvas fitToWindow];
  [self updateToolButtons];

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

- (NSTextField*)label:(NSString*)text {
  NSTextField* l = [NSTextField labelWithString:text];
  l.font = [NSFont systemFontOfSize:12];
  l.textColor = NSColor.secondaryLabelColor;
  return l;
}

- (void)buildMenu {
  NSMenu* main = [NSMenu new];

  NSMenuItem* appItem = [NSMenuItem new];
  [main addItem:appItem];
  NSMenu* appMenu = [NSMenu new];
  [appMenu addItemWithTitle:@"Acerca de" action:@selector(orderFrontStandardAboutPanel:) keyEquivalent:@""];
  [appMenu addItem:[NSMenuItem separatorItem]];
  [appMenu addItemWithTitle:@"Salir" action:@selector(terminate:) keyEquivalent:@"q"];
  appItem.submenu = appMenu;

  NSMenuItem* fileItem = [NSMenuItem new];
  [main addItem:fileItem];
  NSMenu* fileMenu = [NSMenu new];
  [fileMenu addItemWithTitle:@"Exportar PNG…" action:@selector(exportPNG:) keyEquivalent:@"s"];
  fileItem.submenu = fileMenu;

  NSMenuItem* editItem = [NSMenuItem new];
  [main addItem:editItem];
  NSMenu* editMenu = [NSMenu new];
  [editMenu addItemWithTitle:@"Deshacer" action:@selector(undo:) keyEquivalent:@"z"];
  NSMenuItem* redo = [editMenu addItemWithTitle:@"Rehacer" action:@selector(redo:) keyEquivalent:@"z"];
  redo.keyEquivalentModifierMask = NSEventModifierFlagCommand | NSEventModifierFlagShift;
  [editMenu addItemWithTitle:@"Limpiar lienzo" action:@selector(clearCanvas:) keyEquivalent:@""];
  editItem.submenu = editMenu;

  NSMenuItem* viewItem = [NSMenuItem new];
  [main addItem:viewItem];
  NSMenu* viewMenu = [NSMenu new];
  [viewMenu addItemWithTitle:@"Ajustar a ventana" action:@selector(fitToWindow:) keyEquivalent:@"0"];
  [viewMenu addItemWithTitle:@"Tamaño real" action:@selector(actualSize:) keyEquivalent:@"1"];
  [viewMenu addItem:[NSMenuItem separatorItem]];
  [viewMenu addItemWithTitle:@"Rotar 15°" action:@selector(rotateCW:) keyEquivalent:@"r"];
  NSMenuItem* ccw = [viewMenu addItemWithTitle:@"Rotar -15°" action:@selector(rotateCCW:) keyEquivalent:@"r"];
  ccw.keyEquivalentModifierMask = NSEventModifierFlagCommand | NSEventModifierFlagShift;
  viewItem.submenu = viewMenu;

  NSApp.mainMenu = main;
}

- (void)useBrush:(id)sender { (void)sender; [self.canvas selectBrush]; [self updateToolButtons]; }
- (void)useEraser:(id)sender { (void)sender; [self.canvas selectEraser]; [self updateToolButtons]; }

- (void)updateToolButtons {
  BOOL eraser = self.canvas.eraserActive;
  self.brushButton.state = eraser ? NSControlStateValueOff : NSControlStateValueOn;
  self.eraserButton.state = eraser ? NSControlStateValueOn : NSControlStateValueOff;
}
- (void)colorChanged:(NSColorWell*)sender { [self.canvas setColor:sender.color]; }
- (void)sizeChanged:(NSSlider*)sender { [self.canvas setRadius:sender.doubleValue]; }
- (void)hardnessChanged:(NSSlider*)sender { [self.canvas setHardness:sender.doubleValue]; }

- (void)undo:(id)sender { (void)sender; [self.canvas undo]; }
- (void)redo:(id)sender { (void)sender; [self.canvas redo]; }
- (void)clearCanvas:(id)sender { (void)sender; [self.canvas clearCanvas]; }
- (void)fitToWindow:(id)sender { (void)sender; [self.canvas fitToWindow]; }
- (void)actualSize:(id)sender {
  (void)sender;
  self.canvas.zoom = 1.0;
  [self.canvas setNeedsDisplay:YES];
}
- (void)rotateCW:(id)sender { (void)sender; [self.canvas rotateBy:M_PI / 12]; }
- (void)rotateCCW:(id)sender { (void)sender; [self.canvas rotateBy:-M_PI / 12]; }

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

- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication*)app {
  (void)app;
  return YES;
}

@end

int main(int argc, const char* argv[]) {
  @autoreleasepool {
    NSApplication* app = NSApplication.sharedApplication;
    AppDelegate* delegate = [AppDelegate new];
    app.delegate = delegate;
    [app setActivationPolicy:NSApplicationActivationPolicyRegular];
    [app run];
    (void)argc; (void)argv;
  }
  return 0;
}
