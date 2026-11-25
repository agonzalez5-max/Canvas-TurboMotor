# Funcionalidad y potencia — extracción completa desde IDA

> Segunda pasada profunda sobre **funcionalidad** (lo que la app puede hacer) y **potencia** (qué la hace grande).
> Fines educativos. Complementa [`ANALISIS.md`](ANALISIS.md), [`REPORT.md`](REPORT.md) y [`ARQUITECTURA.md`](ARQUITECTURA.md).

## Resumen ejecutivo

CLIP STUDIO PAINT no es solo un editor de píxeles: es una **suite de ilustración/cómic/anime** con estos subsistemas (conteo de clases reconstruido):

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
| **UI (Urza)** | **~972** | controladores, vistas, diálogos |

---

## 1. Sistema de filtros / efectos

**Desenfoques**: `PWFilterGaussBlur`/`PWGaussianBlurFilterPass` (gaussiano), `PWLateralBlurFilterPass` (movimiento), `PWRadialBlurFilterPass` (zoom), `PWLensBlurFilterPass` (profundidad de campo).

**Nitidez/realce**: `PWUnsharpMaskFilterPass` (máscara de enfoque), `PWGlowEffectFilterPass` (resplandor).

**Geométricos/artísticos**: `PWCrystalizeFilterPass` (mosaico), `PWInflateFilterPass`, `PWDropShadowFilterPass`, `PWNoiseFilterPass`, `PWFilmCameraStyleFilterPass`, `PWFlowBasedAbstractionFilterPass` (abstracción), `PWDrawingExtractionFilterPass` (extracción de línea), `PWChromaticAberrationFilterPass`.

**Color**: `PWHSVColorFilter` (matiz/sat/valor), `PWSepiaColorFilter`, `PWLookupTableColorFilter` (**LUT**), `PWThresholdFilterHandler` (umbral), `PWBinarizationFilterHandler` (binarización), `PWColorTransferFilterHandler` (transferencia de color), `PWChromaticAdaptationTransformColorFilter` (adaptación cromática).

**Pipeline**: `PWRasterFilterPass`/`PWRasterFilterPassHandler`/`PWRasterFilterRunInfo`/`PWRasterFilterRunResult` = filtros **por pasadas** sobre raster.

**Extensibilidad**: `PWExtensionFilterModule`/`PWExtensionFilterModuleManager`/`PWExtensionFilterReinforcement` → los filtros se pueden añadir **como plugins/extensiones**.

## 2. Vector + texto (CJK)

- **Dibujo vectorial**: `PWVectorDraw` (base) → `PWBrushDraw`/`PWLiquify`; `PWVectorStroke`, `PWDrawVectorFill`.
- **Motor de glifos** (`PWGlyph*`): imágenes de glifo en Mono/Gray/GrayOversampling (`PWGlyphImageMono/Gray/GrayOversampling`), generación (`PWGlyphGenerator`).
- **Composición tipográfica** (`PWGlyphPlacement*`, ~40 clases): kerning, justificación, alineación, **ajuste de palabra horizontal/vertical**, **ruby**, posicionamiento de marcas, compresión de espacios, métricas alternas. Es decir: soporte completo de **texto vertical y ruby** (típico del manga japonés).

## 3. Tonos de trama (manga)

`PWTone` + `PWToneDraw` + `PWToneRenderer` + `PWToneWorkData` + `PWToneGradationBar` → **tramas de puntos/líneas** (screen tones) con degradado.

## 4. Color (gestión completa)

- **Gestión de color**: `PWColorManagement` + `PWColorManagementModule` + `PWColorManagementInfoset` (perfiles/espacios de color).
- **CMYK**: `PWCMYKColor` + `PWColorManagement` → soporte de impresión CMYK.
- **Pickers**: `PWColorPickerCtrl` con variantes **circular/lineal × 1D/2D**, `PWColorCircleController/View`, `PWColorChartCtrl`.
- **Paletas**: `PWColorSet`, `PWColorPaletteExtraction` (extraer paleta de imagen), `PWColorReduction`/`PWColorReductionFromPalette` (reducir a paleta), `PWColorHistoryManager` (historial).
- **Mezcla**: `PWColorBlendCtrl` (mezcla de colores), `PWColorGuideCtrl`.

