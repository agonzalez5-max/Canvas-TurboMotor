# Auditoría del material existente (`clip-studio-re/`)

Fecha: 2026-11-25 · Alcance: todo el directorio · Método: lectura, conteo, compilación y ejecución de los artefactos.

## 1. Resumen ejecutivo

Hay **mucha documentación y pseudocódigo de buena calidad**, y **tres prototipos** con distinto grado
de madurez. El trabajo de IDA es sólido en la parte de *entender* (jerarquías, campos, firmas,
pipeline). La parte de *construir* está a nivel de demostración: archivos monolíticos, sin control de
versiones, sin pruebas automatizadas, sin build reproducible y sin ninguno de los elementos que una
app de dibujo necesita para ser usable a diario (GPU, tableta, capas en el binario nativo,
persistencia de documento, empaquetado).

**Veredicto**: el material sirve como especificación de referencia, no como base de producto. El
esqueleto nuevo (`replica-mac/`) parte de cero con estructura modular y build reproducible.

## 2. Inventario

| Grupo | Archivos | Tamaño | Valor | Estado |
|---|---|---:|---|---|
| Documentación de análisis | `REPORT.md`, `ARQUITECTURA.md`, `ANALISIS.md`, `FUNCIONALIDAD.md`, `PROFUNDIZACION.md`, `INTERFACES.md`, `PLAN_POTENCIAR.md`, `REPLICACION.md`, `README.md`, `APP_NATIVA.md`, `PRUEBA.md` | ~90 KB | alto como referencia | completo, sin revisar desde su creación |
| Pseudocódigo tipado | `decomp_typed/` (95 .c) | 520 KB | alto | legible, no compilable |
| Pseudocódigo crudo | `decomp/` (135 .c) + `decomp_*.txt` | 684 KB | medio | volcados puntuales |
| Cabeceras de estructuras | 14 `*_types.h`, `PWBrushDraw.h` | ~30 KB | medio | offsets parciales, sin validar |
| Volcados de símbolos | `names.tsv`, `names_demangled.tsv`, `strings.txt`, `vtable_addr.tsv`, `rtti_report.tsv`, `pw_classes.txt` | ~36 MB | alto para consulta | crudos |
| Prototipo web | `aplicacion/index.html` | 48 KB (535 líneas) | alto: superficie funcional más amplia (capas, tilt, textura, filtros, acuarela) | funciona en navegador, no es app |
| Prototipo Python/Tkinter | `app_nativa.py` | 36 KB (771 líneas) | medio: capas, 14 modos de mezcla, selección, serializador | monolítico, lento (bucle por píxel en Python) |
| Prototipo C++/SDL2 | `app_nativa.cpp` + binario `app_nativa` | 15 KB | medio: baldosas, LOD, dinámica por velocidad | sin capas ni guardado |
| Arnés de pruebas del pincel | `brush_engine.cpp` + `test.png` | 16 KB + 1,9 MB | medio: valida estampado, mezcla y undo | genera PNG |
| Scripts IDA | `ida_mcp.py`, `apply_types.py`, `decompile_batch.py`, `analyze_classes.py`, `dump_names.py`, `dump_strings.py`, `type_*.py`, `declare_struct.py`, `parse_struct.py` | ~35 KB | alto para reproducir | dependen del IDB y del MCP en `127.0.0.1:13337` |

Total del directorio: **51 MB**, sin `.git`.

## 3. Lo que se verificó que funciona (hoy)

- `app_nativa.cpp` compila con `clang++ -std=c++17 -O2` y SDL2 (`/opt/homebrew`), y el bucle de
  eventos corre con `SDL_VIDEODRIVER=dummy` sin caerse.
- El binario `app_nativa` ya estaba compilado (57 KB, arm64).
- `brush_engine` y `test.png` existen; el arnés documenta la cuenta de estampas y el resultado del undo.
- `app_nativa.py` importa `tkinter` (disponible en el Python del sistema) y define motor, capas,
  filtros, serializador y una `App` de 470 líneas.
- El MCP de IDA responde (`server_health` correcto) y el IDB tiene Hex-Rays listo.

## 4. Lo que falta para una réplica ejecutable

