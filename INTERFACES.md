# Interfaces: UI, plugin de filtro y red AILIA

> Ingeniería inversa educativa (vía MCP de IDA Pro) de CLIP STUDIO PAINT (Planeswalker).
> Interfaz = las **vfuncs** que definen un contrato entre componentes.

---

## 1. Interfaz de usuario (framework de ventanas/vistas)

### Modelo de 3 piezas: Ventana · Vista · Attachment

| Clase | vfuncs | Rol |
|---|---|---|
| `PWWindow` | **8** | la **ventana** (contenedor raíz) |
| `PWView` | **119** | el **widget/vista** (base de todo lo visible) |
| `PWAttachment` | **3** | base "attachment" (cómo se acopla una vista) |
| `PWViewAttachment` | 4 | acopla una **vista** a una ventana |
| `PWWindowAttachment` | 4 | acopla una **ventana** |
| `PWViewArrangeAttachment` | 4 | acoplamiento **arreglado** (layout) |
| `PWSeparator` | 119 (→ PWView) | separador |

### Estructura de las piezas

- **`PWWindow`** (~cientos de B): vptr + `shared_ptr` de contexto (+8) + dimensiones (+40/+44) + sub-objetos (vistas/acoplamientos). Sus 8 vfuncs definen el ciclo de la ventana (destrucción, attach/detach, layout, dibujo, eventos).
- **`PWView`** (→ ya analizada): base de **todas** las vistas (canvas, toolbar, botones, paneles). Sus 119 vfuncs = el contrato completo de un widget (dibujo, hit-test, eventos de ratón/teclado, layout, focus, etc.).
- **`PWAttachment`** (~40 B): `shared_ptr` de contexto + 2 punteros; 3 vfuncs = contrato de acoplamiento.
- **`PWViewAttachment`** (56 B = `operator new(0x38)`): hereda `PWAttachment`, guarda la referencia a la vista (`sub_1021D30BC`).

### Patrón MVC en la capa Urza (~972 clases)

```
UR*Model      (datos de UI, p. ej. URToolBarModel, URColorSelectionModel)
UR*Controller (lógica; PWControllerT<Model, BaseController>)
UR*View       (presentación; hereda PWView)
UR*DialogBox  (diálogos modales)
```

Cada panel/diálogo sigue el mismo trío: un **modelo** (`UR*Model`), un **controlador** (`UR*Controller` que hereda `PWControllerT<T,...>`) y una **vista** (`UR*View`/`UR*DialogBox` que hereda `PWView`). La vista se acopla a la ventana mediante un **`PWViewAttachment`**.

---

## 2. Interfaz del plugin de filtros

### Ciclo de vida en 3 etapas (puras virtuales)

El plugin implementa tres contratos (hosts), cada uno con **vfuncs puras** (= `__cxa_pure_virtual`, `0x10007aa60`) que el plugin debe sobrescribir:

| Host | vfuncs | Etapa |
|---|---|---|
| `SExtensionFilterModuleFilterInitializeHost` | 1 (pura) | **Initialize** |
| `SExtensionFilterModuleFilterRunHost` | 3 (1 pura + 2 callbacks) | **Run** |
| `SExtensionFilterModuleFilterTerminateHost` | 1 (pura) | **Terminate** |

### Los callbacks del Run

Las 2 vfuncs no-puras de `RunHost` son envoltorios `boost::function` que invocan métodos de `PWExtensionFilterModule`:
```
boost::_mfi::mf<void (Planeswalker::PWExtensionFilterModule::*)(void), ...>
```
→ el **run** del plugin se dispara como un callback `boost::function` que llama a un método del módulo.

### Módulo y gestor

- **`PWExtensionFilterModule`** (~224 B): el **módulo** (plugin) — `shared_ptr` de contexto (+8), dos sub-objetos (+24/+80), **versión** (`WORD` en +72/+128), y carga/init vía `sub_102A68A20` → `sub_102A53638`.
- **`PWExtensionFilterModuleManager`** (40 B = `operator new(0x28)`): el **gestor**; guarda un **singleton global** (`qword_104D70CE0`) con una lista de módulos.

### Resumen del contrato

```
carga:  PWExtensionFilterModuleManager (singleton) → crea PWExtensionFilterModule
ciclo:  Initialize()  →  Run() (callback boost::function)  →  Terminate()
        (puras virtuales implementadas por el plugin)
```

Es un **sistema de plugins** estándar: el host define la interfaz (puras virtuales) y el plugin la implementa; el gestor mantiene el ciclo de vida.

---

## 3. Red AILIA (inferencia de IA)

### `PWAILIANetwork` — 8 vfuncs = envoltorio de la API AILIA

| vfunc | Dirección | Interfaz AILIA equivalente |
|---|---|---|
| 0 | `0x102023b64` | **destructor** (libera el contexto +8) |
| 1 | `0x102023b94` | **deleting destructor** |
| 2 | `0x102023bc4` | **GetInputCount** — `(end-begin)>>2` sobre lista de inputs |
| 3 | `0x102023c00` | **GetInputBlob(index, out)** — con bounds-check y `BlobShape` |
| 4 | `0x102023d2c` | **GetOutputCount** — `(end-begin)>>2` sobre lista de outputs |
| 5 | `0x102023d68` | **GetOutputBlob(index, out)** — con bounds-check |
| 6 | `0x102023e1c` | **gestión de blobs** (SetInput/GetBlobData) |
| 7 | `0x102023f4c` | **Run/Compute** — llama a la inferencia (`sub_1009849A4`) |

### Estructura

- `PWAILIANetwork` guarda un **contexto de red de 112 B** (`operator new(0x70)` en el ctor, +8).
- Ese contexto contiene las **listas de blobs de entrada/salida**:
  - inputs: `*(ctx+8)` / `*(ctx+16)` (begin/end).
  - outputs: `*(ctx+32)` / `*(ctx+40)`.
  - `*(ctx+56)` = estado (DWORD); `*(ctx+64)` = sub-objeto.
- `GetInputCount`/`GetOutputCount` calculan `(end - begin) >> 2` → el número de blobs (array de elementos de 4 B).

### Mapeo a la API C de AILIA

Los vfuncs corresponden 1:1 a la API pública de **AILIA** (framework de inferencia de redes neuronales):
```
ailiaNetworkGetInputBlobCount   → GetInputCount (v2)
ailiaNetworkGetInputBlob        → GetInputBlob  (v3)
ailiaNetworkGetOutputBlobCount  → GetOutputCount (v4)
ailiaNetworkGetOutputBlob       → GetOutputBlob  (v5)
ailiaNetworkPredict/Compute     → Run/Compute   (v7)
```

Es decir, `PWAILIANetwork` es un **wrapper C++ fino** sobre la API C de AILIA, y `PWAiDisturbanceImageGenerator`/`PWTimeLapseAiDisturbanceFilter` lo usan para ejecutar modelos de generación de imagen.

---

## Resumen

| Interfaz | Mecanismo | Contrato |
|---|---|---|
| **UI** | Ventana/Vista/Attachment | `PWView` (119 vfuncs) = widget; `PWAttachment` (3 vfuncs) = acoplamiento; MVC en Urza |
| **Plugin de filtro** | clases puras virtuales | `Initialize`/`Run`/`Terminate` + callback `boost::function`; gestor singleton |
| **AILIA** | vfuncs 1:1 con la API C | `GetInput/OutputCount/Blob` + `Run/Compute`; contexto de red de 112 B |
