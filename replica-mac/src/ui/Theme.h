// Theme.h — paleta y tipografía de la interfaz (clara, de referencia limpia).
// Los colores viven aquí y no en cada control: la app entera se viste desde un
// único sitio y el día que cambie el diseño sólo se toca este archivo.
#pragma once

#import <Cocoa/Cocoa.h>

NS_ASSUME_NONNULL_BEGIN

// Paleta.
NSColor* ThemeApp(void);        // fondo de la ventana
NSColor* ThemeCard(void);       // tarjetas blancas
NSColor* ThemeCardAlt(void);    // barra de contexto, filas suaves
NSColor* ThemeBorder(void);     // bordes de tarjeta
NSColor* ThemeBorderSoft(void); // separadores internos
NSColor* ThemeInk(void);        // texto principal
NSColor* ThemeInkSoft(void);    // texto secundario
NSColor* ThemeMuted(void);      // texto apagado
NSColor* ThemeFaint(void);      // marcas y ejes
NSColor* ThemeAccent(void);     // violeta de foco y selección
NSColor* ThemeAccentTint(void); // relleno de selección
NSColor* ThemeAccentBorder(void);
NSColor* ThemeLime(void);       // acento de marca
NSColor* ThemeOrange(void);
NSColor* ThemeWorkspace(void);  // área alrededor del lienzo
NSColor* ThemeDot(void);        // trama del área de trabajo
NSColor* ThemeFromHex(uint32_t rgb);

// Tipografía. Grift es la de la referencia; si falta, se cae a la del sistema.
NSFont* ThemeFont(CGFloat size, NSFontWeight weight);
NSFont* ThemeSerif(CGFloat size);
void ThemeRegisterFonts(NSBundle* bundle);

// Tarjeta con radio, borde de 1 px y fondo blanco.
void ThemeCard(NSView* view, CGFloat radius);

NS_ASSUME_NONNULL_END
