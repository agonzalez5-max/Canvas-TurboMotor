# Plan técnico: llevar el motor de lienzo al siguiente nivel

> Desarrollo de las 16 mejoras del punto 4 de [`ANALISIS.md`](ANALISIS.md).
> Cada item: **qué · por qué · cómo (algoritmo) · esfuerzo · dependencias**.
> Conceptos generales de ingeniería gráfica (clean-room); no es código de CLIP STUDIO.

---

## Orden de ejecución recomendado (por impacto)

```
HITO 1 (rendimiento base):    11 caché de capas → 2 tileado → 1 undo por región
HITO 2 (calidad de color):     9 mezcla lineal → 8 gestión ICC
HITO 3 (pincel expresivo):     4 espaciado por curvatura → 6 textura → 5 histéresis → 7 acuarela
HITO 4 (GPU/escala):          12 rasterizado compute → 13 compresión → 14 preview GPU
HITO 5 (UX/automatización):   10 ajustes no destructivos → 15 variantes data-driven → 16 macros → 3 LOD
```

---

## Fase A — Robustez del núcleo

### 1. Undo por franja/región (no por estampa completa)

**Qué**: en vez de guardar el lienzo completo en cada trazo, guardar solo el **rectángulo sucio** (dirty region) antes y después del trazo.

**Por qué**: un trazo de miles de estampas sobre un lienzo de 10 000×10 000 pesaría ~400 MB si se guarda completo; por región, unos pocos MB.

**Cómo**:
```
Al iniciar trazo: dirtyRect = boundingBox(estampas)
Al terminar:      antes = leerPixels(dirtyRect)
                  ... aplicar estampas ...
                  después = leerPixels(dirtyRect)
                  pushUndo({ region: dirtyRect, before: antes, after: después })
```
- Estructura: `UndoStep { Rect region; Tile[] before; Tile[] after; }`.
- Comprime `before/after` con RLE o LZ4 (se alinea con el item 13).
- El histórico `PWUndoModel` (límite 200) pasa a almacenar regiones, no lienzos.

**Esfuerzo**: medio · **Depende de**: 2 (tileado) para regiones alineadas a tile.

### 2. Tileado del lienzo

**Qué**: dividir el lienzo en **baldosas fijas** (256×256 o 512×512 px); solo las visibles se cargan/renderizan.

**Por qué**: permite lienzos enormes con memoria acotada y repintado local.

**Cómo**:
```
struct Tile { uint16 x, y; Texture tex; bool dirty; uint32 version; }
TileGrid = map<(x,y), Tile>   // solo baldosas existentes

render(viewport):
  tilesVisibles = intersección(viewport, TileGrid)
  for t in tilesVisibles: dibujar(t.tex en su posición)
```
- El `PWBrushOffscreenSet` (50 slots de buffers) ya es un embrión de esto: cada slot → una baldosa o un buffer de trabajo.
- Integrar con **caché de capas** (item 11): la capa es un TileGrid, no una imagen única.

**Esfuerzo**: alto (es estructural) · **Depende de**: nada.

### 3. Mipmaps / LOD para zoom lejano

**Qué**: precalcular una **pirámide de resoluciones** por baldosa (½, ¼, ⅛…) y usarla al alejar.

**Por qué**: en zoom-out lejano sin LOD se muestrean/redibujan millones de píxeles para ver 100.

**Cómo**:
```
por baldosa: mip0 = tex; mip1 = downsample(mip0); mip2 = downsample(mip1)...
render(zoom): nivel = -log2(zoom); usar mip[min(nivel, max)]
```
- Al invalidar una baldosa, marcar toda su cadena de mips como sucia.

**Esfuerzo**: bajo-medio · **Depende de**: 2 (tileado).

---

## Fase B — Pincel más expresivo

### 4. Espaciado adaptativo por curvatura

**Qué**: reducir el espaciado entre estampas en **curvas cerradas** para que no se vean "rosarios" de puntos separados.

**Por qué**: el espaciado fijo por velocidad (`PWBrushVelocityMeasure`) deja huecos en curvas.

**Cómo**:
```
para cada trío de puntos p[i-1], p[i], p[i+1]:
    curvatura = ángulo(p[i]-p[i-1], p[i+1]-p[i])
    espaciado[i] = base * clamp(1 - k*curvatura, min, 1)
```
- `k` = sensibilidad (0 = desactivado). Estampas = interpolar a lo largo de la ruta con `espaciado[i]`.

**Esfuerzo**: bajo · **Depende de**: nada (se integra en `PWBrushPlot`).

### 5. Mezcla por presión/tilt con histéresis (anti-temblor)

**Qué**: suavizar las transiciones de tamaño/opacidad/dureza para que el temblor de la mano no produzca saltos.

**Por qué**: el mapeo directo presión→valor amplifica el ruido del sensor.

