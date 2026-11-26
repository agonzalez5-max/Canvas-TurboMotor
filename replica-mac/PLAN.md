# Plan de ejecución — réplica ejecutable en macOS

Objetivo: una aplicación nativa de dibujo **usable a diario** en macOS, inspirada en los
subsistemas reconstruidos, con motor propio, tableta, GPU, capas, persistencia y distribución
firmada. Clean-room: se reimplementa a partir del pseudocódigo y de la documentación, sin copiar
código de CELSYS.

## 0. Alcance

### MVP (hito público, ~6 semanas)

Un documento de 4000×4000 con 8 capas, pincel con presión/inclinación, 6 modos de mezcla, undo,
guardar/cargar propio, exportar PNG y `.app` firmada ad-hoc. Sin `.clip`, sin texto, sin 3D.

### v1 (release, ~16 semanas)

MVP + selección/transformación, filtros, relleno, reglas básicas, import `.clip` de solo lectura,
export PSD, i18n es/en, accesibilidad, perfilado y notarización.

### Fuera de alcance de v1

3D/anicon, IA (AILIA), animación, colaboración en nube, plugins de filtro de terceros, paridad total
de texto CJK y de materiales.

## 1. Decisiones cerradas (ADR)

| Decisión | Resolución | ADR |
|---|---|---|
| Alcance | v1 completa del canvas; sin 3D/IA/animación | [0001](docs/decisiones/0001-alcance-v1-canvas.md) |
| Equipo | una persona, fases secuenciales | [0002](docs/decisiones/0002-un-solo-desarrollador.md) |
| Documento | formato propio `.crea`; `.clip` a v2 | [0003](docs/decisiones/0003-formato-crea.md) |
| Entrada | AppKit + `StrokeSample` con tableta | [0004](docs/decisiones/0004-entrada-appkit.md) |
| Análisis | IDA primario, Ghidra para contraste | [0005](docs/decisiones/0005-ida-y-ghidra.md) |
| Shell | AppKit (Objective-C++) + núcleo C++ | 0004 |
| Render | Metal (compute) con reserva CPU | 0001 |
| Sandbox | desactivado, hardened runtime activado | 0001 |
| Distribución | Developer ID + notarización; ad-hoc en desarrollo | 0001 |
| Dependencias | ninguna obligatoria; SDL2 solo en el banco | 0002 |

## 2. Fases

Cada fase termina en un **gate** con criterios numéricos. No se abre la siguiente sin cumplirlos.

---

### F0 — Fundaciones (2 días) — **hecho**

**Objetivo**: que cualquiera pueda clonar, compilar y probar en un Mac limpio.

Tareas
- `git init`, `.gitignore` (build, assets pesados, `*.ips`), licencia MIT del código propio y aviso
  sobre material de CELSYS.
- Estructura de carpetas de `ARQUITECTURA.md`; `Makefile` único con `build`, `check`, `run`, `clean`.
- Script `tools/bootstrap.sh` que verifica Xcode CLT, arquitectura y versión mínima de macOS.
- `tools/fetch_corpus.sh`: reúne 20 documentos de prueba (vacíos, capas, máscaras, texto, vector,
  gran formato) creados a mano en la app real.
- Registro de decisiones (`docs/decisiones/`) y plantilla de informe de error.

Entregables: repositorio, build reproducible, corpus indexado, decisiones cerradas.
Aceptación: `make check` pasa en un Mac recién provisionado; build < 60 s.
Riesgo: corpus depende de tener la app real instalada (mitigación: versionar los documentos).

---

### F1 — Shell nativo y captura de entrada (5 días) — **en curso**

Progreso: repositorio y etapa de build (F0), ventana, menús, lienzo de 8000² por baldosas, cola de
muestras con coalescencia a 120 Hz, tableta por `NSEvent` (presión/tilt/rotación), rotación de vista,
HUD de métricas, undo por baldosa y reserva escalada para zoom-out. Pendiente del gate: medición de
latencia p95 en hardware con tableta y prueba de 30 min.

Medición sintética (`make selftest`, 400 muestras a 120 Hz, zoom 0,6): **p95 4,7–6,2 ms, 120 evt/s,
13 baldosas, 3,2 MB**. Cumple el presupuesto de latencia y eventos; falta validar con tableta real.
El trazo ya pasa por el motor de F1.5 (acumulación por trazo, sin oscurecer en cruces).

**Objetivo**: ventana de producto con captura fiable de ratón y tableta.

