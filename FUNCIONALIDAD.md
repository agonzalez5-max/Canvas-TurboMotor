# Funcionalidad y potencia — extracción completa desde IDA

> Segunda pasada profunda sobre **funcionalidad** (lo que la app puede hacer) y **potencia** (qué la hace grande).
> Fines educativos. Complementa [`ANALISIS.md`](ANALISIS.md), [`REPORT.md`](REPORT.md) y [`ARQUITECTURA.md`](ARQUITECTURA.md).

## Resumen ejecutivo

La aplicación de referencia no es solo un editor de píxeles: es una **suite de ilustración/cómic/anime** con estos subsistemas (conteo de clases reconstruido):

| Subsistema | Clases | Función |
|---|---|---|
| **Filtros/efectos** | ~48 | desenfoques, nitidez, color, artísticos + **plugins** |
| **Vector** | ~44 | dibujo vectorial + relleno |
| **Texto/glifo** | ~86 | tipografía **CJK** completa (vertical, ruby, kerning) |
| **Color** | ~73 | gestión de color, **CMYK**, pickers, paletas |
| **Materiales** | ~40 | catálogo descargable + materiales **PBR** |
| **3D** | ~167 | personajes, maniquíes, cámaras, física, PBR |
| **Tonos de trama** | ~5+ | tramas de manga |
| **Animación** | ~21 + timeline ~31 | celdas, onion skin |
| **Reglas** | ~35 | perspectiva, simetría, especiales |
| **IA** | AILIA + AiDisturbance | generación/asistencia por red neuronal |
| **Lotes** | ~3 | procesamiento por lotes |
| **Publicación** | BookBinding* | export a libro/eBook/Kindle |
| **UI (Interfaz)** | **~972** | controladores, vistas, diálogos |

---

## 1. Sistema de filtros / efectos

**Desenfoques**: `FilterGaussBlur`/`GaussianBlurFilterPass` (gaussiano), `LateralBlurFilterPass` (movimiento), `RadialBlurFilterPass` (zoom), `LensBlurFilterPass` (profundidad de campo).

**Nitidez/realce**: `UnsharpMaskFilterPass` (máscara de enfoque), `GlowEffectFilterPass` (resplandor).

**Geométricos/artísticos**: `CrystalizeFilterPass` (mosaico), `InflateFilterPass`, `DropShadowFilterPass`, `NoiseFilterPass`, `FilmCameraStyleFilterPass`, `FlowBasedAbstractionFilterPass` (abstracción), `DrawingExtractionFilterPass` (extracción de línea), `ChromaticAberrationFilterPass`.

**Color**: `HSVColorFilter` (matiz/sat/valor), `SepiaColorFilter`, `LookupTableColorFilter` (**LUT**), `ThresholdFilterHandler` (umbral), `BinarizationFilterHandler` (binarización), `ColorTransferFilterHandler` (transferencia de color), `ChromaticAdaptationTransformColorFilter` (adaptación cromática).

**Pipeline**: `RasterFilterPass`/`RasterFilterPassHandler`/`RasterFilterRunInfo`/`RasterFilterRunResult` = filtros **por pasadas** sobre raster.

**Extensibilidad**: `ExtensionFilterModule`/`ExtensionFilterModuleManager`/`ExtensionFilterReinforcement` → los filtros se pueden añadir **como plugins/extensiones**.

## 2. Vector + texto (CJK)

- **Dibujo vectorial**: `VectorDraw` (base) → `BrushDraw`/`Liquify`; `VectorStroke`, `DrawVectorFill`.
- **Motor de glifos** (`Glyph*`): imágenes de glifo en Mono/Gray/GrayOversampling (`GlyphImageMono/Gray/GrayOversampling`), generación (`GlyphGenerator`).
- **Composición tipográfica** (`GlyphPlacement*`, ~40 clases): kerning, justificación, alineación, **ajuste de palabra horizontal/vertical**, **ruby**, posicionamiento de marcas, compresión de espacios, métricas alternas. Es decir: soporte completo de **texto vertical y ruby** (típico del manga japonés).

## 3. Tonos de trama (manga)

`Tone` + `ToneDraw` + `ToneRenderer` + `ToneWorkData` + `ToneGradationBar` → **tramas de puntos/líneas** (screen tones) con degradado.

## 4. Color (gestión completa)

