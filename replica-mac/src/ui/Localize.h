// Localize.h — i18n mínimo es/en. Las cadenas se escriben en español y `L`
// devuelve inglés cuando el idioma elegido es "en".
#import <Foundation/Foundation.h>

NSString* L(NSString* spanish);
BOOL LIsEnglish(void);
void LSetLanguage(NSString* code);
