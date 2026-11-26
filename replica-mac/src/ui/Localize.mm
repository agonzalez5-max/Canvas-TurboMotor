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
      @"Nueva capa" : @"New layer", @"Cerrar preferencias" : @"Close preferences", @"Arrastrar para reordenar" : @"Drag to reorder", @"Archivo" : @"File", @"Edición" : @"Edit",
      @"Capa" : @"Layer", @"Ver" : @"View", @"Herramientas" : @"Tools",
      @"Selección" : @"Select", @"Filtro" : @"Filter", @"Ayuda" : @"Help", @"Barra de herramientas" : @"Toolbar",
      @"Configurar barra…" : @"Customize toolbar…", @"Mostrar" : @"Show",
      @"Mostrar todas" : @"Show all", @"Cerrar" : @"Close",
      @"Marca las que quieras en el raíl." : @"Check the ones you want on the rail.", @"Color" : @"Color",
      @"Color hexadecimal" : @"Hex color", @"Componente" : @"Component",
      @"Muestra" : @"Swatch", @"Añadir muestra de color" : @"Add color swatch",
      @"+ Muestra" : @"+ Swatch", @"Duplicar capa" : @"Duplicate layer",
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
      @"Reglas" : @"Guides", @"Ninguna" : @"None", @"Simetría vertical" : @"Vertical symmetry",
      @"Simetría horizontal" : @"Horizontal symmetry", @"Perspectiva" : @"Perspective",
      @"Nombre de capa" : @"Layer name", @"Nombre del pincel" : @"Brush name",
      @"Opacidad de capa" : @"Layer opacity", @"Modo de selección" : @"Selection mode",
      @"Tolerancia de la varita" : @"Wand tolerance", @"Seleccionar capa" : @"Select layer",
      @"Visible" : @"Visible", @"Ancho del lienzo" : @"Canvas width",
      @"Alto del lienzo" : @"Canvas height", @"Sección" : @"Section", @"Tamaño predefinido" : @"Preset size",
      @"Orientación" : @"Orientation", @"Horizontal" : @"Landscape", @"Vertical" : @"Portrait",
      @"Atajos" : @"Shortcuts", @"General" : @"General",
      @"El tema oscuro se aplica al lienzo; el cromo queda oscuro para no deslumbrar." :
          @"The dark theme applies to the canvas; the chrome stays dark to avoid glare.",
      @"Restablecer atajos" : @"Reset shortcuts", @"Máscara rápida" : @"Quick mask", @"Nueva capa" : @"New layer", @"Cerrar preferencias" : @"Close preferences", @"Arrastrar para reordenar" : @"Drag to reorder", @"Archivo" : @"File", @"Edición" : @"Edit",
      @"Capa" : @"Layer", @"Ver" : @"View", @"Herramientas" : @"Tools",
      @"Selección" : @"Select", @"Filtro" : @"Filter", @"Ayuda" : @"Help", @"Barra de herramientas" : @"Toolbar",
      @"Configurar barra…" : @"Customize toolbar…", @"Mostrar" : @"Show",
      @"Mostrar todas" : @"Show all", @"Cerrar" : @"Close",
      @"Marca las que quieras en el raíl." : @"Check the ones you want on the rail.", @"Color" : @"Color",
      @"Color hexadecimal" : @"Hex color", @"Componente" : @"Component",
      @"Muestra" : @"Swatch", @"Añadir muestra de color" : @"Add color swatch",
      @"+ Muestra" : @"+ Swatch",
      @"Duplicar capa" : @"Duplicate layer", @"Eliminar capa" : @"Delete layer",
      @"Subir capa" : @"Raise layer", @"Bajar capa" : @"Lower layer", @"Máscara" : @"Mask", @"Usar capa de abajo" : @"Use layer below", @"Preferencias…" : @"Preferences…", @"Idioma" : @"Language", @"Tema" : @"Theme",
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
      @"Alto" : @"Height", @"Ancho" : @"Width", @"Personalizado" : @"Custom",
      @"Pantalla 1920×1080" : @"Screen 1920×1080", @"A4 300 ppp" : @"A4 300 dpi",
      @"Cuadrada 1500" : @"Square 1500", @"Pizarra 2400×1800" : @"Board 2400×1800",
      @"Tamaño en píxeles (16–8000)." : @"Size in pixels (16–8000).",
      @"Tamaño en píxeles (16–8000). Redimensionar no borra el contenido." :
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
