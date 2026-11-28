// Chrome.h — piezas dibujadas de la interfaz: marca, chips, botones de
// herramienta, muestras de trazo y rueda de color. Todas se dibujan solas para
// que el aspecto no dependa del tema del sistema.
#pragma once

#import <Cocoa/Cocoa.h>

NS_ASSUME_NONNULL_BEGIN

// Botón con anillo de foco propio: sobre vistas con capa el anillo del sistema
// no se ve ni sale en las capturas.
@interface RingButton : NSButton
@end

@interface RingCheckbox : RingButton
@end

// Texto dibujado por la propia vista: el material del borde superior de macOS
// difumina el texto de los NSTextField, pero respeta el dibujo directo.
@interface StripeLabel : NSView
@property(nonatomic, copy) NSString* text;
@property(nonatomic, strong) NSFont* font;
@property(nonatomic, strong) NSColor* textColor;
@end

// Cabecera con el eje Y invertido: las restricciones se leen de arriba abajo.
@interface HeaderView : NSView
@property(nonatomic, copy) void (^onLayout)(void);
@end

// Fondo opaco dibujado en drawRect: (no con layer.backgroundColor): el
// material del borde superior de macOS 27 se dibuja sobre el color de capa,
// pero queda debajo del dibujo directo.
@interface PaperView : NSView {
  NSImage* _veil;
  NSSize _veilSize;
  NSColor* _veilColor;
}
@property(nonatomic, strong) NSColor* paperColor;
/// Velo superior que imita la franja de material del borde de la ventana.
@property(nonatomic, strong) NSColor* fadeColor;
@property(nonatomic) CGFloat fadeHeight;
@end

// Marca de la app: cuadro oscuro con tres barras giradas.
@interface BrandMarkView : NSView
@end

// Chip redondeado con estado. El color activo es explícito para no depender de
// la apariencia del sistema.
@interface ChipButton : NSButton
@property(nonatomic, strong) NSColor* fillColor;
@property(nonatomic, strong) NSColor* activeFillColor;
@property(nonatomic, strong) NSColor* chipTextColor;
@property(nonatomic, strong) NSColor* activeTextColor;
@property(nonatomic, strong) NSColor* chipBorderColor;
@property(nonatomic, strong) NSColor* activeBorderColor;
@property(nonatomic) CGFloat chipRadius;
@property(nonatomic) CGFloat chipFontSize;
@property(nonatomic) CGFloat chipPadding;
@property(nonatomic) BOOL bold;
@property(nonatomic) BOOL showsWheel;
@property(nonatomic, strong, nullable) NSColor* wheelColor;
@end

// Botón del raíl: icono de plantilla y tecla en la esquina.
@interface ToolButton : NSButton
@property(nonatomic, copy, nullable) NSString* keyText;
@property(nonatomic, assign) BOOL usesLimeIcon;
@end

// Trazo de muestra para las tarjetas de pincel.
@interface StrokePreview : NSView
@property(nonatomic) CGFloat strokeWidth;
@property(nonatomic) CGFloat strokeOpacity;
@property(nonatomic, strong) NSColor* strokeColor;
@property(nonatomic) BOOL soft;
@property(nonatomic, copy, nullable) NSString* dashPattern;
@end

// Rueda de tono; avisa del tono elegido al arrastrar.
@interface ColorWheel : NSView
@property(nonatomic, strong) NSColor* color;
@property(nonatomic, copy) void (^onHue)(CGFloat hue);
@end

NSView* Hairline(void);

NS_ASSUME_NONNULL_END
