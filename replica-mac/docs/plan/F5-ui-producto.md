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
- **Panel de color propio**: campo hexadecimal, componentes R/G/B y muestras en
  cuadrícula; una muestra aplica el color y «+ Muestra» guarda el actual. Las muestras
  persisten en `NSUserDefaults`, así que el panel es útil entre sesiones.
- **Barra configurable**: Herramientas → «Configurar barra…» permite ocultar cualquier
  herramienta del raíl y «Mostrar todas» lo restaura; la elección se guarda y los atajos
  de las herramientas ocultas siguen funcionando.
- **Capas por arrastre**: cada fila lleva un asa ≡; arrastrar 14 px mueve la capa una
  posición, con undo normal.
- **Foco de teclado completo**: Tab y ⇧Tab recorren todos los controles en orden de
  lectura, un anillo propio marca el foco (también sobre fondos con capa) y el lienzo
  entra en el ciclo como un elemento más.
- **Lienzo accesible**: se anuncia como «Lienzo» con su tamaño, zoom y herramienta, y
  avisa del cambio de valor al hacer zoom o cambiar de herramienta.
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

- El anillo de foco se dibuja en el propio control y por dentro cuando el botón tiene
  capa, porque el anillo del sistema no se compone sobre fondos con capa y no aparece en
  las capturas del canvas.
- La cadena de foco se rehace antes de destruir vistas: `nextKeyView` es `assign`, así que
  un inspector reconstruido dejaba punteros colgando y Tab provocaba un SIGSEGV en
  `objc_release`.
- El lienzo no se deja como primer elemento del ciclo: Tab desde él entra por el primer
  control del raíl en vez de recorrer la barra de estado al revés.

## Verificación

- `testFillReference`: el relleno no cruza el marco de la referencia, no pinta su borde y
  no se escapa de un contorno casi negro ni con tolerancia 0,5. Demo `CSP_DEMO_FILLREF`
  con capa de color debajo y lineart arriba; el undo deja el lineart intacto.
- `testTransform`, `testTransformUndoExact`: mover/voltear/escalar y undo byte a byte.
- Capturas: simetría espejada, perspectiva recta, máscara rápida con selección importada,
  diálogo de lienzo y preferencias en ambos idiomas.
- `CSP_A11Y_AUDIT` sobre la ventana principal, la hoja de preferencias y la de lienzo: 0
  controles sin etiqueta (119 y 22 controles revisados).
- Recorrido de foco con teclado: 120 pulsaciones de Tab sin caídas; el lienzo se anuncia
  «Lienzo, 2400 × 1800, 38 %, Pincel»; ⇧Tab retrocede al control anterior.
- Muestras: el valor guardado en `swatches` tras «+ Muestra» es un hex válido; el anillo
  de foco se ve sobre la muestra enfocada.
- Herramientas ocultas: al desmarcar «Varita» en el diálogo, `hiddenTools` guarda su tag y
  el botón desaparece del raíl sin perder el atajo.

## Tarea guiada (sin teclado)

Recorrido que define la aceptación, todo con ratón y controles visibles:

1. «Nuevo» en la barra → hoja de lienzo → predefinido o ancho/alto → «Crear».
2. Pincel, pintar; «+» dos veces hasta tres capas y pintar en cada una.
3. FILTROS → «Sepia» → «Aplicar filtro»; si molesta, «Deshacer» en el historial.
4. «Exportar PNG» → elegir carpeta y guardar.

Cada paso son dos o tres clics; el presupuesto de 3 minutos deja margen holgado.

## Estado al cierre del 25 de noviembre

- La cadena de foco manual se sustituyó por un cálculo propio que se rehace fuera del
  evento que reconstruye la interfaz (`scheduleKeyLoop`, 60 ms después) y que suelta los
  enlaces antes de destruir vistas. Con `autorecalculatesKeyViewLoop = YES` los punteros
  colgaban y la app moría al filtrar.
- `retire:` conserva hasta el siguiente refresco las vistas retiradas: el clic que dispara
  el refresco podía destruir su propio botón y AppKit lo liberaba dentro del evento.
- El coste de reconstruir la cadena es 0,1–0,2 ms con 103–113 vistas; el filtro sepia
  tarda 43 ms en 2400 × 1800. Ninguno explica las esperas.
- La espera real la produce la automatización: `whose title is …` recorre el árbol de
  accesibilidad entero y, con las filas de capas e historial ya pobladas, cada consulta
  tarda segundos o falla con el proceso ocupado. Las pulsaciones de la tarea guiada pasan
  a usar la barra de menús (árbol pequeño, mismos `action`): las mismas tres capas, el
  filtro y la exportación en 7,5 s de reloj.
- Los guiones y el ratón sintético viven en `tests/ui/` (`make uitest`), no en `/tmp`, que
  el sistema vacía entre sesiones: `drag` es un binario Swift con CGEvent y los pasos se
  pulsan por título con `press.applescript`.
