# Profundización completa por subsistemas

> Ingeniería inversa educativa (vía MCP de IDA Pro) de la aplicación de referencia (`Motor`).
> Extiende [`FUNCIONALIDAD.md`](FUNCIONALIDAD.md) con el detalle de jerarquías, layouts y algoritmos de cada subsistema.

---

## 1. Pipeline de filtros

### Arquitectura en 3 capas

| Capa | Clases | Rol |
|---|---|---|
| **Datos** | `FilterGaussBlur` (40 B) | radio + buffers del filtro |
| **Pass (interfaz estándar)** | `PW*FilterPass` (5 vfuncs) | `run` / `getsize` / `process` + 2 dtor |
| **Handler (aplicación)** | `PW*FilterHandler` (2–3 vfuncs) | lógica por-pixel alternativa |
| **Extensión (plugins)** | `ExtensionFilterModule` + `SExtensionFilterModuleFilter{Initialize,Run,Terminate}Host` | filtros como **plugins** |

La interfaz de un filtro (`GaussianBlurFilterPass`, tamaño ~2368 B):
- `+48` → sub-objeto **kernel** (tabla del desenfoque).
- `+2344/+2352/+2360` → radio/tamaño del filtro.
- `run(input)` (vfunc2): lee el buffer de entrada (`sub_102C790CC`), calcula tamaño, llama al núcleo con el radio.
- `getsize()` (vfunc3): calcula el tamaño del buffer desde el radio (`sub_10252C5DC`).
- `process()` (vfunc4, ~12 KB): el **bucle de convolución** por-pixel.

### Inventario de efectos
- **Desenfoque**: gaussiano, lateral (movimiento), radial (zoom), lens (DoF).
- **Nitidez/realce**: unsharp mask, glow.
- **Geométrico/artístico**: crystalize (mosaico), inflate, drop shadow, noise, film-camera, flow-based abstraction, drawing extraction, chromatic aberration.
- **Color**: HSV, sepia, **LUT**, umbral, binarización, transferencia de color, adaptación cromática.
- **Pipeline raster**: `RasterFilterPass`/`Handler`/`RunInfo`/`RunResult` (por pasadas).

---

## 2. Gestión de color

| Clase | Tamaño | Detalle |
|---|---|---|
| `ColorManagement` | ~4720 B | **motor de color**: dos sub-perfiles (+16/+72) + **LUT de 4160 B** (+128) + tabla de 320 B (+4288) → transformaciones de espacio de color |
| `ColorManagementModule` | 16 B | par de IDs de espacio de color (`m_spaceA`/`m_spaceB`) |
| `ColorManagementInfoset` | 24 B | sub-conjunto de info (valores `0x100000002`) |
| `ColorSet` | ~320 B | conjunto/paleta de colores |
| `CMYKColor` / `ApplicationColor` | — | colores CMYK/aplicación |

Complementos: `ColorPickerCtrl` (circular/lineal × 1D/2D), `ColorCircleController/View`, `ColorPaletteExtraction` (extraer paleta), `ColorReduction`/`FromPalette` (reducir a paleta), `ColorHistoryManager`, `ColorBlendCtrl` (mezcla).

**Conclusión**: la gestión de color **sí existe** (LUT + perfiles + CMYK), no falta añadirla — solo profundizar.

---

## 3. Motor 3D

Escena 3D completa integrada en el documento (elementos `Element`):

| Grupo | Clases |
|---|---|
| **Cámara** | `3DCameraInfo` (matrices + array de nodos), `3DCameraNodeInfo`, `3DCameraTrackUtility` |
| **Maniquí/referencia** | `3DDessindollInfo` (+pose), `3DDessindollConfig`, `3DCharacterInfo` |
| **Geometría** | `3DDMeshDataT`, `3DDVertexData`, `3DDDrawElem` |
| **Buffers** | `3DIBufferManager`, `3DIFrameBuffer`, `3DIIndexBuffer`, `3DIVertexBuffer`, `3DIRenderBuffer` |
| **Material** | `3DDPBRMaterialParam` (PBR), `3DDPhongMaterialParam` (Phong) |
| **Iluminación** | `3DDLightsInfo`, `3DDFogInfo`, `3DDRenderingSetting` |
| **Física** | `3DIPhysicsSimulationManager` |
| **Render** | `3DCOpenGL*` + shaders (`3DIOpenGLShader`) |

`3DCameraInfo` (→ Element) guarda las **matrices de cámara** (+88..+184) y un **array de nodos** (inicializado en bucle, 16 B por nodo).

---

## 4. Texto / CJK

Motor tipográfico completo:

