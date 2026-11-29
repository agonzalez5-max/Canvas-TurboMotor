# Índice maestro — Estudio del motor de lienzo

> El motor de pintura de una aplicación de ilustración (1.5), por subsistemas: documento, capas,
> composición, pincel, trazo, render, herramientas, filtros, color, 3D, texto, materiales. Se lee en el
> orden de la tabla, de dentro hacia fuera.
>
> **368 380 funciones** · 54 745 cadenas · 2 084 clases · 2 543 clases con métodos virtuales.

## Resultado en una línea

Se reconstruyó la arquitectura completa del motor de dibujo/cómic: **documento `.ctm` → árbol de capas → composición → pincel (punta + dinámica + efectos) → captura de trazo → render GPU paralelo → herramientas**, más los subsistemas de filtros, color, 3D, texto CJK, tonos de trama, materiales, IA, animación, batch y UI.

---

## 📚 Documentos (orden recomendado de lectura)

| Documento | Contenido |
|---|---|
| **[REPORT.md](REPORT.md)** | Núcleo del motor de dibujo: `BrushDraw` + punta + offscreen, pipeline de trazo, canvas y render GL. |
| **[ARQUITECTURA.md](ARQUITECTURA.md)** | Diagrama de arquitectura **de inicio a fin** (Mermaid + clases). |
| **[arquitectura.svg](arquitectura.svg)** | Diagrama **SVG autocontenido** (abre en cualquier navegador). |
| **[ANALISIS.md](ANALISIS.md)** | Motor de lienzo + **barra de herramientas** + inventario de funcionalidad + hoja de ruta. |
| **[PLAN_POTENCIAR.md](PLAN_POTENCIAR.md)** | **16 mejoras** con algoritmos y orden de ejecución (para llevarlo al siguiente nivel). |
| **[FUNCIONALIDAD.md](FUNCIONALIDAD.md)** | Inventario funcional por subsistema (filtros, color, 3D, texto, IA, materiales…). |
| **[PROFUNDIZACION.md](PROFUNDIZACION.md)** | **Profundización** de los 10 subsistemas (jerarquías, layouts, algoritmos). |
| **[INTERFACES.md](INTERFACES.md)** | Las tres **interfaces**: UI (ventana/vista/attachment), plugin de filtro, red AILIA. |

## 🗺️ Arquitectura (resumen)

```
Documento .ctm (Serializacion C chunks) ⇄ DataStream/DocumentOpenDB
  └── árbol Element → capas (Layer/LayerComp) + canvas (Canvas/items)
        └── LayerRender (composición por capas, modos Composite*)
Pincel (BrushDraw + BrushStyle/punta + BrushParameterEffector×15
        + efectos: dureza/desenfoque/acuarela/spray/patrón)
Captura (BrushTrackingTool/BrushToolStroke/BrushTrackingCollect/BrushVelocityMeasure)
Render (3DCOpenGLRenderer/RenderingManager/BufferManager + BrushDrawUnit en hilos)
Herramientas (ToolOperation/ToolFactory/ToolManager/ToolVariant)
UI (Window/View/Attachment + capa MVC en `Interfaz`)
```

**Patrones**: MVC + Command (undo) + Element-tree + Factory + GPU batching + hilos + serialización chunk/cell tolerante a versiones.

## 🎯 Hallazgos clave

1. **El pincel es vectorial**: `BrushDraw` hereda de `VectorDraw`.
2. **Render paralelo**: `BrushDrawUnit` se rasteriza en hilos `boost::thread`.
3. **La punta tiene ~15 efectores** (`BrushParameterEffector`) — uno por parámetro (presión/velocidad → valor).
4. **Acuarela = simulación de doble buffer** (agua + pigmento).
5. **Gestión de color sí existe** (LUT + CMYK), no falta.
6. **Interoperabilidad**: importa pinceles **ABR de Photoshop** (`ImportAbr`).
7. **IA** vía framework **AILIA** (generación de imagen).
8. **Filtros extensibles por plugins** (Initialize/Run/Terminate).

---

## 🧩 Qué hay aquí

### Extractos — `extractos/` (95) y `extractos_crudos/` (135)

Funciones una a una, legibles (con `this->campo` y nombres descriptivos): pincel, captura, canvas,
capas, filtros, color, 3D y serialización. Un extracto **no compila**: es lectura, y los nombres se
quedan tal como están (`3DCOpenGLRenderer` empieza por dígito y así sigue).

### Estructuras — `*_types.h`

Definiciones C de las clases, con tamaño y offsets:
`brush_types.h` · `brush_pipeline.h` · `canvas_types.h` · `base_types.h` · `layer_types.h` ·
`filter_types.h` · `color_types.h` · `d3_types.h` · `ser_types.h` · `area*.h` · `BrushDraw.h`.

### Tablas del volcado

| Archivo | Contenido |
|---|---|
| `nombres.tsv` / `nombres_legibles.tsv` | 128 341 símbolos (crudos y legibles) |
| `cadenas.txt` | 54 745 cadenas |
| `tipos.tsv` | jerarquía de 2 543 clases y sus métodos |
| `funciones_virtuales.tsv` | tabla clase → tabla virtual |
| `clases.txt` | 2 084 clases |

### Prototipos

| Archivo | Qué es |
|---|---|
| `app_nativa.cpp` | ventana SDL2: lienzo, pincel con dinámica, capas, undo, exportación PNG |
| `app_nativa.py` | la misma aplicación en Tkinter |
| `aplicacion/index.html` | versión en el navegador |

### Scripts

| Script | Uso |
|---|---|
| `entorno.py` | reúne los módulos del analizador que usan los cuatro scripts de volcado |
| `puente.py` | cliente del servicio local (handshake + `tools/call`) |
| `aplicar_tipos.py` | declara structs, tipa, renombra y vuelve a extraer |
| `extraer_lote.py` | extrae una lista de direcciones |
| `analizar_clases.py` | recorre jerarquías y tablas virtuales de todas las clases |
| `volcar_nombres.py` / `volcar_cadenas.py` | vuelca nombres y cadenas |

---

## 🔁 Cómo continuar / reproducir

1. **Conectar**: levanta el servicio en `127.0.0.1:13337` y comprueba que responde con
   `python3 puente.py tools/call '{"name":"server_health","arguments":{}}'`.
2. **Añadir una clase nueva**: `aplicar_tipos.py <header.h> <elementos.tsv>` con el formato
   `addr<TAB>signature<TAB>name`.
3. **Extraer algo**: `python3 extraer_lote.py <archivo.txt>` (líneas `label<TAB>addr`).
4. Lo que tipes o renombres queda en la base; guárdala para conservarlo.

## ⚠️ Nota

Material educativo. Los extractos y los nombres de clase pertenecen al autor de la aplicación de la
que salen.
