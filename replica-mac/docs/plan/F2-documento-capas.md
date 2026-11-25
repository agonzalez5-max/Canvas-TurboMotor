# F2 — plan de documento, capas y formato

Estado: **núcleo hecho; UI de documento pendiente** · 2026-11-26 · Referencia:
[`docs/ida/f2-capas.md`](../ida/f2-capas.md)

Implementado: `Layer` (raster, propiedades, máscara), `Document` (pila ordenada, composición por
píxel y por región con alfa), `DocumentHistory` (insertar/borrar/mover/propiedad/máscara
reversibles), formato `.crea` v0 con CRC y guardado atómico, panel de capas y Abrir/Guardar.
Pendiente: autoguardado y recuperación, diálogo de documento completo, composición en espacio
lineal verificable contra oráculo y grupos/ajustes funcionales.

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
6. UI: panel de capas (visibilidad, opacidad, modo, orden, duplicar, borrar), indicador de capa
   activa y diálogo de tamaño de documento.

Fuera: grupos anidados funcionales, ajustes con máscara de recorte, texto y `.clip` (F6).

## Gate G2

- 8 capas a 4000² sin artefactos de mezcla; composición determinista contra oráculo.
- Undo de trazo de 1 M px p95 ≤ 50 ms y ≤ 24 MB.
- Round-trip `.crea` byte a byte en 100 % de los casos sin cambios.
- Recuperación tras `kill -9` con pérdida ≤ 30 s.
- Ninguna operación de capa deja el documento en estado inválido (capa activa siempre válida).

## Notas de implementación

- `Document::composite` y `Layer::composeRegion` avanzan filas con `dstWidth * 4`: el ancho es en
  píxeles, no en bytes. El error se veía como contenido comprimido a la cuarta parte del búfer.
- Composición con alfa real (el lienzo vacío queda transparente y el tablero lo pinta el render).
- La vista evita recorrer la pila cuando hay una sola capa visible opaca en modo normal:
  p95 4,8 ms a 120 evt/s. Con dos capas compuestas, p95 ≈ 11 ms (límite del gate: 12 ms).
- `CSP_DUMPBUF=1` vuelca el render de pantalla para revisión visual.
