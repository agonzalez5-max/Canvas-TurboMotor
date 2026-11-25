# F2 — referencia IDA: capas, composición y operaciones

Base: IDB `CLIP STUDIO PAINT.i64` · consultas del 2026-11-25 · uso como referencia (ADR 0005).

## 1. Clases y tamaños

| Clase | Tamaño | Rol |
|---|---:|---|
| `PWLayer` | 584 B (0x248) | elemento de capa; hereda de `PWElement` |
| `PWLayerComp` | 216 B (0xD8) | elemento de **composición** (parámetros de mezcla de la capa) |
| `PWLayerRender` | 280 B (0x118) | ejecuta el render de una capa sobre un destino |
| `PWLayerManager` | — | gestor/iterador de capas |
| `PWLayerIterator` | — | recorrido ordenado |
| `PWLayerEffectInfo` / `PWLayerEffectUtility` | — | efectos de capa |
| `PWLayerConvert` / `PWLayerRenderForConvert` / `PWLayerRenderForRefer` | — | conversión y render para referencia |

`PWLayer` y `PWLayerComp` se construyen con dos `shared_ptr` (probablemente contexto y padre) más un
flag; ambos llaman primero a `PWElement__ctor`. Es un árbol de elementos con contexto compartido.

## 2. Operaciones (comandos de undo)

La familia `*DoCommand` confirma que **cada cambio de capa es un comando reversible**:

- `PWLayerInsertDoCommand`, `PWLayerDeleteDoCommand`, `PWLayerOrderDoCommand`
- `PWLayerPropertyDoCommand`, `PWLayerObjectPropertyDoCommand`, `PWLayerObjectCurrentDoCommand`
- `PWLayerMaskInsertDoCommand`, `PWLayerMaskDeleteDoCommand`, `PWLayerMaskSwapDoCommand`

`PWLayerInvisibleFlagSaver` guarda el flag de invisibilidad para restaurarlo: el undo también cubre
visibilidad. `PWLayerCopyParameterInfo` copia parámetros entre capas.

## 3. Constructor de `PWLayer` — inicialización observada

Offsets relativos a `this + 0x08` en el decompilado; **hipótesis**, pendientes de validar con xrefs:

| Offset absoluto | Valor inicial | Hipótesis |
|---|---|---|
| `+0x68` | `int 0` | tipo de capa (raster/vector) o modo |
| `+0x190` | `1` | opacidad escalar (1.0) |
| `+0x1C0` | `0x100` | flags empaquetados (visible/alfa) |
| `+0x238` (`f08[68]`) | byte 0, int 0 | estado de caché/derivados |
| `+0x240` (`f08[71]`) | byte 0 | flag de sincronización |

Dos árboles intrusivos (`f08[13]`, `f08[16]`) más listas en `f08[38]`: hijos, efectos y máscaras.
Los punteros `f08[10..12]` y `f08[47..48]` quedan a cero en el constructor.

## 4. Render

`PWLayerRender__Render(this, contexto, layer, bounds, destino, …, blend, …)`:

- Lee límites sucios de `this + 0xB8` (dos enteros) y los compara.
- Crea un destino intermedio y, si hay máscara (`a8`), la compone en una segunda pasada con
  `sub_103690CBC(..., 1, ...)`.
- El parámetro `a13` selecciona el modo (se compara con `1` para la ruta directa).
- `a14` distingue render normal de render para conversión/referencia.

Conclusión de diseño: la composición es **por capa y por región**, con destino intermedio y máscara
en pasada aparte. No hay una «pintura global» monolítica.

## 5. Mapeo a la réplica

| Binario | Nuestra pieza (F2) |
|---|---|
| `PWLayer` | `Layer` (raster/grupo/ajuste) con `blend`, `opacity`, flags |
| `PWLayerComp` | `LayerComp` con parámetros de mezcla por elemento |
| `PWLayerRender__Render` | `Compositor::renderLayer(region)` |
| `PWLayer*DoCommand` | `LayerCommand` (insert/delete/order/property/mask) sobre `UndoStack` |
| `PWLayerInvisibleFlagSaver` | el comando guarda el flag previo |
| máscara en 2.ª pasada | `Mask` aplicada después del color |

## 6. Pendiente de validar en F2

1. Confirmar por xrefs el offset de opacidad, modo y flags (usar `xref_query` sobre escrituras y
   `set_type` para tipar `PWLayer` con nombres reales).
2. Enumerar los valores de modo de mezcla (aparecen en `PWLayerCompLayerInfo`, sin métodos nombrados).
3. Confirmar si `PWLayerComp` vive dentro de `PWLayer` o es un elemento hermano.
4. Contraste con Ghidra (`tools/ghidra_diff.sh`) antes de fijar la estructura.