Tareas
- `AppDelegate`, menús estándar, ventana con restauración de estado, pantalla completa, HiDPI.
- `CanvasView` con `NSEvent` de tableta (`NSEventSubtypeTabletPoint`, presión, tilt, rotación,
  proximidad), `NSTrackingArea`, cursor de punta y regla de tamaño.
- Almacén de baldosas 256² disperso con `MTLTexture` perezosa y reserva CPU (ya hay base en M0).
- Zoom anclado al cursor, paneo con espacio/⌥, rotación de vista, encaje a pantalla.
- Capa de diagnóstico: HUD de latencia, Hz de entrada, memoria y baldosas.

Entregables: app que dibuja con tableta y ratón sobre lienzo de 8000² sin bloquear la UI.
Aceptación: latencia trazo→píxel p95 ≤ 12 ms; 120 eventos/s sin pérdidas; 0 crashes en 30 min de
trazo continuo; memoria ≤ 400 MB con 30 baldosas activas.
Riesgo: drivers de tableta (mitigación: probar Wacom, Huion y XP-Pen; plan B vía `CGEvent`).

---

### F1.5 — Lienzo, herramientas y motor (6 días) — **hecho**

**Objetivo**: que la base de F1 sea una superficie de dibujo real antes de montar el documento.

Alcance: perfil de punta con LUT y cobertura, búfer de trazo con acumulación por máximo y original
por baldosa, motor con estabilizador/espaciado/remate/jitter/tilt, relleno por difusión con tolerancia,
formas línea/rectángulo/elipse, cuentagotas y mano, redimensionado, renderizador con tablero y borde,
barra de herramientas, inspector, navegador, cursores propios, gestos y HiDPI.

Entregables: motor y herramientas con undo por baldosa; detalle y gate en
[`docs/plan/F1.5-lienzo-herramientas.md`](docs/plan/F1.5-lienzo-herramientas.md).

Aceptación (G1.5): `make check` verde; opacidad 40 % uniforme; relleno y formas con un solo undo;
p95 ≤ 12 ms y 120 evt/s; render nítido a 2×. **Cumplido**: p95 4,7–6,2 ms, 120 evt/s, 13 baldosas.

---

### F2 — Documento, capas y undo (8 días) — **hecha**

`Layer`/`Document` con pila ordenada, visibilidad, bloqueo, opacidad, mezcla y máscara; composición
con alfa por píxel y por región; comandos de capa reversibles; `.crea` v0 con CRC32 y guardado
atómico; autoguardado y recuperación; panel de capas, modos de mezcla, máscara y diálogo de tamaño;
Abrir/Guardar. Gate G2 cumplido con undo de 1 M px en 15,5 ms, round-trip de 100 documentos y
compuesto determinista de 8 capas. El oráculo de mezcla externo se hará con el importador `.clip`
(F6).

**Objetivo**: modelo de documento correcto y reversible.

Tareas
- `Document` > `LayerStack` > `Layer` (raster, grupo, ajuste, máscara) con opacidad, visibilidad,
  bloqueo y 16 modos de mezcla en espacio lineal.
- Composición por capas en CPU (referencia) y contrato para la versión Metal de F4.
- Undo por región sucia con compresión (`libcompression`, zlib) y límite configurable; redo simétrico;
  agrupación por trazo/operación; panel de historial.
- Guardado `.crea` v0 (chunks, CRC32, versión, miniaturas) y autoguardado cada 30 s en `~/Library`.
- Checkerboard, recorte al lienzo, redimensionar documento con remuestreo.

Entregables: capas operativas, undo/redo comprimido, guardar/cargar y autoguardado.
Aceptación: 8 capas a 4000² sin artefactos de mezcla; undo de trazo de 1 M px p95 ≤ 50 ms y ≤ 24 MB;
recuperación tras `kill -9` con pérdida ≤ 30 s.
Riesgo: corrupción de documento (mitigación: escritura atómica + CRC + copia previa).

---

### F3 — Motor de pincel (10 días) — **en curso**

Progreso: curvas de dinámica con evaluación monótona, puntas cuadrada/tiza/rociado con ruido
determinista, velocidad→tamaño/espaciado, dispersión y ángulo por semilla, aerógrafo de flujo continuo
con acumulación, acuarela con difusión y reborde, dedo con arrastre ponderado por alfa, biblioteca de
9 presets, grano de papel en atlas tileable, histéresis del estabilizador, editor de curvas en el
inspector, presets propios persistidos, texturas importadas y banco comparativo (`make bench`).
Falta: revisión visual del gate. Detalle en [`docs/plan/F3-motor-pincel.md`](docs/plan/F3-motor-pincel.md).

