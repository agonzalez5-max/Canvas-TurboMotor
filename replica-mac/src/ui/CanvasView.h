#import <Cocoa/Cocoa.h>

#include <vector>

class TileCanvas;

typedef NS_ENUM(NSInteger, GuideMode) {
  GuideNone = 0,
  GuideSymmetryV,
  GuideSymmetryH,
  GuidePerspective,
};

typedef NS_ENUM(NSInteger, CanvasTool) {
  CanvasToolBrush = 0,
  CanvasToolPencil,
  CanvasToolEraser,
  CanvasToolFill,
  CanvasToolLine,
  CanvasToolRect,
  CanvasToolEllipse,
  CanvasToolPicker,
  CanvasToolHand,
  CanvasToolSelectRect,
  CanvasToolLasso,
  CanvasToolWand,
  CanvasToolTransform,
};

// Vista de lienzo. Sólo se incluye desde Objective-C++ (.mm).
@interface CanvasView : NSView

@property(nonatomic, assign) CanvasTool tool;
@property(nonatomic, assign) CGFloat zoom;
@property(nonatomic, assign) CGFloat rotation;
@property(nonatomic, readonly) int canvasWidth;
@property(nonatomic, readonly) int canvasHeight;

@property(nonatomic, copy) void (^onStatus)(NSString* text);
@property(nonatomic, copy) void (^onToolChanged)(void);
@property(nonatomic, copy) void (^onBrushChanged)(void);
@property(nonatomic, copy) void (^onViewChanged)(void);
@property(nonatomic, copy) void (^onColorPicked)(NSColor* color);
@property(nonatomic, copy) void (^onSelectionChanged)(void);
@property(nonatomic, copy) void (^onHistoryChanged)(void);
@property(nonatomic, copy) void (^onRadialMenu)(NSEvent* event);

// Pincel activo.
@property(nonatomic, readonly) CGFloat brushRadius;
@property(nonatomic, readonly) CGFloat brushHardness;
@property(nonatomic, readonly) CGFloat brushOpacity;
@property(nonatomic, readonly) CGFloat brushFlow;
@property(nonatomic, readonly) CGFloat brushSpacing;
@property(nonatomic, readonly) CGFloat brushSmoothing;
@property(nonatomic, readonly) CGFloat pressureSize;
@property(nonatomic, readonly) CGFloat pressureOpacity;
@property(nonatomic, readonly) CGFloat brushRoundness;
@property(nonatomic, readonly) CGFloat brushAngle;
@property(nonatomic, readonly) CGFloat tiltSize;
@property(nonatomic, readonly) CGFloat taperIn;
@property(nonatomic, readonly) CGFloat taperOut;
@property(nonatomic, readonly) CGFloat stabilizeHold;
@property(nonatomic, readonly) CGFloat brushGrain;
@property(nonatomic, readonly) NSColor* currentColor;
@property(nonatomic, readonly) NSString* toolName;
- (void)setAngleFollowsDirection:(BOOL)value;
- (BOOL)angleFollowsDirection;

- (void)setColor:(NSColor*)color;
- (void)setRadius:(CGFloat)radius;
- (void)setHardness:(CGFloat)hardness;
- (void)setOpacity:(CGFloat)opacity;
- (void)setFlow:(CGFloat)flow;
- (void)setSpacing:(CGFloat)spacing;
- (void)setSmoothing:(CGFloat)smoothing;
- (void)setPressureSize:(CGFloat)value;
- (void)setPressureOpacity:(CGFloat)value;
- (void)setRoundness:(CGFloat)value;
- (void)setAngleDegrees:(CGFloat)degrees;
- (void)setTiltSize:(CGFloat)value;
- (void)setTaperIn:(CGFloat)value;
- (void)setTaperOut:(CGFloat)value;
- (void)setStabilizeHold:(CGFloat)value;
- (void)setBrushGrain:(CGFloat)value;
- (BOOL)setPaperTextureFromURL:(NSURL*)url error:(NSError**)error;
- (void)clearPaperTexture;
- (BOOL)hasPaperTexture;
- (void)setFillTolerance:(CGFloat)value;
- (CGFloat)fillTolerance;