- El fallo que parecía de accesibilidad era la captura de estado: `CSP_SNAPSHOT` cierra
  la app al terminar y, con 15 s de retraso desde el arranque, caía justo encima del paso
  de exportación (el guion empieza a contar tras 8 s de arranque). Desde ahí todo fallaba
  con «no puede obtenerse process» aunque la app hubiera estado viva hasta ese instante.
  `CSP_SNAPSHOT_KEEP` deja la app viva tras capturar y el guion espera el PNG antes de
  cerrar.

## Pendiente

- Cerrar el run limpio de la tarea guiada que escriba `~/Documents/tarea-f5.png` y
  cronometrarlo entero (la ida hasta la exportación ya son 7,5 s).
- Confirmar que la consulta AX posterior a un menú no se atasca con capas y filtro.
- Repaso con VoiceOver de los anuncios de estado (el orden de foco ya está resuelto).
- Gate con tableta física.
- El diseño propio de la interfaz llegará después; esta superficie es deliberadamente neutra.

## Rediseño de interfaz (28 de noviembre)

Se aplica la dirección visual del prototipo `12e` (crema, blanco, tinta, acento violeta,
barra de contexto, raíl de veinte herramientas, pinceles como tarjetas, capas/historial/
navegador en pestañas subrayadas). El prototipo es sólo referencia: medidas y nombres se
adaptan a la app real.

- **La franja del borde superior es material del sistema.** macOS 27 dibuja sobre el
  contenido un material opaco de color fijo (`#E9E8E0`) con una forma de cuña anclada al
  borde izquierdo. No la tapa nada del contenido. La solución es pintar el encabezado de
  ese mismo tono (sRGB 0,926/0,922/0,890): desaparece la cuña y queda una cabecera lisa.
  Se descartaron `CSP_GLASS`, `NSVisualEffectView`, `NSBackgroundExtensionView`, la ventana
  con barra de título, `hasShadow` y los velos verticales.
- **La cabecera se adapta al ancho** por umbral (1.600 px para los presets de pincel,
  1.460 px para la etiqueta `PL 02`): ambos viven en un contenedor que recorta y que mide 0
  cuando están ocultos, y la fila derecha se ancla a ese contenedor, no al contenido
  interior. Se comprueba con `CSP_NARROW=1` (ventana al mínimo).
- **HUD del lienzo**: las tres píldoras superiores van en una pila con margen 18/16, y el
  nombre de herramienta y las métricas suben por encima de la barra de vista. Se corrigió
  además un `CGContextRestoreGState` de más en `drawRect` que soltaba el recorte del
  lienzo antes de dibujar guías, selección y HUD.
- **Hojas** (preferencias, lienzo): título en serif, pestañas y orientación con `ChipButton`,
  campos y desplegables sin bisel con borde suave. Se retiró el selector de tema, que no
  tenía efecto con la apariencia fija.
- La tarea guiada borra antes su PNG de destino: sin eso, el panel de guardado pedía
  reemplazar y el guion no confirmaba.

- **Menú radial propio**, en capa dentro de la ventana (no `NSMenu`, que vive en otra
  ventana y no se puede capturar): fondo atenuado, aro blanco de 360 px, ocho pinceles con
  muestra de trazo y nombre, y disco de color con tamaño/opacidad. Se abre con el botón
  del lienzo o con clic derecho (`onRadialMenu` en `CanvasView`), se cierra con Escape, clic
  fuera o al elegir. Cada muestra lleva etiqueta de accesibilidad.
- **Ventana sin marco capaz de ser clave**: una `NSWindow` borderless no recibe teclado por
  sí sola; `CanvasWindow` responde `canBecomeKeyWindow`/`canBecomeMainWindow`. Sin eso el
  foco y Escape de las capas emergentes no llegaban.
- **Pestañas de color con contenido real**: «Mezcla» ofrece aclarar/oscurecer el color
  activo y «Armonía» cinco relaciones de tono con nombre y muestra aplicable. Antes
  cambiaban de estado sin cambiar nada.
- **Historial sólo en el panel derecho**: el inspector lo duplicaba en una lista vacía
  (el mismo `historyStack` se reasignaba) y dejaba un hueco de 110 px.
- **HUD del lienzo sobre pastilla clara**, para que el nombre de herramienta y las métricas
  se lean sobre la ilustración.
- **La lista de pinceles se difumina al pie** (`FadeView`) en vez de cortar una tarjeta en
  seco contra «Guardar… / Eliminar».
- **Preferencias más corta**, sin el selector de tema inerte; la pestaña de atajos muestra
  sus filas en una lista desplazable.
- Las hojas de filtros no existen como tales: los filtros viven en el inspector con su
  desplegable y sus parámetros.
- La hoja de configuración de la barra crece con su lista (todas las herramientas caben sin
  recortar «Transformar»), con casillas tintadas y título en serif.

### Pendiente de esta fase

- Gate real con tableta.