| Necesidad | Estado |
|---|---|
| Control de versiones y build reproducible | **no hay** `.git`, ni `Makefile`/`CMakeLists`, ni script de empaquetado |
| Tableta: presión, inclinación, rotación, proximidad | solo presión simulada por velocidad; sin `NSEvent` de tableta |
| GPU | nada; todo es CPU y por píxel |
| Capas en el binario nativo | el C++/SDL no tiene capas; solo el prototipo web/Python |
| Persistencia de documento propio | el C++/SDL no guarda; Python guarda JSON+base64 |
| Lectura/escritura `.clip` | **no hay ningún parser**; solo nombres de clase `Odyssey/ODC` en los volcados |
| Herramientas completas (relleno, selección, transformación, texto) | el C++ solo pincel, borrador, línea y relleno |
| UI de producto (paneles, menús, atajos, preferencias, i18n) | inexistente en nativo |
| Empaquetado `.app`, firmado, notarización, DMG | inexistente |
| Pruebas automatizadas, ASan/UBSan, fuzzing | inexistente |
| Documentación de módulos y API | inexistente |

## 5. Calidad técnica observada

**A favor**

- `decomp_typed/` usa `this->campo`, nombres descriptivos y prototipos con tipos; es legible.
- Las cabeceras documentan tamaños y offsets con intención (p. ej. `PWBrushStyle` 1856 B).
- `REPORT.md` y `PROFUNDIZACION.md` separan hallazgos de interpretación.
- Los prototipos respetan el vocabulario del análisis (baldosas, estampa, dinámica), lo que facilita
  trazar cada función a una clase.

**En contra**

- El pseudocódigo **no compila**: es salida Hex-Rays con `__int64`/`char` y variables sin tipo.
- Hay **errores de atribución de símbolos**: por ejemplo en `sub_1020810E8` el decompilador rotula
  punteros a función como `Security::CodeSigning::SecStaticCode::internalRequirement`, y en `start`
  aparecen destructores de `indexstoredb_llvm::yaml` y `tpstl::default_allocator` como si fueran
  funciones distintas.
- Nombres de argumentos tomados del sitio de llamada (`a1`, `a2`), no del callee.
- El prototipo Python hace estampado con bucles por píxel: sirve para demostrar, no para 4000 px de radio.
- Los tres prototipos duplican el mismo motor con divergencias (14 modos de mezcla en Python, 5 en C++,
  12 en web) sin una fuente única.
- No hay ni un `assert`, ni un test, ni medición de rendimiento.

## 6. Clasificación

**Reutilizar tal cual**

- Toda la documentación como referencia de arquitectura y de nombres.
- `names_demangled.tsv`, `rtti_report.tsv`, `vtable_addr.tsv`: consulta para renombrar en el IDB.
- Los scripts de IDA para seguir extrayendo pseudocódigo.

**Adaptar (reescribir, no copiar)**

- `decomp_typed/` → especificación de algoritmos por módulo.
- Modelo de capas, modos de mezcla, undo y serializador del prototipo Python → diseño del núcleo C++.
- Superficie de herramientas y dinámica (tilt, textura) del prototipo web → requisitos de UI.

**Descartar como base**

- `aplicacion/index.html` y `app_nativa.py` como producto (se quedan como oráculos visuales).
- `app_nativa.cpp` como app definitiva (se conserva como banco de pruebas del motor).

## 7. Riesgos

| Riesgo | Impacto | Mitigación |
|---|---|---|
| El formato `.clip` no está documentado | alto: sin interoperabilidad | empezar con formato propio; parser `.clip` por fases con corpus de muestras |
| Complejidad real de CSP (miles de clases) | alto: parálisis por alcance | MVP acotado (ver `PLAN.md`), paridad por incrementos |
| Rendimiento de CPU | medio | Metal desde F4, presupuestos medibles |
| Licencia de assets (pinceles, papeles, iconos) | medio | regenerar iconos; cargar materiales del usuario desde su instalación |
| Falta de control de versiones | alto | `git init` en F0, ramas por fase |
| Material sin validar (offsets, tipos) | medio | validar con ejecución y `compare` contra la app real |

## 8. Conclusión

La fase de análisis está por delante de la fase de construcción. El plan siguiente prioriza
**infraestructura y núcleo** antes que superficie, y fija criterios numéricos para no confundir una
demo con un producto.
