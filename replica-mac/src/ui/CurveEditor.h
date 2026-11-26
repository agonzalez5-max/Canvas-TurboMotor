// CurveEditor.h — editor compacto de curva de presión (hasta 4 puntos, sólo Y).
// El eje X se reparte por igual para que el trazo sea predecible.
#import <Cocoa/Cocoa.h>

@interface CurveEditor : NSView

@property(nonatomic, copy) void (^onChange)(void);

- (int)pointCount;
- (NSPoint)pointAtIndex:(int)index;
- (void)setPointCount:(int)count;
- (void)setPoint:(NSPoint)point atIndex:(int)index;
- (void)removePointAtIndex:(int)index;

@end
