// KeyMap.h — atajos de una tecla configurables, guardados en preferencias.
#import <Foundation/Foundation.h>

// Acción para una tecla sin modificadores (nil si no hay).
NSString* KMActionForKey(NSString* key);
// Tecla asignada a una acción ("" si ninguna).
NSString* KMKeyForAction(NSString* action);
// La clave se quita de cualquier otra acción antes de asignarse.
void KMSetKeyForAction(NSString* action, NSString* key);
NSArray<NSString*>* KMActionList(void);
NSString* KMNameForAction(NSString* action);
void KMResetDefaults(void);