// Capas (la vista usa la capa activa para dibujar).
- (int)layerCount;
- (int)activeLayerIndex;
- (NSString*)layerNameAtIndex:(int)index;
- (BOOL)layerVisibleAtIndex:(int)index;
- (CGFloat)layerOpacityAtIndex:(int)index;
- (void)selectLayer:(int)index;
- (void)addLayer;
- (void)deleteActiveLayer;
- (void)duplicateActiveLayer;
- (void)moveActiveLayerBy:(int)delta;
- (BOOL)moveLayerFrom:(int)from to:(int)to;
- (void)setLayerVisible:(BOOL)visible atIndex:(int)index;
- (void)setLayerOpacity:(CGFloat)opacity atIndex:(int)index;
- (void)renameLayerAtIndex:(int)index to:(NSString*)name;
- (int)layerBlendAtIndex:(int)index;
- (void)setLayerBlend:(int)blend atIndex:(int)index;
- (BOOL)layerHasMaskAtIndex:(int)index;
- (void)toggleLayerMaskAtIndex:(int)index;
- (BOOL)activeLayerLocked;
- (int)brushPresetCount;
- (NSString*)brushPresetNameAtIndex:(int)index;
- (BOOL)brushPresetIsUserAtIndex:(int)index;
- (BOOL)saveCurrentPresetNamed:(NSString*)name error:(NSError**)error;
- (BOOL)deleteBrushPresetAtIndex:(int)index error:(NSError**)error;
- (void)applyBrushPresetAtIndex:(int)index;

// Curvas de dinámica: 0 tamaño, 1 opacidad, 2 flujo. Puntos normalizados 0..1.
- (int)pressureCurvePointCount:(int)which;
- (NSPoint)pressureCurvePoint:(int)index of:(int)which;
- (void)setPressureCurvePoint:(int)index of:(int)which to:(NSPoint)point;
- (void)resetPressureCurve:(int)which;

// Carga una ilustración de los recursos como capa base (demo visual).
- (BOOL)loadArtworkNamed:(NSString*)name;

- (void)undo;
- (BOOL)canUndo;
- (BOOL)canRedo;
- (void)redo;
- (void)clearCanvas;
- (void)fitToWindow;
- (void)actualSize;
- (void)rotateBy:(CGFloat)radians;
- (void)resetRotation;
- (void)zoomBy:(CGFloat)factor;
- (void)newCanvasWithWidth:(int)width height:(int)height;
- (void)resizeCanvasToWidth:(int)width height:(int)height;

- (void)forceCpu:(BOOL)value;

// Selección. `selectMode` usa los valores de SelectMode (0 reemplazar … 3 intersección).
@property(nonatomic, assign) int selectMode;
@property(nonatomic, assign) CGFloat wandTolerance;
@property(nonatomic, readonly) BOOL hasSelection;
- (void)selectAll;
- (void)deselect;
- (void)invertSelection;
- (void)contractSelection;
- (void)cropToSelection;
- (void)demoSelection;

// Filtros: se aplican a la selección o a toda la capa activa, con undo.
- (void)applyFilter:(int)kind a:(CGFloat)a b:(CGFloat)b c:(CGFloat)c;

// Máscara rápida: pintar blanco añade a la selección, negro quita.
// Relleno tomando como referencia la capa de abajo (para lineart).
@property(nonatomic) BOOL fillReference;

// Reglas: simetría de trazo o líneas de fuga hacia un punto.
@property(nonatomic) GuideMode guideMode;
@property(nonatomic, readonly) BOOL quickMask;
- (void)toggleQuickMask;

// Transformación de la selección: arrastrar mueve; los botones voltean, rotan y escalan.
@property(nonatomic, readonly) BOOL transforming;
- (void)beginTransform;
- (void)commitTransform;
- (void)cancelTransform;
- (void)flipSelectionHorizontal;
- (void)flipSelectionVertical;
- (void)rotateSelection:(int)degrees;
- (void)scaleSelection:(CGFloat)factor;
- (void)demoTransform;
- (void)demoQuickMask;
- (void)demoFillReference;
- (void)demoGuide;
- (void)latchRayAt:(float)x y:(float)y;

// Historial: lista de pasos aplicados y salto a cualquiera de ellos.
- (NSInteger)historyCount;
- (NSString*)historyTitleAtIndex:(NSInteger)index;
- (NSInteger)redoCount;
- (NSString*)redoTitleAtIndex:(NSInteger)index;
- (void)jumpToHistory:(NSInteger)index;
- (void)renderThumbnailInto:(void*)rgba maxWidth:(int)maxW maxHeight:(int)maxH
                   outWidth:(int*)outW outHeight:(int*)outH;
- (void)getVisibleCanvasRect:(void*)rect;
- (void)centerOnCanvasPoint:(NSPoint)point;

- (BOOL)exportPNGTo:(NSURL*)url error:(NSError**)error;
- (BOOL)saveToURL:(NSURL*)url error:(NSError**)error;
- (BOOL)loadFromURL:(NSURL*)url error:(NSError**)error;

// Autoguardado y recuperación tras cierre forzado.
@property(nonatomic, readonly) BOOL dirty;
- (BOOL)autosaveNow;
- (BOOL)restoreFromRecovery;
+ (NSString*)recoveryPath;
- (void)selftestStart;
- (void)selftestPush;
- (void)selftestEnd;
- (void)printMetrics;
- (void)runVisualDemo;

@end
