# Arquitectura de la réplica (macOS, nativa)

## 1. Principios

1. **Núcleo sin UI**: todo el motor en C++17, sin AppKit, para poder probarlo por consola y reutilizarlo.
2. **Un solo sentido de dependencia**: UI → motor; el motor nunca incluye cabeceras de UI.
3. **Todo medible**: cada operación costosa tiene presupuesto y contador.
4. **Degradación**: si Metal falla, se usa el compositor CPU con el mismo contrato.
5. **Sin dependencias obligatorias**: solo SDK de macOS y `libcompression`.

## 2. Capas y módulos

```
App (AppKit, Objective-C++)
 ├── UI: ventana, barra, paneles, menús, diálogos, atajos, i18n
 ├── Controladores: herramienta activa, estado de entrada, comandos
 └── Puente: NSEvent → StrokeSample, CGImage → vista

Core (C++17, sin UI)
 ├── document: Document, LayerStack, Layer, Mask, Selection, ChunkStore
 ├── render: Compositor (CPU), MetalCompositor, TileCache, MipChain
 ├── brush: TipAtlas, Dynamics, Stabilizer, Engines (brush/pencil/airbrush/eraser/
 │          watercolor/spray/smudge)
 ├── tools: Tool, state machines, Fill, Lasso, Transform, Ruler
 ├── color: ColorSpace, Curves, LUT, Conversion
 ├── io: CreaWriter/CreaReader, ClipReader, PsdWriter, PngWriter, AbrReader
 ├── undo: UndoStack por región, compresión, historial
 └── base: RectI, Color, Bitmap, Tile, Log, Perf, TaskQueue
```

## 3. Estructura de directorios

```
replica-mac/
  Makefile
  resources/Info.plist
  src/
    core/
      base/            RectI, Color, Bitmap, Perf, TaskQueue
      document/        Document, LayerStack, Layer, Mask, Selection
      render/          Compositor, MetalCompositor, TileCache
      brush/           TipAtlas, Dynamics, Stabilizer, engines/
      tools/           Tool, FillTool, LassoTool, TransformTool
      color/           ColorSpace, Curves
      io/              crea/, clip/, export/
      undo/            UndoStack
    ui/
      CanvasView.mm    captura y presentación
      main.mm          ciclo de app
      panels/          inspector, capas, color, historial
    tests/
      unit/            geometría, mezcla, undo, parser
      golden/          render dorado + tolerancia
      perf/            arnés de presupuestos
  tests/smoke.sh
  docs/                decisiones, perf, formato
```

M0 actual: `src/core/{Types.h,Brush.h,TileCanvas.*,UndoStack.*}`, `src/ui/{CanvasView,main}.*`.

## 4. Modelo de datos

```cpp
struct TileKey { int32_t x, y; };

class Layer {
 public:
  LayerKind kind;                 // Raster, Group, Adjustment, Vector
  BlendMode blend;                // 16 modos
  float opacity;                  // 0..1, lineal
  bool visible, locked, alphaLocked;
  std::unique_ptr<Mask> mask;
  std::vector<std::unique_ptr<Layer>> children;  // solo grupos
  TileStore tiles;                // raster: mapa disperso TileKey → Tile
  uint64_t version;               // invalida caché y mips
};

class Document {
 public:
  SizeI size;                     // 1..30000 px por lado
  RectI canvasOrigin;
  LayerStack layers;
  ColorProfile profile;           // sRGB por defecto
  UndoStack undo;
  ChunkStore metadata;
};
```

- Baldosa: 256×256 RGBA8 **premultiplicado** en GPU, recto en CPU; se convierte en el puente.
- Coordenadas enteras con origen en la esquina superior izquierda del lienzo.
- `RectI` en píxeles de documento; la vista aplica zoom/rotación.

## 5. Entrada y trazo

```cpp
struct StrokeSample {
  float x, y;        // documento
  float pressure;    // 0..1
  float tiltX, tiltY;// -1..1
  float rotation;    // radianes
  double time;       // segundos
  bool tablet;
};

class Tool {
 public:
  virtual void begin(const StrokeSample&);
  virtual void move(const StrokeSample&);
  virtual void end(const StrokeSample&);
  virtual void cancel();
};
```