**Cómo**:
```
valorSuave = valorSuave + α * (valorObjetivo - valorSuave)   // low-pass, α ≈ 0.2-0.4
// o histéresis: solo cambiar si |Δ| > umbral, y moverse un % fijo
```
- α se modula por velocidad (a más velocidad, más suavizado).

**Esfuerzo**: bajo · **Depende de**: nada (se integra en `PWBrushParameterEffector`).

### 6. Textura con rotación/acumulación por trazo

**Qué**: rotar la textura de la punta según la **dirección** del trazo (o acumularla a lo largo), en vez de estamparla siempre igual.

**Por qué**: las puntas con textura (papel, grano) se ven "estampadas" si no rotan/acumulan.

**Cómo**:
```
ángulo = atan2(dy, dx) del segmento actual
stamp(textura, pos, rotación=ángulo)
// variante "acumulación": rotación += pasoPorEstampa (scroll de textura)
```
- Guardar la rotación en el `PWBrushDrawUnit` para que el hilo la aplique.

**Esfuerzo**: medio · **Depende de**: nada.

### 7. Acuarela con difusión real (flujo de agua)

**Qué**: pasar del "borde de agua" (doble buffer de `PWBrushWaterEdge`) a una **simulación de flujo** de agua/pigmento entre celdas.

**Por qué**: el borde es un efecto local; la acuarela real se difunde (pigmento migra a zonas húmedas).

**Cómo** (modelo clásico de Curtis et al. 1997):
```
mantener 3 campos por celda: agua W, pigmento P, y papel (capacidad)
por tick:
    fluir agua:    W'[c] = W[c] + d * Σ(W[v] - W[c])        (vecinos 4)
    mover pigmento: P'[c] proporcional al flujo de agua
    secado:        reducir W según evaporación
```
- Ejecutar la simulación solo en las baldosas mojadas (integra con 2 tileado).
- Resultado compuesto sobre el lienzo cada tick (reemplaza `WaterEdgeSimulate`).

**Esfuerzo**: alto (es el item más difícil) · **Depende de**: 2 (tileado), 12 (GPU para que sea interactivo).

---

## Fase C — Composición y color

### 8. Gestión de color completa (ICC / wide-gamut / CMYK)

**Qué**: trabajar en un **espacio de trabajo amplio** (p. ej. lineal sRGB o ProPhoto) y convertir a/desde el espacio de pantalla/impresión con **perfiles ICC**.

**Por qué**: sin esto los colores cambian entre pantalla e impresión y se pierde gama.

**Cómo**:
```
píxeles internos: float32 en espacio lineal (working space)
display:  lineal → aplicar TRC → matriz → espacio del monitor (perfil ICC)
print:    working space → CMYK vía perfil ICC (lcms2)
```
- Biblioteca: **lcms2** (estándar de facto) o equivalentes.
- Guardar el perfil embebido en el `.clip` (los chunks de Odyssey ya permiten etiquetarlo).

**Esfuerzo**: medio-alto · **Depende de**: 9 (lineal), y afecta a todo el pipeline.

### 9. Modos de mezcla en espacio lineal (float)

**Qué**: hacer la composición en **float lineal no-premultiplicado**, no en 8 bits gamma.

**Por qué**: evita *banding* y resultados erróneos en mezclas (multiplicar, pantalla) si se hace en gamma.

**Cómo**:
```
blend(fg, bg, modo):
    fg_lin = srgbToLinear(fg)   // si viene de 8 bits
    bg_lin = srgbToLinear(bg)
    out_lin = aplicarModo(fg_lin, bg_lin)   // modos PWComposite* en lineal
    return linearToSrgb(out_lin)
```
- Los `PWComposite*` (matrices de color) se reinterpretan en lineal.

**Esfuerzo**: medio · **Depende de**: 8 (comparten el pipeline de color).

### 10. Capas de ajuste no destructivas + máscaras vectoriales

**Qué**:
- **Capa de ajuste**: un nodo de la pila que aplica un filtro (curvas, HSL, etc.) a todo lo que tiene debajo, sin alterar píxeles.
- **Máscara vectorial**: una ruta/curva que recorta la capa (editable, no destructiva).

**Por qué**: edición reversible; es lo que separa un editor "de juguete" de uno profesional.

**Cómo**:
```
capa de ajuste = nodo con tipo=FILTRO + parámetros; al componer:
    resultado = filtro( composición de capas inferiores )
máscara vectorial = Path2D + regla de relleno (even-odd/non-zero);
    al rasterizar la capa, aplicar la máscara como esténcil
```
- Integra con `PWLayerComp`/`PWLayerRender` (ya separan "qué" de "cómo").

**Esfuerzo**: medio · **Depende de**: 11 (caché para no recalcular el ajuste).

---

## Fase D — Rendimiento

### 11. Caché de capas como texturas GPU