**Objetivo**: pincel expresivo y estable, con paridad conceptual al análisis.

Tareas
- Atlas de puntas 1024² (8 formas), textura con rotación y flujo continuo; dureza, flujo, opacidad,
  espaciado por longitud de arco.
- Dinámica: presión→tamaño/opacidad/flujo, velocidad→espaciado, tilt→redondez/ángulo, azar→dispersión;
  editor de curvas con previsualización.
- Estabilizador configurable (cuerda tensa con histéresis) y afinado (taper) de entrada/salida.
- Motores: pincel, lápiz, aerógrafo, borrador (duro/suave), acuarela de doble buffer, rociado, dedo.
- Perfiles de pincel guardables y presets iniciales.

Entregables: 7 motores, editor de dinámica, presets, banco de pruebas comparativo.
Aceptación: trazo de 10 s sin "rosarios" a 800 % de zoom; curvas monótonas sin saltos; 500 estampas
por trazo sin pérdida de frames; revisión visual a ciegas contra el banco de referencia.
Riesgo: sobreajuste al material (mitigación: revisión por criterios, no por píxel).

---

### F4 — Render Metal (12 días) — **cerrada**

Progreso: compositor de una pasada con los 8 modos, caché de texturas por revisión y subida sólo de
la zona sucia, salida por `CVPixelBuffer` + `CGImage`, reserva automática a CPU y oráculo GPU↔CPU con
seis escenarios (100 % dentro de 1/255). Detalle, mediciones y pendientes en
[`docs/plan/F4-render-metal.md`](docs/plan/F4-render-metal.md).

**Objetivo**: mover composición y mezcla a GPU sin cambiar el modelo.

Tareas
- `MTLComputePipeline` de mezcla por lotes: normal, multiplicar, trama, superponer, aclarar, oscurecer,
  diferencia, exclusión, borrar; precisión float16/32 según caso.
- Composición de capas en una sola pasada por grupo visible; caché de capa rasterizada por versión.
- Pirámide de mips por baldosa, carga en streaming, triple búfer y sincronización con el hilo de UI.
- Reserva automática a CPU si no hay GPU compatible o falla el dispositivo.
- Medición: contadores GPU por frame y modo de diagnóstico.

Entregables: pipeline GPU con salida idéntica al oráculo CPU y reserva funcional.
Aceptación: diferencia ≤ 1/255 en 99,9 % de píxeles contra CPU; 60 fps a 4000² con 8 capas;
≤ 8 ms de CPU por frame; ninguna lectura síncrona de GPU en el bucle de dibujo.
Riesgo: divergencias de redondeo (mitigación: oráculo dorado y tolerancia fijada).

---

### F5 — UI de producto (15 días) — **en curso**

**Objetivo**: que la app se pueda usar sin conocer atajos.

Tareas
- Barra de herramientas configurable, panel de opciones por herramienta, panel de capas con arrastre,
  panel de color (HSV/RGB/hex/muestras), panel de historial y de pinceles.
- Selección rectangular/lazo/varita, máscara rápida, transformación (mover/escalar/rotar/voltear),
  recorte, reglas de perspectiva/simetría básicas, relleno por difusión y por referencia.
- Filtros: desenfoque gaussiano, nitidez, ruido, umbral, niveles, tono/saturación, sepia, pixelado.
- Preferencias, temas claro/oscuro, i18n es/en, atajos configurables, VoiceOver en controles.
- Diálogos de documento nuevo y de tamaño de lienzo.

Entregables: superficie completa del MVP y v1.
Aceptación: tarea guiada "crea documento, pinta 3 capas, aplica filtro, exporta" sin teclado en ≤ 3 min;
auditoría de accesibilidad sin errores graves; 0 controles sin etiqueta.
Riesgo: dispersión de alcance (mitigación: lista cerrada por hito).

---

### F6 — Persistencia e interoperabilidad (15 días)

**Objetivo**: no perder trabajo y convivir con el ecosistema.

Tareas
- `.crea` v1: chunk tipado, CRC, versión, miniaturas, metadatos, migración v0→v1.
- Export PNG-8/24/32, JPEG, TIFF y PSD por capas con nombres, opacidad y modos.
- Import `.clip` **de solo lectura** por fases: cabecera y miniaturas → capas raster → modos y máscaras →
  texto/vector (mejor esfuerzo). Corpus y pruebas de regresión por muestra.
