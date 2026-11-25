# Índice maestro — Ingeniería inversa del motor de lienzo de CLIP STUDIO PAINT

> Proyecto **educativo** de ingeniería inversa sobre el binario macOS arm64 de **CLIP STUDIO PAINT 1.5** (nombre interno `Planeswalker`), guiado por el MCP de **IDA Pro** (`ida-pro-mcp` en `127.0.0.1:13337`).
>
> Binario: `CLIP STUDIO PAINT` · **368 380 funciones** · 54 745 cadenas · 2 084 clases `Planeswalker` · 2 543 clases con vtable.

## Resultado en una línea

Se reconstruyó la arquitectura completa del motor de dibujo/cómic: **documento `.clip` → árbol de capas → composición → pincel (punta + dinámica + efectos) → captura de trazo → render GPU paralelo → herramientas**, más los subsistemas de filtros, color, 3D, texto CJK, tonos de trama, materiales, IA, animación, batch y UI.

---

## 📚 Documentos (orden recomendado de lectura)

| Documento | Contenido |
|---|---|
| **[REPORT.md](REPORT.md)** | Núcleo del motor de dibujo: `PWBrushDraw` + punta + offscreen, pipeline de trazo, canvas y render GL. |
| **[ARQUITECTURA.md](ARQUITECTURA.md)** | Diagrama de arquitectura **de inicio a fin** (Mermaid + clases). |
| **[arquitectura.svg](arquitectura.svg)** | Diagrama **SVG autocontenido** (abre en cualquier navegador). |
| **[ANALISIS.md](ANALISIS.md)** | Motor de lienzo + **barra de herramientas** + inventario de funcionalidad + hoja de ruta. |
| **[PLAN_POTENCIAR.md](PLAN_POTENCIAR.md)** | **16 mejoras** con algoritmos y orden de ejecución (para llevarlo al siguiente nivel). |
| **[FUNCIONALIDAD.md](FUNCIONALIDAD.md)** | Inventario funcional por subsistema (filtros, color, 3D, texto, IA, materiales…). |
| **[PROFUNDIZACION.md](PROFUNDIZACION.md)** | **Profundización** de los 10 subsistemas (jerarquías, layouts, algoritmos). |
| **[INTERFACES.md](INTERFACES.md)** | Las tres **interfaces**: UI (ventana/vista/attachment), plugin de filtro, red AILIA. |
| **[replica-mac/](replica-mac/README.md)** | **Réplica ejecutable macOS**: auditoría del material, plan por fases, arquitectura y esqueleto nativo M0 que compila y arranca. |

## 🗺️ Arquitectura (resumen)

```
Documento .clip (Odyssey ODC chunks) ⇄ PWDataStream/PWDocumentOpenDB
  └── árbol PWElement → capas (PWLayer/PWLayerComp) + canvas (PWCanvas/items)
        └── PWLayerRender (composición por capas, modos PWComposite*)
Pincel (PWBrushDraw + PWBrushStyle/punta + PWBrushParameterEffector×15
        + efectos: dureza/desenfoque/acuarela/spray/patrón)
Captura (PWBrushTrackingTool/PWBrushToolStroke/PWBrushTrackingCollect/PWBrushVelocityMeasure)
Render (PW3DCOpenGLRenderer/RenderingManager/BufferManager + PWBrushDrawUnit en hilos)
Herramientas (PWToolOperation/PWToolFactory/PWToolManager/PWToolVariant)
UI (PWWindow/PWView/PWAttachment + capa Urza::UR* MVC)
```

**Patrones**: MVC + Command (undo) + Element-tree + Factory + GPU batching + hilos + serialización chunk/cell tolerante a versiones.

## 🎯 Hallazgos clave

1. **El pincel es vectorial**: `PWBrushDraw` hereda de `PWVectorDraw`.
2. **Render paralelo**: `PWBrushDrawUnit` se rasteriza en hilos `boost::thread`.
3. **La punta tiene ~15 efectores** (`PWBrushParameterEffector`) — uno por parámetro (presión/velocidad → valor).
4. **Acuarela = simulación de doble buffer** (agua + pigmento).
5. **Gestión de color sí existe** (LUT + CMYK), no falta.
6. **Interoperabilidad**: importa pinceles **ABR de Photoshop** (`PWImportAbr`).
7. **IA** vía framework **AILIA** (generación de imagen).
8. **Filtros extensibles por plugins** (Initialize/Run/Terminate).

---

## 🧩 Artefactos generados

### Pseudocódigo tipado — `decomp_typed/` (95 funciones)

Pseudocódigo Hex-Rays **legible** (con `this->campo` y nombres descriptivos), cubriendo pincel, captura, canvas, capas, filtros, color, 3D, serialización y más.

### Estructuras reconstruidas — `*_types.h`

Definiciones C de las clases (tamaños/offsets), declaradas en el IDB:
`brush_types.h` · `brush_pipeline.h` · `canvas_types.h` · `base_types.h` · `layer_types.h` · `filter_types.h` · `color_types.h` · `d3_types.h` · `ser_types.h` · `area*.h` · `PWBrushDraw.h`.

### Volcados crudos (base de datos local)

| Archivo | Contenido |
|---|---|
| `names.tsv` / `names_demangled.tsv` | 128 341 símbolos (crudos + demangled) |
| `strings.txt` | 54 745 cadenas |
| `rtti_report.tsv` | jerarquía RTTI + vfuncs de 2 543 clases |
| `vtable_addr.tsv` | tabla clase → vtable |
| `pw_classes.txt` | 2 084 clases de `Planeswalker` |

### Scripts reutilizables

| Script | Uso |
|---|---|
| `ida_mcp.py` | cliente MCP (handshake + `tools/call`) |
| `apply_types.py` | declara structs + set_type + rename + recompila + decompila |
| `decompile_batch.py` | descompila una lista de direcciones |
| `analyze_classes.py` | reconstruye RTTI + vtables de todas las clases |
| `dump_names.py` / `dump_strings.py` | vuelca namelist y cadenas |

---

## 🔁 Cómo continuar / reproducir

1. **Reconectar** al MCP: verifica `server_health` (puerto `13337`), luego `python3 ida_mcp.py tools/call '{"name":"server_health","arguments":{}}'`.
2. **Añadir una clase nueva**: `apply_types.py <header.h> <items.tsv>` con el formato `addr<TAB>signature<TAB>name`.
3. **Descompilar algo**: `python3 decompile_batch.py <archivo.txt>` (líneas `label<TAB>addr`).
4. Los **tipos/renombres persisten en el IDB** — guardar con `Ctrl+W`.

## ⚠️ Nota

Todo el material es para **fines educativos**. El pseudocódigo pertenece a CELSYS; no debe usarse para reproducir o redistribuir la aplicación propietaria.
