#import "KeyMap.h"
#import "Localize.h"

static NSDictionary<NSString*, NSString*>* defaults(void) {
  return @{
    @"tool.brush" : @"b", @"tool.pencil" : @"n", @"tool.eraser" : @"e",
    @"tool.fill" : @"g", @"tool.line" : @"l", @"tool.rect" : @"r", @"tool.ellipse" : @"o",
    @"tool.picker" : @"i", @"tool.hand" : @"h", @"tool.marquee" : @"m", @"tool.lasso" : @"q",
    @"tool.wand" : @"w", @"tool.transform" : @"t",
    @"brush.smaller" : @"[", @"brush.bigger" : @"]",
    @"view.rotateCW" : @".", @"view.rotateCCW" : @",",
  };
}

static NSMutableDictionary<NSString*, NSString*>* current(void) {
  static NSMutableDictionary* map;
  if (map) return map;
  NSDictionary* saved = [NSUserDefaults.standardUserDefaults dictionaryForKey:@"keymap"];
  map = [saved ?: defaults() mutableCopy];
  return map;
}

NSString* KMActionForKey(NSString* key) {
  if (!key.length) return nil;
  for (NSString* action in current())
    if ([current()[action] isEqualToString:key]) return action;
  return nil;
}

NSString* KMKeyForAction(NSString* action) { return current()[action] ?: @""; }

void KMSetKeyForAction(NSString* action, NSString* key) {
  key = key.lowercaseString;
  if (key.length > 1) key = [key substringToIndex:1];
  if (key.length) {
    for (NSString* other in current().allKeys)
      if ([current()[other] isEqualToString:key] && ![other isEqualToString:action])
        [current() removeObjectForKey:other];
  }
  if (key.length)
    current()[action] = key;
  else
    [current() removeObjectForKey:action];
  [NSUserDefaults.standardUserDefaults setObject:current() forKey:@"keymap"];
}

NSArray<NSString*>* KMActionList(void) {
  return @[ @"tool.brush", @"tool.pencil", @"tool.eraser", @"tool.fill", @"tool.line",
            @"tool.rect", @"tool.ellipse", @"tool.picker", @"tool.hand", @"tool.marquee",
            @"tool.lasso", @"tool.wand", @"tool.transform", @"brush.smaller",
            @"brush.bigger", @"view.rotateCCW", @"view.rotateCW" ];
}

NSString* KMNameForAction(NSString* action) {
  static NSDictionary* names;
  static dispatch_once_t once;
  dispatch_once(&once, ^{
    names = @{
      @"tool.brush" : @"Pincel", @"tool.pencil" : @"Lápiz", @"tool.eraser" : @"Borrador",
      @"tool.fill" : @"Relleno", @"tool.line" : @"Línea", @"tool.rect" : @"Rectángulo",
      @"tool.ellipse" : @"Elipse", @"tool.picker" : @"Cuentagotas", @"tool.hand" : @"Mano",
      @"tool.marquee" : @"Marco", @"tool.lasso" : @"Lazo", @"tool.wand" : @"Varita",
      @"tool.transform" : @"Transformar", @"brush.smaller" : @"Pincel más fino",
      @"brush.bigger" : @"Pincel más grueso", @"view.rotateCCW" : @"Rotar −15°",
      @"view.rotateCW" : @"Rotar +15°",
    };
  });
  return L(names[action] ?: action);
}

void KMResetDefaults(void) {
  [NSUserDefaults.standardUserDefaults removeObjectForKey:@"keymap"];
}