- La UI **coalesce** eventos por fotograma y entrega una polilínea; el motor interpola por longitud
  de arco con espaciado `spacing * diámetro` y estabilizador.
- Nunca se dibuja dentro del manejador de `NSEvent`; se encola y el hilo de render consume.

## 6. Hilos

| Hilo | Trabajo |
|---|---|
| Principal | AppKit, entrada, presentación |
| Render | consume la cola de trazos, compone, sube baldosas |
| IO | guardado, autoguardado, importación, exportación |
| Tareas | mipmaps, compresión de undo, miniaturas |

Reglas: las capas se escriben solo en el hilo de render; la UI lee copias inmutables con versión.
`TaskQueue` es una cola MPMC con límite y cancelación.

## 7. Render Metal

- `TileCache`: mapa `(layerID, tileKey, mip)` → `MTLTexture` con LRU y tope de memoria.
- Por frame: recolecta baldosas visibles, sube las sucias, ejecuta un `MTLComputePipeline` por modo de
  mezcla con `dispatchThreads` 16×16, y un pase final de presentación.
- Modos: `normal`, `multiply`, `screen`, `overlay`, `darken`, `lighten`, `colorDodge`, `colorBurn`,
  `hardLight`, `softLight`, `difference`, `exclusion`, `hue`, `saturation`, `color`, `luminosity`,
  `erase` (alpha).
- Composición en lineal float16; salida a sRGB.
- Mips: generación en compute al marcar sucia la baldosa; nivel elegido por `-log2(zoom)`.
- Reserva CPU con el mismo `Compositor` y comparación dorada en pruebas.

## 8. Color

`ColorSpace` encapsula perfil de entrada (sRGB, Display P3, CMYK básico) y matriz de conversión.
El pipeline interno trabaja en lineal; la gestión ICC completa queda para v2.

## 9. Formato `.crea`

Contenedor por chunks: `HEAD` (versión, tamaño, perfil), `LAYR` (jerarquía), `PIXL` (baldosas
comprimidas), `MASK`, `SEL `, `META`, `THMB`, `TAIL` con CRC32 por chunk y CRC global.
Escritura atómica: archivo temporal, `fsync`, `rename`. Lector tolerante: chunk desconocido se salta.

`.clip` se lee con un parser aparte y **nunca** se escribe en v1.

## 10. Build

- `Makefile` con objetivos `all`, `check`, `run`, `clean`, `universal`, `notarize`.
- Compilación por arquitectura y `lipo` para el universal; `-Wall -Wextra` y `-Werror` desde F2.
- `resources/Info.plist` versionado; el número de build se inyecta desde `git describe`.
- Firma ad-hoc en desarrollo (`SIGN_ID=-`), Developer ID en release.

## 11. Distribución

`codesign --options runtime`, entitlements mínimos (sin sandbox, sin JIT), notarización con
`notarytool`, `stapler`, verificación con `spctl`. DMG con `hdiutil` y diseño propio.

## 12. Pruebas

- Unitarias de geometría, mezcla, undo y parser.
- Doradas: PNG de referencia por escenario, comparación con tolerancia 1/255 y 0,1 % de píxeles.
- Rendimiento: `perf/` mide latencia, frame, memoria y undo contra los presupuestos.
- Fuzz: `libFuzzer` sobre lectores; corpus versionado.
- Sanitizers en la variante `make check-asan`.

## 13. Observabilidad

HUD con Hz de entrada, latencia p95, baldosas, memoria y estado de GPU. Log por categorías con nivel
configurable. Informe de crashes con `dSYM` y símbolos.

## 14. Relación con el material analizado

| Módulo | Referencia en IDA |
|---|---|
| `TileStore` / `TileCache` | `PWCanvas`, `PWBrushOffscreenSet` |
| `Brush` / `Dynamics` | `PWBrushStyle`, `PWBrushParameterEffector`, `PWBrushVelocityMeasure` |
| `Engine` de estampa | `PWBrushDraw`, `PWBrushBlot` |
| `Compositor` | `PWLayerRender`, `PWComposite*` |
| `UndoStack` | `PWDoCommand`, `PWUndoModel` (límite 200) |
| `CreaWriter` | `PWDataStream`, `PWDocumentOpenDB` (concepto, no compatibilidad) |
| `Tool` | `PWToolOperation` (máquina de estados) |