- **Gestión de color**: `ColorManagement` + `ColorManagementModule` + `ColorManagementInfoset` (perfiles/espacios de color).
- **CMYK**: `CMYKColor` + `ColorManagement` → soporte de impresión CMYK.
- **Pickers**: `ColorPickerCtrl` con variantes **circular/lineal × 1D/2D**, `ColorCircleController/View`, `ColorChartCtrl`.
- **Paletas**: `ColorSet`, `ColorPaletteExtraction` (extraer paleta de imagen), `ColorReduction`/`ColorReductionFromPalette` (reducir a paleta), `ColorHistoryManager` (historial).
- **Mezcla**: `ColorBlendCtrl` (mezcla de colores), `ColorGuideCtrl`.

## 5. Materiales (catálogo + PBR)

- **Gestión**: `Material` + `MaterialManager` + `MaterialList` + `MaterialEnumerator` + `MaterialChildList`.
- **Catálogo/descarga**: `CatalogMaterial` + `CatalogMaterialDBItem` + `DownloadToolVariantManager` (materiales descargables).
- **Archivo**: `FileMaterial` + `FileMaterialUtility`.
- **3D**: `3DDPBRMaterialParam` (PBR) + `3DDPhongMaterialParam` (Phong) → materiales físicos para 3D.
- **Procesado**: `MaterialJobInfo`/`MaterialJobProgressInfo*` → trabajos de material en segundo plano.

## 6. 3D (subsistema completo)

- **Escena**: cámaras (`3DCameraInfo`, nodos, tracks), luces (`3DDLightsInfo`), niebla (`3DDFogInfo`), viewport (`3DDViewport`).
- **Personajes/maniquíes**: `3DCharacterInfo`, `3DDessindollConfig/Info` (maniquí), `3DCharacterLayerObjectUtility`.
- **Geometría**: `3DDMeshDataT`, `3DDVertexData`, `3DDDrawElem`, `3DIIndexBuffer`/`3DIVertexBuffer`/`3DIRenderBuffer`/`3DIFrameBuffer`.
- **Material/iluminación**: PBR/Phong (ver §5), `3DDFoilStamping` (estampado).
- **Física**: `3DIPhysicsSimulationManager` (simulación física).
- **Render**: `3DCOpenGL*` (OpenGL) + shaders (`3DIOpenGLShader`, `3DCOpenGLShaderManager`).

## 7. IA (red neuronal AILIA)

- `AILIAEnvironment` + `AILIANetwork` → framework de inferencia **AILIA**.
- `AiDisturbanceImageGenerator` + `AiDisturbanceLayerFactory` + `Interfaz::AiDisturbanceImageGenerator` → generación de imagen asistida por IA.
- `TimeLapseAiDisturbanceFilter` → filtro IA en time-lapse.

## 8. Animación

- **Celdas**: `Animation*` (cel, onion skin: `AnimationOnionSkinSettingDialogBox`, presets).
- **Timeline**: `TimeLine*` (31 clases) + `TimeLapse*`.
- **Fotogramas**: `PW*Frame*` (28 clases).

## 9. Procesamiento por lotes y publicación

- **Lotes**: `BatchManager` + `BatchPlay` + `BatchSource`.
- **Publicación**: `Interfaz::BookBinding*` (encuadernación), export OPF/eBook, **subida a Kindle KDP** (`BookBindingKindleUploadKDPDialogView`) → flujo de cómic a libro electrónico.

## 10. Capa UI (Interfaz, ~972 clases)

La UI sigue el mismo patrón MVC (`UR*Controller` + `UR*View` + `UR*DialogBox`), con diálogos específicos por funcionalidad:
- Filtros con **preview**: `BinarizationFilterPreviewExecuteFilter`, `BrightnessAndContrastFilterDialogBox`.
- Pincel: `BrushEffectorController/Dialog/View`, `BrushPatternView`, `BrushPresetPopupView`.
- Acciones/atajos: `ActionController`, `ActionSetListView`.
- Alineación/distribución: `AlignDistribute*`.

---

## Conclusión: qué la hace "potente"

1. **Filtros extensibles** (48 + plugins) con pipeline por pasadas.
2. **Tipografía CJK completa** (vertical, ruby) — el diferencial para manga.
3. **Gestión de color real** (CMYK + perfiles) + **paletas/pickers** sofisticados.
4. **Materiales** descargables + **PBR**.
5. **3D integrado** (maniquíes, física, PBR) para referencia de dibujo.
6. **IA** (AILIA) para generación/asistencia.
7. **Flujo completo cómic→libro** (lotes + encuadernación + Kindle).

Y sobre la base ya analizada: **MVC + Command + Element-tree + GPU batching + hilos + serialización chunk/cell tolerante a versiones**.