- Import de pinceles `.abr` y de materiales de imagen.
- Informe de elementos no soportados al importar, sin abortar el documento.

Entregables: formato propio estable, exports, importador con informe.
Aceptación: 20/20 muestras del corpus abren sin crash y con capas correctas; round-trip `.crea` byte a
byte en el 100 % de los casos sin cambios; PSD abre en app de terceros con capas.
Riesgo: el formato cambia entre versiones (mitigación: parser tolerante y versión declarada).

---

### F7 — Calidad y rendimiento (8 días)

**Objetivo**: release candidata medible.

Tareas
- Pruebas doradas de render con tolerancia; unitarias de geometría, mezcla, undo y parser.
- `libFuzzer` sobre `.crea` y `.clip`; ASan/UBSan en CI local; `clang-tidy`.
- Arnés de rendimiento con presupuestos por operación y seguimiento en `docs/perf/`.
- Prueba de aguante de 8 h con tableta virtual; fuga de memoria y handles.
- Informe de crashes con símbolos (`dsymutil`), recolector local.

Entregables: suite verde, informes de fuzz y de rendimiento, binario instrumentado.
Aceptación: 0 fallos de sanitizer; 0 fugas en 8 h; presupuestos de `ARQUITECTURA.md` cumplidos;
cobertura de núcleo ≥ 70 %.
Riesgo: fuzz encuentra corrupción (mitigación: presupuesto de 2 días para correcciones).

---

### F8 — Distribución (5 días)

**Objetivo**: instalar sin fricción en Macs ajenos.

Tareas
- Build universal arm64+x86_64, `lipo` verificado, hardened runtime y entitlements mínimos.
- Firma Developer ID, notarización, engrapar el ticket, verificación con `spctl`.
- DMG con fondo, acuerdo de licencia y arrastre a Aplicaciones; `dSYM` archivado.
- Página de descarga, notas de versión y actualización manual documentada.

Entregables: DMG notarizado y reproducible.
Aceptación: instalación limpia en Mac Intel y Apple Silicon sin avisos; `spctl -a -vv` acepta;
primer arranque < 2 s.
Riesgo: cambios de notarización (mitigación: probar con antelación y guardar el flujo).

## 3. Orden y dependencias

```
F0 → F1 → F2 → F3 ─┬→ F4 → F5 → F6 → F7 → F8
                    └───────────────↗
```

- F4 necesita F2 (modelo de capas) y F3 (carga de estampas).
- F5 puede solaparse con F4 usando la reserva CPU.
- F6 necesita F2 y F5 (diálogos y panel de capas).

## 4. Presupuestos de rendimiento (obligatorios desde F1)

| Métrica | Límite |
|---|---|
| Latencia entrada→píxel (p95) | ≤ 12 ms |
| Frame de composición 4000², 8 capas | ≤ 8 ms CPU / ≤ 8 ms GPU |
| Memoria con 30 baldosas + 8 capas 4000² | ≤ 900 MB |
| Undo de trazo de 1 M px | ≤ 50 ms, ≤ 24 MB |
| Arranque en frío | ≤ 2 s |
| Apertura de `.crea` de 50 MB | ≤ 1,5 s |
| Fugas en 8 h | 0 |
| Crashes por sesión | < 0,01 |

## 5. Definición de terminado

Una tarea está terminada cuando: compila sin warnings, tiene prueba (unitaria, dorada o de
rendimiento), pasa `make check`, está documentada en `docs/` y medida contra su presupuesto. Una fase
termina cuando su gate se cumple con evidencia adjunta en el PR.

## 6. Riesgos del plan

| Riesgo | Prob. | Impacto | Respuesta |
|---|---|---|---|
| Alcance de paridad con CSP | alta | alta | MVP cerrado; todo lo demás a v2 |
| `.clip` más complejo de lo previsto | media | alta | solo lectura y mejor esfuerzo; formato propio como principal |
| Divergencia GPU/CPU | media | media | oráculo CPU y tolerancia; reserva automática |
| Tabletas no estándar | media | media | matriz de dispositivos y plan `CGEvent` |
| Un solo desarrollador | alta | alta | hitos cortos, gates y documentación para relevo |

## 7. Legal

- Código propio, licencia MIT.
- El pseudocódigo y los volcados pertenecen a CELSYS: se usan como referencia, no se redistribuyen
  como código.
- Los assets de la app instalada (pinceles, papeles) se leen del sistema del usuario; los iconos
  propios se dibujan de nuevo.
- Nombres de clase y de formato se citan con fines descriptivos.
