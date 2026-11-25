// CurveEditor.h — editor compacto de curva de presión (4 puntos, sólo Y).
// El eje X queda fijo en 0, 1/3, 2/3 y 1 para que el trazo sea predecible.
#import <Cocoa/Cocoa.h>

@interface CurveEditor : NSView

@property(nonatomic, copy) void (^onChange)(void);

- (int)pointCount;
- (NSPoint)pointAtIndex:(int)index;
- (void)setPointCount:(int)count;
- (void)setPoint:(NSPoint)point atIndex:(int)index;

@end
