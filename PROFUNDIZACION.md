# Profundización completa por subsistemas

> Ingeniería inversa educativa (vía MCP de IDA Pro) de CLIP STUDIO PAINT (Planeswalker).
> Extiende [`FUNCIONALIDAD.md`](FUNCIONALIDAD.md) con el detalle de jerarquías, layouts y algoritmos de cada subsistema.

---

## 1. Pipeline de filtros

### Arquitectura en 3 capas

| Capa | Clases | Rol |
|---|---|---|
| **Datos** | `PWFilterGaussBlur` (40 B) | radio + buffers del filtro |
| **Pass (interfaz estándar)** | `PW*FilterPass` (5 vfuncs) | `run` / `getsize` / `process` + 2 dtor |
| **Handler (aplicación)** | `PW*FilterHandler` (2–3 vfuncs) | lógica por-pixel alternativa |
| **Extensión (plugins)** | `PWExtensionFilterModule` + `SExtensionFilterModuleFilter{Initialize,Run,Terminate}Host` | filtros como **plugins** |

La interfaz de un filtro (`PWGaussianBlurFilterPass`, tamaño ~2368 B):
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
- **Pipeline raster**: `PWRasterFilterPass`/`Handler`/`RunInfo`/`RunResult` (por pasadas).

---

## 2. Gestión de color

| Clase | Tamaño | Detalle |
|---|---|---|
| `PWColorManagement` | ~4720 B | **motor de color**: dos sub-perfiles (+16/+72) + **LUT de 4160 B** (+128) + tabla de 320 B (+4288) → transformaciones de espacio de color |
| `PWColorManagementModule` | 16 B | par de IDs de espacio de color (`m_spaceA`/`m_spaceB`) |
| `PWColorManagementInfoset` | 24 B | sub-conjunto de info (valores `0x100000002`) |
| `PWColorSet` | ~320 B | conjunto/paleta de colores |
| `PWCMYKColor` / `PWApplicationColor` | — | colores CMYK/aplicación |

Complementos: `PWColorPickerCtrl` (circular/lineal × 1D/2D), `PWColorCircleController/View`, `PWColorPaletteExtraction` (extraer paleta), `PWColorReduction`/`FromPalette` (reducir a paleta), `PWColorHistoryManager`, `PWColorBlendCtrl` (mezcla).

**Conclusión**: la gestión de color **sí existe** (LUT + perfiles + CMYK), no falta añadirla — solo profundizar.

---

## 3. Motor 3D

Escena 3D completa integrada en el documento (elementos `PWElement`):

| Grupo | Clases |
|---|---|
| **Cámara** | `PW3DCameraInfo` (matrices + array de nodos), `PW3DCameraNodeInfo`, `PW3DCameraTrackUtility` |
| **Maniquí/referencia** | `PW3DDessindollInfo` (+pose), `PW3DDessindollConfig`, `PW3DCharacterInfo` |
| **Geometría** | `PW3DDMeshDataT`, `PW3DDVertexData`, `PW3DDDrawElem` |
| **Buffers** | `PW3DIBufferManager`, `PW3DIFrameBuffer`, `PW3DIIndexBuffer`, `PW3DIVertexBuffer`, `PW3DIRenderBuffer` |
| **Material** | `PW3DDPBRMaterialParam` (PBR), `PW3DDPhongMaterialParam` (Phong) |
| **Iluminación** | `PW3DDLightsInfo`, `PW3DDFogInfo`, `PW3DDRenderingSetting` |
| **Física** | `PW3DIPhysicsSimulationManager` |
| **Render** | `PW3DCOpenGL*` + shaders (`PW3DIOpenGLShader`) |

`PW3DCameraInfo` (→ PWElement) guarda las **matrices de cámara** (+88..+184) y un **array de nodos** (inicializado en bucle, 16 B por nodo).

---

## 4. Texto / CJK

Motor tipográfico completo:

| Capa | Clases |
|---|---|
| **Glifo** | `PWGlyph`, `PWAttributedGlyph` |
| **Imagen de glifo** | `PWGlyphImageMono/Gray/GrayOversampling` (calidad de rasterizado) |
| **Generación** | `PWGlyphGenerator` |
| **Composición** | `PWGlyphPlacement` + ~40 subclases |
| **Herramienta** | `PWTextTool` (79 vfuncs, → `PWToolOperation`; estado de fuente/tamaño/estilo/selección) |

