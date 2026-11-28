#import "Theme.h"

#import <CoreText/CoreText.h>

#include <cmath>

static NSColor* Hex(uint32_t rgb) {
  return [NSColor colorWithSRGBRed:((rgb >> 16) & 0xFF) / 255.0
                             green:((rgb >> 8) & 0xFF) / 255.0
                              blue:(rgb & 0xFF) / 255.0
                             alpha:1.0];
}

NSColor* ThemeFromHex(uint32_t rgb) { return Hex(rgb); }

NSColor* ThemeApp(void) { return Hex(0xF3F2EC); }
NSColor* ThemeCard(void) { return Hex(0xFFFFFF); }
NSColor* ThemeCardAlt(void) { return Hex(0xFBFAF6); }
NSColor* ThemeBorder(void) { return Hex(0xDCDAD2); }
NSColor* ThemeBorderSoft(void) { return Hex(0xECEBE4); }
NSColor* ThemeInk(void) { return Hex(0x1D1C1A); }
NSColor* ThemeInkSoft(void) { return Hex(0x3D3B37); }
NSColor* ThemeMuted(void) { return Hex(0x605E58); }
NSColor* ThemeFaint(void) { return Hex(0xA9A69D); }
NSColor* ThemeAccent(void) { return Hex(0x5B3FD0); }
NSColor* ThemeAccentTint(void) { return Hex(0xECE6FD); }
NSColor* ThemeAccentBorder(void) { return Hex(0xC4B3F3); }
NSColor* ThemeLime(void) { return Hex(0xDDE68A); }
NSColor* ThemeOrange(void) { return Hex(0xF08A5D); }
NSColor* ThemeWorkspace(void) { return Hex(0xE9E6F0); }
NSColor* ThemeDot(void) { return Hex(0xC9C4D8); }

static NSString* sFamily = nil;

void ThemeRegisterFonts(NSBundle* bundle) {
  static BOOL done = NO;
  if (done) return;
  done = YES;
  for (NSString* file in @[ @"Grift-Regular", @"Grift-Medium", @"Grift-SemiBold",
                            @"RoulenAtelier", @"RoulenAtelier-Italic" ]) {
    NSURL* url = [bundle URLForResource:file withExtension:nil subdirectory:@"fonts"];
    if (!url) continue;
    CFErrorRef error = nullptr;
    CTFontManagerRegisterFontsForURL((__bridge CFURLRef)url, kCTFontManagerScopeProcess,
                                     &error);
    if (error) CFRelease(error);
  }
  NSArray* families = [NSFontManager.sharedFontManager availableFontFamilies];
  for (NSString* name in @[ @"Grift", @"Roulen Atelier" ]) {
    if ([families containsObject:name]) {
      sFamily = name;
      break;
    }
  }
}

NSFont* ThemeFont(CGFloat size, NSFontWeight weight) {
  if (sFamily) {
    NSString* face = weight >= NSFontWeightSemibold ? @"SemiBold"
                     : weight >= NSFontWeightMedium   ? @"Medium"
                                                      : @"Regular";
    NSFont* f = [NSFont fontWithName:[NSString stringWithFormat:@"Grift-%@", face] size:size];
    if (!f) f = [NSFont fontWithName:sFamily size:size];
    if (f) return f;
  }
  return [NSFont systemFontOfSize:size weight:weight];
}

NSFont* ThemeSerif(CGFloat size) {
  NSFont* f = [NSFont fontWithName:@"RoulenAtelier" size:size];
  if (!f) f = [NSFont fontWithName:@"Roulen Atelier" size:size];
  return f ?: [NSFont systemFontOfSize:size];
}

void ThemeCard(NSView* view, CGFloat radius) {
  view.wantsLayer = YES;
  view.layer.backgroundColor = ThemeCard().CGColor;
  view.layer.borderColor = ThemeBorder().CGColor;
  view.layer.borderWidth = 1.0;
  view.layer.cornerRadius = radius;
  view.layer.masksToBounds = YES;
}
