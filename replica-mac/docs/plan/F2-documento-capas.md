# F2 — plan de documento, capas y formato

Estado: **hecha; gate G2 cumplido** · 2026-11-26 · Referencia:
[`docs/ida/f2-capas.md`](../ida/f2-capas.md)

Implementado: `Layer` (raster, propiedades, máscara), `Document` (pila ordenada, composición por
píxel y por región con alfa), `DocumentHistory` (insertar/borrar/mover/propiedad/máscara
reversibles), formato `.crea` v0 con CRC y guardado atómico, panel de capas y Abrir/Guardar.
Hecho también: autoguardado cada 30 s en `~/Library/Application Support/ReplicaCSP/recuperacion.crea`
y restauración al abrir, con `⌘S`/`⌘O` para archivos del usuario.

Panel con modo de mezcla y máscara por capa, y diálogo de tamaño con límites. Pendiente: oráculo de
mezcla contra CELSYS (se hará con el importador `.clip`, F6) y grupos/ajustes funcionales (F6).

## Motivo

F1.5 dejó un lienzo de una capa con el motor y las herramientas listos. F2 introduce el documento
real para que el trazo, el undo y el guardado dejen de vivir en la vista.

## Alcance

1. `Layer`: raster con baldosas, nombre, visibilidad, bloqueo, opacidad, modo de mezcla y máscara
   opcional. Tipos grupo y ajuste quedan declarados, sin composición propia todavía.
2. `Document`: tamaño, pila ordenada de capas, capa activa, composición por región en espacio lineal
   y borrado sin copiar el documento.
3. Comandos de capa reversibles (insertar, borrar, reordenar, duplicar, propiedad, máscara) con el
   mismo `UndoStack`, guardando el estado previo como en `PWLayerInvisibleFlagSaver`.
4. Formato `.crea` v0 con cabecera, tabla de capas, chunks de baldosa con CRC32 y miniatura.
5. Guardado atómico, autoguardado cada 30 s y recuperación tras cierre forzado.
6. UI: panel de capas (visibilidad, opacidad, modo, máscara, orden, duplicar, borrar), indicador de
   capa activa y diálogo de tamaño de documento. **Hecho**.

Fuera: grupos anidados funcionales, ajustes con máscara de recorte, texto y `.clip` (F6).

## Gate G2

- 8 capas sin artefactos de mezcla; composición determinista. **Cumple** (determinismo):
  `testLargeCompositeDeterministic` compone dos veces una región de 1024² de un documento de 4000²
  con 8 capas y compara byte a byte; modos con propiedades conocidas en `testBlendModes`. Falta el
  oráculo externo de CELSYS, que se hará al importar `.clip`.
- Undo de trazo de 1 M px ≤ 50 ms y ≤ 24 MB. **Cumple**: 15,5 ms y 6,2 MB (`make perf`).
- Round-trip `.crea` byte a byte. **Cumple**: batería de 100 documentos variados
  (`testDocumentRoundTripBattery`) además del caso con máscara y mezcla; CRC y corrupción detectada.
- Recuperación tras `kill -9` con pérdida ≤ 30 s. **Cumple**: autoguardado de 30 s y restauración
  verificada reiniciando tras matar el proceso.
- Ninguna operación deja el documento inválido. **Cumple**: `fixActive`, borrado del último comando
  y pruebas de historial.

## Notas de implementación

- `Document::composite` y `Layer::composeRegion` avanzan filas con `dstWidth * 4`: el ancho es en
  píxeles, no en bytes. El error se veía como contenido comprimido a la cuarta parte del búfer.
- Composición con alfa real (el lienzo vacío queda transparente y el tablero lo pinta el render).
- La vista cachea por separado capas inferiores, activa y superiores: durante un trazo sólo se
  recompone la activa. Con una sola capa visible opaca en modo normal se evita la pila entera:
  p95 4,8 ms y 120 evt/s. Con dos y tres capas, p95 ≈ 8,6 ms y ≈ 100 evt/s (los blits de las
  particiones cuestan más; GPU queda para F4).
- Gate de undo medido con `make perf`: 1 M px, 25 baldosas, 6,2 MB, undo en 15,5–16,7 ms (límite
  50 ms).
- Composición a resolución nativa con 8 capas: 663 ms para 4000² completo (16 M px). A zoom de
  ajuste el render muestrea a resolución de pantalla y baja a decenas de ms; el compuesto a
  resolución nativa en tiempo real queda para la GPU (F4).
- `CSP_DUMPBUF=1` vuelca el render de pantalla para revisión visual.
