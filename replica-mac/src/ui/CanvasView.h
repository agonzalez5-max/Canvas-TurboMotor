#import <Cocoa/Cocoa.h>

// Vista de lienzo. Sólo se incluye desde Objective-C++ (.mm).
@interface CanvasView : NSView

@property(nonatomic, assign) CGFloat zoom;
@property(nonatomic, readonly) BOOL eraserActive;
@property(nonatomic, copy) void (^onStatus)(NSString* text);
@property(nonatomic, copy) void (^onToolChanged)(void);

- (void)selectBrush;
- (void)selectEraser;
- (void)setColor:(NSColor*)color;
- (void)setRadius:(CGFloat)radius;
- (void)setHardness:(CGFloat)hardness;
- (void)undo;
- (void)redo;
- (void)clearCanvas;
- (void)fitToWindow;
- (void)rotateBy:(CGFloat)radians;
- (BOOL)exportPNGTo:(NSURL*)url error:(NSError**)error;
- (void)selftestStart;
- (void)selftestPush;
- (void)selftestEnd;
- (void)printMetrics;

@end