| Capa | Clases |
|---|---|
| **Glifo** | `Glyph`, `AttributedGlyph` |
| **Imagen de glifo** | `GlyphImageMono/Gray/GrayOversampling` (calidad de rasterizado) |
| **Generación** | `GlyphGenerator` |
| **Composición** | `GlyphPlacement` + ~40 subclases |
| **Herramienta** | `TextTool` (79 vfuncs, → `ToolOperation`; estado de fuente/tamaño/estilo/selección) |

Las ~40 subclases de `GlyphPlacement` revelan las capacidades **CJK**:
- **Kerning**, **justificación**, **alineación**.
- **Ajuste de palabra** horizontal y **vertical** (`...WordWrappingVertical`).
- **Ruby** (`GlyphPlacementLineAdvanceRuby*`).
- **Posicionamiento de marcas** (`...MarkPositioning*`).
- Métricas alternas, compresión de espacios, alineación por rectángulo de dibujo.

Es un motor de texto pensado para **texto vertical japonés + ruby**, característico del manga.

---

## 5. Tonos de trama (manga)

| Clase | Rol |
|---|---|
| `Tone` (~720 B) | la **trama**: patrones de puntos/líneas (matrices xmmword), frecuencia (30.0), opacidad (255), tipo (2), matriz de patrón rellenada en bucle |
| `ToneDraw` | dibujo de trama |
| `ToneRenderer` | rasterizado de trama |
| `ToneWorkData` | datos de trabajo |
| `ToneGradationBar` (→ View) | barra de degradado de trama |

---

## 6. Materiales

| Clase | Tamaño/vfuncs | Detalle |
|---|---|---|
| `Material` | 13 vfuncs (→ Element) | material con **listas de hijos** (+120/+144 auto-referenciadas) → materiales jerárquicos |
| `FileMaterial` | 10 vfuncs (→ Element) | material de archivo |
| `CatalogMaterial` | 2 vfuncs | material de **catálogo descargable** |
| `MaterialManager` | 2 vfuncs | gestor |

+ trabajos en segundo plano (`MaterialJobInfo`/`ProgressInfo*`) para descarga/procesado.

---

## 7. IA (AILIA)

| Clase | vfuncs | Rol |
|---|---|---|
| `AILIANetwork` | 8 | **wrapper de la red neuronal** AILIA: contexto de 112 B (sub-objeto) + interfaz de inferencia |
| `AiDisturbanceImageGenerator` | 2 | generador de imagen por IA |
| `TimeLapseAiDisturbanceFilter` | 3 | filtro IA en time-lapse |
| `Interfaz::AiDisturbanceImageGenerator` / `TimeLapseAiDisturbanceFilter` | — | UI de las funciones IA |

`AILIANetwork` es un wrapper fino (8 vfuncs = cargar modelo / ejecutar / obtener E/S) sobre un contexto de inferencia.

---

## 8. Animación

- `TimeLine` (10 vfuncs, → Element) — la **línea de tiempo**.
- `Animation*` — celdas, onion skin (`AnimationOnionSkinSettingDialogBox`), asignación de cels.
- `TimeLapse*` — time-lapse.
- `PW*Frame*` (28 clases) — fotogramas.

---

## 9. Batch y publicación

| Clase | Rol |
|---|---|
| `BatchManager` / `BatchPlay` / `BatchSource` | **procesamiento por lotes** |
| `ImportAbr` (+ `ImportedBrush`, `PatternInfo`) | **importa pinceles ABR de Photoshop** (interoperabilidad) |
| `ExportStream` / `ImportStream` / `ImportResourceStream` | export/import |
| `Interfaz::BookBinding*` | encuadernación, export OPF/eBook, **subida a Kindle KDP** |

---

## 10. Capa UI (Interfaz, ~972 clases)

Patrón MVC (`UR*Controller` + `UR*View` + `UR*DialogBox`), con diálogos específicos por funcionalidad:
- Filtros con **preview** (`BinarizationFilterPreviewExecuteFilter`).
- Pincel (`BrushEffectorController/Dialog/View`, `BrushPresetPopupView`).
- Acciones/atajos (`ActionController`, `ActionSetListView`).
- Alineación (`AlignDistribute*`), color (`ColorBlend*`), etc.

---

## Conclusión del "potencia"

La app combina, sobre un núcleo **MVC + Command + Element-tree + GPU batching + hilos + serialización chunk/cell**:
1. **48 filtros** extensibles por plugins (interfaz estándar de 5 vfuncs).
2. **Gestión de color LUT + CMYK** (no falta: existe).
3. **3D completo** (maniquíes, física, PBR) como referencia de dibujo.
4. **Tipografía CJK** (vertical + ruby).
5. **Tonos de trama manga**.
6. **Materiales** jerárquicos + catálogo descargable + PBR.
7. **IA** (AILIA) para generación.
8. **Interoperabilidad** (importa pinceles **ABR de Photoshop**).
9. **Flujo cómic → libro** (lotes + encuadernación + Kindle).
10. **UI completa** (~972 clases) en MVC.
