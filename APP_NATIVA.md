# App nativa (C++ + SDL2) — motor de lienzo funcional

Aplicación **ejecutable de escritorio** (ventana real), no web. Interactiva: dibujas con el ratón sobre el lienzo.

## Compilar (ya está compilado como `app_nativa`)

```bash
clang++ -std=c++17 -O2 -I/opt/homebrew/include -L/opt/homebrew/lib -lSDL2 -o app_nativa app_nativa.cpp
```

## Ejecutar

```bash
./app_nativa
```

Abre una ventana de 1280×800 con un **lienzo de 1000×700** y una paleta de 10 colores arriba.

## Controles

| Tecla / acción | Función |
|---|---|
| **Arrastrar con el ratón** | dibujar (pincel) |
| `B` / `E` / `L` / `F` | pincel / borrador / línea / relleno |
| `1`–`0` | elegir color (10 colores) |
| **Rueda del ratón** | zoom (con mipmaps/LOD: al alejar < 70% usa la versión reducida) |
| `Ctrl+Z` | deshacer |
| `C` | limpiar lienzo |
| `S` | exportar a `dibujo.png` |
| `Q` / `Esc` | salir |

## Qué implementa (mapeo a lo analizado en IDA)

- **Lienzo por baldosas de 256px** (`TiledCanvas`, tiles lazily-allocated) — `PWCanvas` + tileado.
- **Mipmaps/LOD**: al hacer zoom-out < 70% renderiza una versión reducida a la mitad.
- **Estampa con dureza** (`tipAlpha`) — `PWBrushDraw` / `PWBrushStyle`.
- **Dinámica**: presión simulada por velocidad (más rápido = trazo más fino) — `PWBrushParameterEffector` / `PWBrushVelocityMeasure`.
- **Mezcla**: normal, multiply, screen, grayscale, **erase (borrar a transparente)** — `PWBrushComposite`.
- **Herramientas**: pincel, borrador, línea, relleno (flood-fill) — `PWToolOperation`.
- **Undo por región** (límite 200) — `PWDoCommand` / `PWUndoModel`.
- **Exportación PNG** (escritor propio, sin dependencias) — `PWDataStream`.

## Verificación

- Compila **sin warnings** (clang++).
- El bucle de eventos corre **sin crash** (probado con `SDL_VIDEODRIVER=dummy`).
- El núcleo (estampa/mezcla/PNG) es el mismo verificado en `brush_engine.cpp` (PNG válido con ~59 000 píxeles dibujados).
