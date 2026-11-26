# F5 — Superficie de producto

Objetivo: que la app se pueda usar sin conocer atajos, con una superficie completa del MVP
(selección, transformación, filtros, reglas, preferencias) y accesibilidad real en los controles.

## Entregado

- **Selección**: marco, lazo y varita con modos Reemplazar/Añadir/Restar/Intersección,
  antialias por muestreo, contraer 1 px y hormigas marchantes cacheadas por selección,
  región y zoom.
- **Máscara rápida**: alternativa a ⌥ clic de CSP. Se pinta sobre una máscara propia
  (blanco añade, negro quita), se ve como velo rojo y al salir se convierte en selección.
  Entrar con la selección activa la importa; una máscara vacía deselecciona.
- **Transformación**: herramienta T con lienzo flotante. Arrastrar mueve, ⇄/⇅ voltean,
  ⟲/⟳ rotan 90°, ½/2× escalan; Return fija, Esc restaura la cobertura original. El undo
  guarda la región que cubre origen y destino, no el documento entero.
- **Filtros**: desenfoque, enfoque, ruido determinista, umbral, niveles, tono/saturación,
  sepia y pixelado, todos recortados por la selección y con undo por región.
- **Recorte** y redimensionado con una sola entrada de historial que incluye píxeles y tamaño.
- **Reglas**: simetría vertical/horizontal (motor espejo con el mismo flujo de muestras) y
  perspectiva de un punto de fuga con abanico de rayos; el rayo se fija al empezar el trazo
  para que el pulso no salte de guía.
- **Relleno por referencia**: la difusión lee la capa de abajo y pinta en la activa, para
  colorear lineart sin cambiar de capa. Con la semilla vacía cualquier tinta de la
  referencia es borde sin importar la tolerancia, así que el color no se escapa por debajo
  de un lineart casi negro; el antialias del borde se completa por debajo en un solo píxel.
- **Historial ordenado**: el paso más reciente queda arriba y la lista vuelve al inicio al
  refrescar; los pasos de máscara llevan su propia etiqueta y su undo/redo no toca capas.
- **Historial visible** con etiqueta por paso y salto a cualquier estado.
- **Preferencias**: idioma es/en, tema, y editor de atajos de una tecla con restablecer.
  Los atajos viven en `NSUserDefaults`; el lienzo los consulta antes de su tabla fija.
- **Diálogos**: lienzo nuevo/redimensionar con predefinidos, orientación y etiquetas; guardar
  pincel con nombre accesible.
- **i18n** es/en en menús, inspector, barra de estado y avisos.
- **Botones de capa con nombre**: +, ⧉, −, ↑ y ↓ anuncian «Nueva capa», «Duplicar
  capa», «Eliminar capa», «Subir capa» y «Bajar capa» en vez de un símbolo.
- **Auditoría de accesibilidad** integrada: `CSP_A11Y_AUDIT=1` recorre la ventana visible
  (o la hoja abierta) y cuenta controles sin etiqueta.

## Decisiones

- La máscara rápida no usa el canal alfa del documento: es un `TileCanvas` aparte, para no
  ensuciar capas ni el historial de píxeles.
- El velo de máscara se dibuja por tramos horizontales contiguos, no por píxel, y se oculta
  el contorno de selección mientras está activo.
- La simetría usa un segundo `StrokeEngine` con el mismo pincel y semilla desplazada; ambos
  escriben en la misma capa y comparten un único paso de undo.
- La perspectiva proyecta sobre la guía elegida al primer contacto; cambiar de rayo a mitad
  de trazo produciría zigzag.
- Los atajos configurables cubren herramientas, tamaño de pincel y rotación de vista; los
  comandos con ⌘ siguen en el menú, que es su sitio accesible.
- El cromo de la app se mantiene oscuro en ambos temas para que el lienzo no compita; las
  hojas de diálogo heredan esa apariencia y su fondo se pinta en capa para que las capturas
  no salgan lavadas.

## Verificación

- `testFillReference`: el relleno no cruza el marco de la referencia, no pinta su borde y
  no se escapa de un contorno casi negro ni con tolerancia 0,5. Demo `CSP_DEMO_FILLREF`
  con capa de color debajo y lineart arriba; el undo deja el lineart intacto.
- `testTransform`, `testTransformUndoExact`: mover/voltear/escalar y undo byte a byte.
- Capturas: simetría espejada, perspectiva recta, máscara rápida con selección importada,
  diálogo de lienzo y preferencias en ambos idiomas.
- `CSP_A11Y_AUDIT` sobre la ventana principal, la hoja de preferencias y la de lienzo: 0
  controles sin etiqueta.

## Tarea guiada (sin teclado)

Recorrido que define la aceptación, todo con ratón y controles visibles:

1. «Nuevo» en la barra → hoja de lienzo → predefinido o ancho/alto → «Crear».
2. Pincel, pintar; «+» dos veces hasta tres capas y pintar en cada una.
3. FILTROS → «Sepia» → «Aplicar filtro»; si molesta, «Deshacer» en el historial.
4. «Exportar PNG» → elegir carpeta y guardar.

Cada paso son dos o tres clics; el presupuesto de 3 minutos deja margen holgado.

## Pendiente

- Cronometrar la tarea guiada con reloj en mano (el entorno no tiene permiso de
  Accesibilidad para automatizar clics).
- Pasada manual con VoiceOver (orden de foco y anuncios de estado).
- Gate con tableta física.
- El diseño propio de la interfaz llegará después; esta superficie es deliberadamente neutra.
