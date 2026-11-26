#import "Localize.h"

static NSDictionary<NSString*, NSString*>* gTable;
static BOOL gEnglish;

NSString* L(NSString* spanish) {
  if (!gEnglish) return spanish;
  static dispatch_once_t once;
  dispatch_once(&once, ^{
    gTable = @{
      @"Pincel" : @"Brush", @"Lápiz" : @"Pencil", @"Borrador" : @"Eraser", @"Relleno" : @"Fill",
      @"Línea" : @"Line", @"Rectángulo" : @"Rectangle", @"Elipse" : @"Ellipse",
      @"Cuentagotas" : @"Eyedropper", @"Mano" : @"Hand", @"Marco" : @"Marquee",
      @"Lazo" : @"Lasso", @"Varita" : @"Wand", @"Transformar" : @"Transform",
      @"Archivo" : @"File", @"Editar" : @"Edit", @"Ver" : @"View", @"Capa" : @"Layer",
      @"Selección" : @"Select", @"Filtro" : @"Filter", @"Herramienta" : @"Tool",
      @"Ayuda" : @"Help", @"Nuevo lienzo…" : @"New canvas…", @"Abrir .crea…" : @"Open .crea…",
      @"Guardar .crea…" : @"Save .crea…", @"Exportar PNG…" : @"Export PNG…",
      @"Deshacer" : @"Undo", @"Rehacer" : @"Redo", @"Limpiar lienzo" : @"Clear canvas",
      @"Nueva capa" : @"New layer", @"Duplicar capa" : @"Duplicate layer",
      @"Borrar capa" : @"Delete layer", @"Subir capa" : @"Raise layer",
      @"Bajar capa" : @"Lower layer", @"Máscara de capa" : @"Layer mask",
      @"Modo de mezcla" : @"Blend mode", @"Ajustar a ventana" : @"Fit to window",
      @"Tamaño real" : @"Actual size", @"Acercar" : @"Zoom in", @"Alejar" : @"Zoom out",
      @"Restablecer rotación" : @"Reset rotation", @"Seleccionar todo" : @"Select all",
      @"Deseleccionar" : @"Deselect", @"Invertir selección" : @"Invert selection",
      @"Contraer" : @"Contract", @"Recortar a la selección" : @"Crop to selection",
      @"Desenfoque" : @"Blur", @"Enfocar" : @"Sharpen", @"Ruido" : @"Noise",
      @"Umbral" : @"Threshold", @"Niveles" : @"Levels", @"Tono/saturación" : @"Hue/saturation",
      @"Sepia" : @"Sepia", @"Pixelar" : @"Pixelate", @"Atajos y gestos" : @"Shortcuts",
      @"PINCEL" : @"BRUSH", @"DINÁMICA" : @"DYNAMICS", @"RELLENO" : @"FILL",
      @"LIENZO" : @"CANVAS", @"CAPAS" : @"LAYERS", @"NAVEGADOR" : @"NAVIGATOR",
      @"HISTORIAL" : @"HISTORY", @"FILTROS" : @"FILTERS", @"SELECCIÓN" : @"SELECTION",
      @"Guardar…" : @"Save…", @"Eliminar" : @"Delete", @"Redimensionar" : @"Resize",
      @"Nuevo" : @"New", @"Todo" : @"All", @"Nada" : @"None", @"Invertir" : @"Invert",
      @"Recortar" : @"Crop", @"Aplicar" : @"Apply", @"Cancelar" : @"Cancel",
      @"Tolerancia" : @"Tolerance", @"Aplicar filtro" : @"Apply filter",
      @"Preferencias…" : @"Preferences…", @"Idioma" : @"Language", @"Tema" : @"Theme",
      @"Tamaño" : @"Size", @"Dureza" : @"Hardness", @"Opacidad" : @"Opacity",
      @"Flujo" : @"Flow", @"Espaciado" : @"Spacing", @"Estabilizador" : @"Stabilizer",
      @"Tam. ↔ presión" : @"Size ↔ pressure", @"Opac. ↔ presión" : @"Opacity ↔ pressure",
      @"Redondez" : @"Roundness", @"Ángulo" : @"Angle", @"Inclinación" : @"Tilt",
      @"Remate entrada" : @"Taper in", @"Remate salida" : @"Taper out",
      @"Histéresis" : @"Hysteresis", @"Grano de papel" : @"Paper grain",
      @"Cargar papel…" : @"Load paper…", @"Quitar papel" : @"Remove paper",
      @"El ángulo sigue el trazo" : @"Angle follows stroke", @"SALIDA" : @"OUTPUT",
      @"PRESIÓN" : @"PRESSURE", @"Restablecer curva" : @"Reset curve",
      @"Arrastra los puntos · doble clic añade · ⌥ clic quita" :
          @"Drag points · double click adds · ⌥ click removes",
      @"Ajustar" : @"Fit", @"Sistema" : @"System", @"Claro" : @"Light", @"Oscuro" : @"Dark",
      @"Previsualizar" : @"Preview", @"Carpeta" : @"Folder", @"Mostrar rejilla" : @"Show grid",
      @"Guardar" : @"Save", @"Abrir" : @"Open", @"Crear" : @"Create", @"Aplicar" : @"Apply",
      @"Alto" : @"Height", @"Ancho" : @"Width", @"Tamaño en píxeles (16–8000). Redimensionar no borra el contenido." :
          @"Size in pixels (16–8000). Resizing keeps the content.",
      @"Redimensionar lienzo" : @"Resize canvas", @"Nuevo lienzo" : @"New canvas",
      @"listo" : @"ready", @"baldosas" : @"tiles", @"Píxeles" : @"Pixels",
      @"Capa" : @"Layer", @"cap" : @"lyr", @"cola" : @"queue", @"Nada que deshacer" : @"Nothing to undo",
    };
  });
  NSString* english = gTable[spanish];
  return english ?: spanish;
}

BOOL LIsEnglish(void) { return gEnglish; }

void LSetLanguage(NSString* code) {
  gEnglish = [code isEqualToString:@"en"];
}