Las ~40 subclases de `PWGlyphPlacement` revelan las capacidades **CJK**:
- **Kerning**, **justificación**, **alineación**.
- **Ajuste de palabra** horizontal y **vertical** (`...WordWrappingVertical`).
- **Ruby** (`PWGlyphPlacementLineAdvanceRuby*`).
- **Posicionamiento de marcas** (`...MarkPositioning*`).
- Métricas alternas, compresión de espacios, alineación por rectángulo de dibujo.

Es un motor de texto pensado para **texto vertical japonés + ruby**, característico del manga.

---

## 5. Tonos de trama (manga)

| Clase | Rol |
|---|---|
| `PWTone` (~720 B) | la **trama**: patrones de puntos/líneas (matrices xmmword), frecuencia (30.0), opacidad (255), tipo (2), matriz de patrón rellenada en bucle |
| `PWToneDraw` | dibujo de trama |
| `PWToneRenderer` | rasterizado de trama |
| `PWToneWorkData` | datos de trabajo |
| `PWToneGradationBar` (→ PWView) | barra de degradado de trama |

---

## 6. Materiales

| Clase | Tamaño/vfuncs | Detalle |
|---|---|---|
| `PWMaterial` | 13 vfuncs (→ PWElement) | material con **listas de hijos** (+120/+144 auto-referenciadas) → materiales jerárquicos |
| `PWFileMaterial` | 10 vfuncs (→ PWElement) | material de archivo |
| `PWCatalogMaterial` | 2 vfuncs | material de **catálogo descargable** |
| `PWMaterialManager` | 2 vfuncs | gestor |

+ trabajos en segundo plano (`PWMaterialJobInfo`/`ProgressInfo*`) para descarga/procesado.

---

## 7. IA (AILIA)

| Clase | vfuncs | Rol |
|---|---|---|
| `PWAILIANetwork` | 8 | **wrapper de la red neuronal** AILIA: contexto de 112 B (sub-objeto) + interfaz de inferencia |
| `PWAiDisturbanceImageGenerator` | 2 | generador de imagen por IA |
| `PWTimeLapseAiDisturbanceFilter` | 3 | filtro IA en time-lapse |
| `Urza::URAiDisturbanceImageGenerator` / `URTimeLapseAiDisturbanceFilter` | — | UI de las funciones IA |

`PWAILIANetwork` es un wrapper fino (8 vfuncs = cargar modelo / ejecutar / obtener E/S) sobre un contexto de inferencia.

---

## 8. Animación

- `PWTimeLine` (10 vfuncs, → PWElement) — la **línea de tiempo**.
- `PWAnimation*` — celdas, onion skin (`URAnimationOnionSkinSettingDialogBox`), asignación de cels.
- `PWTimeLapse*` — time-lapse.
- `PW*Frame*` (28 clases) — fotogramas.

---

## 9. Batch y publicación

| Clase | Rol |
|---|---|
| `PWBatchManager` / `PWBatchPlay` / `PWBatchSource` | **procesamiento por lotes** |
| `PWImportAbr` (+ `PWImportedBrush`, `PWPatternInfo`) | **importa pinceles ABR de Photoshop** (interoperabilidad) |
| `PWExportStream` / `PWImportStream` / `PWImportResourceStream` | export/import |
| `Urza::URBookBinding*` | encuadernación, export OPF/eBook, **subida a Kindle KDP** |

---

## 10. Capa UI (Urza, ~972 clases)

Patrón MVC (`UR*Controller` + `UR*View` + `UR*DialogBox`), con diálogos específicos por funcionalidad:
- Filtros con **preview** (`URBinarizationFilterPreviewExecuteFilter`).
- Pincel (`URBrushEffectorController/Dialog/View`, `URBrushPresetPopupView`).
- Acciones/atajos (`URActionController`, `URActionSetListView`).
- Alineación (`URAlignDistribute*`), color (`URColorBlend*`), etc.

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