**Qué**: rasterizar cada capa una vez y **cachearla como textura**; re-renderizar solo la capa que cambió.

**Por qué**: el mayor ahorro posible: el repintado pasa de O(todas las capas) a O(capa modificada + composición final).

**Cómo**:
```
por capa: version, texture (GPU), dirty
al modificar capa: dirty = true
composición: por capa (de abajo a arriba):
    si dirty: rasterizar capa → textura; dirty = false
    mezclar textura sobre el acumulador (modo de mezcla de la capa)
```
- El acumulador final se cachea también (solo se recompone si alguna capa cambió).

**Esfuerzo**: medio · **Depende de**: 2 (tileado) para capas grandes.

### 12. Rasterizado en GPU (compute/vertex)

**Qué**: rasterizar las estampas del pincel en la **GPU** (compute shader / vertex+instancing), no en CPU multi-hilo con volcado a GL.

**Por qué**: el patrón actual (CPU `PWBrushDrawUnit` en hilos → subir a GL) tiene un cuello de botella de transferencia CPU↔GPU.

**Cómo**:
```
opción A (instancing): una estampa = un quad con la textura de la punta; dibujar N estampas
                       en una draw call instanciada (posición+rotación+escala por instancia).
opción B (compute):     un compute shader que escriba las estampas directamente en la
                       textura del tile, en paralelo.
```
- La opción A es la más simple y natural para estampas; la B para simulación (acuarela).

**Esfuerzo**: alto · **Depende de**: 2 (tileado).

### 13. Compresión de buffers offscreen y del histórico

**Qué**: comprimir los buffers (`PWBrushOffscreenSet`) y las regiones de undo.

**Por qué**: reduce memoria (lienzos grandes + histórico) y tráfico CPU↔GPU.

**Cómo**:
- Undo (item 1): RLE para regiones uniformes; LZ4 para el resto.
- Buffers de trabajo: si son temporales, no persistirlos; solo cachear lo necesario.

**Esfuerzo**: bajo · **Depende de**: 1.

---

## Fase E — UX / herramientas

### 14. Preview del pincel en GPU

**Qué**: dibujar el **cursor/preview** del pincel como un overlay GPU barato (un quad con la punta), no a través del pipeline completo de dibujo.

**Por qué**: el preview debe ir a 60 fps aunque el trazo real tarde.

**Cómo**:
```
renderLoop: ... composición del lienzo ...
            dibujar( quad con textura de punta, en la posición del cursor, escala = tamaño )
```
- Reutiliza la textura de la punta ya generada por `PWBrushStyle`.

**Esfuerzo**: bajo · **Depende de**: 11.

### 15. Variantes de herramienta data-driven

**Qué**: cargar las variantes (`PWToolVariant`) desde **configuración** (JSON/declarativo), no hardcodearlas en factories.

**Por qué**: añadir/editar pinceles sin recompilar.

**Cómo**:
```
variantes.json: [ { id:"lapiz", base:"brush", tamaño:..., textura:"...", dinámica:{...} }, ... ]
al cargar: PWToolManager lee el JSON y registra PWToolVariant
```
- El `PWToolManagerMap` ya es un mapa; solo hay que alimentarlo con datos externos.

**Esfuerzo**: medio · **Depende de**: nada.

### 16. Grabación de macros / acciones (replay de comandos)

**Qué**: grabar secuencias de `PWDoCommand` y reproducirlas.

**Por qué**: el patrón Command ya está; solo falta persistir/reproducir la secuencia.

**Cómo**:
```
grabación: cada comando ejecutado se serializa (tipo + parámetros) a una lista
reproducción: crear los comandos desde la lista y ejecutarlos en orden
```
- Reutiliza la serialización de Odyssey (los comandos ya son serializables).

**Esfuerzo**: bajo-medio · **Depende de**: nada.

---

## Plan de trabajo por hitos

| Hito | Items | Resultado visible | Esfuerzo |
|---|---|---|---|
| **1. Rendimiento base** | 11, 2, 1 | lienzo grande fluido + undo ligero | alto |
| **2. Color** | 9, 8 | colores correctos pantalla/impresión, sin banding | medio-alto |
| **3. Pincel expresivo** | 4, 6, 5, 7 | pinceles naturales (curvas, textura, acuarela) | medio-alto |
| **4. GPU/escala** | 12, 13, 14 | miles de estampas/s + preview 60 fps | alto |
| **5. UX/automatización** | 10, 15, 16, 3 | ajustes no destructivos, variantes, macros, zoom suave | medio |

**Resumen**: el motor ya tiene la estructura correcta (MVC + elementos + comandos + GPU). El camino a "potente" es, en orden: **caché+tileado** (Hito 1) → **color lineal+ICC** (Hito 2) → **pincel expresivo** (Hito 3) → **rasterizado GPU** (Hito 4) → **UX/automatización** (Hito 5).
