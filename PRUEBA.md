# Paquete ejecutable de prueba — motor de pincel (clean-room)

Prototipo **educativo** en C++17 que implementa y **prueba** los conceptos extraídos de CLIP STUDIO PAINT (sin usar su binario; código propio). Sin dependencias externas: escribe un PNG con deflate "stored".

## Compilar y ejecutar

```bash
clang++ -std=c++17 -O2 -o brush_engine brush_engine.cpp
./brush_engine
```

Salida esperada:
```
trazo 1 (normal, dinámica presión): 74 estampas
trazo 2 (multiply): 60 estampas
trazo 3 (grayscale): 74 estampas
undo del trazo 2: ok (pasos restantes: 2)
lienzo: 800x600, baldosas usadas: 6 (tamaño 256px)
salida: test.png
```

Genera `test.png` (800×600 RGBA) con los 3 trazos dibujados.

## Qué prueba (mapeo a lo analizado)

| Concepto implementado | Clase de CLIP STUDIO analizada |
|---|---|
| Lienzo por **baldosas** de 256px | `PWCanvas` + tileado |
| Baldosa (buffer RGBA) | `PWBrushOffscreenSet` |
| Pincel con **dureza** (núcleo duro + caída suave) | `PWBrushStyle` |
| **Estampa** ("dab") de la punta | `PWBrushDraw` |
| **Trazo**: interpolación + espaciado adaptativo (acumula distancia) | `PWBrushPlot` / `PWBrushToolStroke` |
| **Dinámica**: presión → tamaño/opacidad, velocidad → espaciado | `PWBrushParameterEffector` / `PWBrushVelocityMeasure` |
| **Modos de mezcla**: normal, multiply, grayscale | `PWBrushComposite` / `PWCompositeGray` |
| **Undo** por comando + región (límite 200) | `PWDoCommand` / `PWUndoModel` |

## Cómo se verifica

1. **Consola**: cuenta de estampas por trazo y el resultado del undo.
2. **`test.png`**: visualmente, tres trazos (azul normal con grosor variable, rojo "multiply" que oscurece al cruzar, y una espiral "grayscale"). El undo del trazo 2 se refleja en que el rojo ya no está en la imagen final.

## Extensión sugerida (próximos pasos)

- Añadir **presión real** (tableta) y **tilt**.
- Añadir más **modos de mezcla** (screen, overlay) y **acuarela** (doble buffer).
- **Mipmaps/LOD** por baldosa y **rasterizado GPU**.