## 5. Materiales (catálogo + PBR)

- **Gestión**: `PWMaterial` + `PWMaterialManager` + `PWMaterialList` + `PWMaterialEnumerator` + `PWMaterialChildList`.
- **Catálogo/descarga**: `PWCatalogMaterial` + `PWCatalogMaterialDBItem` + `PWDownloadToolVariantManager` (materiales descargables).
- **Archivo**: `PWFileMaterial` + `PWFileMaterialUtility`.
- **3D**: `PW3DDPBRMaterialParam` (PBR) + `PW3DDPhongMaterialParam` (Phong) → materiales físicos para 3D.
- **Procesado**: `PWMaterialJobInfo`/`PWMaterialJobProgressInfo*` → trabajos de material en segundo plano.

## 6. 3D (subsistema completo)

- **Escena**: cámaras (`PW3DCameraInfo`, nodos, tracks), luces (`PW3DDLightsInfo`), niebla (`PW3DDFogInfo`), viewport (`PW3DDViewport`).
- **Personajes/maniquíes**: `PW3DCharacterInfo`, `PW3DDessindollConfig/Info` (maniquí), `PW3DCharacterLayerObjectUtility`.
- **Geometría**: `PW3DDMeshDataT`, `PW3DDVertexData`, `PW3DDDrawElem`, `PW3DIIndexBuffer`/`PW3DIVertexBuffer`/`PW3DIRenderBuffer`/`PW3DIFrameBuffer`.
- **Material/iluminación**: PBR/Phong (ver §5), `PW3DDFoilStamping` (estampado).
- **Física**: `PW3DIPhysicsSimulationManager` (simulación física).
- **Render**: `PW3DCOpenGL*` (OpenGL) + shaders (`PW3DIOpenGLShader`, `PW3DCOpenGLShaderManager`).

## 7. IA (red neuronal AILIA)

- `PWAILIAEnvironment` + `PWAILIANetwork` → framework de inferencia **AILIA**.
- `PWAiDisturbanceImageGenerator` + `PWAiDisturbanceLayerFactory` + `Urza::URAiDisturbanceImageGenerator` → generación de imagen asistida por IA.
- `PWTimeLapseAiDisturbanceFilter` → filtro IA en time-lapse.

## 8. Animación

- **Celdas**: `PWAnimation*` (cel, onion skin: `URAnimationOnionSkinSettingDialogBox`, presets).
- **Timeline**: `PWTimeLine*` (31 clases) + `PWTimeLapse*`.
- **Fotogramas**: `PW*Frame*` (28 clases).

## 9. Procesamiento por lotes y publicación

- **Lotes**: `PWBatchManager` + `PWBatchPlay` + `PWBatchSource`.
- **Publicación**: `Urza::URBookBinding*` (encuadernación), export OPF/eBook, **subida a Kindle KDP** (`URBookBindingKindleUploadKDPDialogView`) → flujo de cómic a libro electrónico.

## 10. Capa UI (Urza, ~972 clases)

La UI sigue el mismo patrón MVC (`UR*Controller` + `UR*View` + `UR*DialogBox`), con diálogos específicos por funcionalidad:
- Filtros con **preview**: `URBinarizationFilterPreviewExecuteFilter`, `URBrightnessAndContrastFilterDialogBox`.
- Pincel: `URBrushEffectorController/Dialog/View`, `URBrushPatternView`, `URBrushPresetPopupView`.
- Acciones/atajos: `URActionController`, `URActionSetListView`.
- Alineación/distribución: `URAlignDistribute*`.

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
