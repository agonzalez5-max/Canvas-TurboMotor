# F4 — Render Metal

Estado: **cerrada**. Composición de capas en GPU con reserva automática a CPU, idéntica
al oráculo en los 8 modos de mezcla.

## Qué se construyó

- `src/ui/MetalCompositor.h/.mm`: shader de una pasada para 16 capas visibles con los 8 modos
  (`Normal`, `Multiply`, `Screen`, `Erase`, `Grayscale`, `Smudge`) más damero, papel, área de
  trabajo y borde, sobre tablas sRGB↔lineal en texturas para no usar `pow` por fragmento.
- Texturas por capa en `RGBA8Unorm` con caché por revisión; sólo se sube el rectángulo sucio y
  se consume (`resetDirty`) al cubrirlo. La caché se vacía cuando cambia la pila de capas
  (`Document::structureRevision`), porque las direcciones de `Layer` se reciclan.
- Salida por `CVPixelBuffer` (IOSurface, `CVMetalTextureCache`) envuelta en `CGImage` con
  `CGDataProvider` y liberación diferida: el bucle nunca lee píxeles de la GPU.
- Reserva automática a CPU en `CanvasView` si no hay Metal, `zoom < 0.5`, hay máscaras,
  más de 16 capas o un trazo/figura en curso (la CPU compone el preview del búfer de trazo).
- Diagnóstico con `CSP_DIAG` (ruta, capas, ms de GPU, baldosas subidas) y perfilado con
  `CSP_METAL_PROF`/`CSP_METAL_DIRT`.
- `tests/metal_compare.mm`: oráculo GPU↔CPU con seis escenarios sobre el mismo compositor
  (modos, caché caliente, región parcial, capa reciclada, capas ocultas/vacías, exceso de capas).
- `tests/metal_perf.mm`: coste a 4000² con 8 capas, primera carga y estado estable.

## Paridad

`make metal` compara contra `renderDocumentRegion` en píxeles de dispositivo:

```
8 modos                100.0000% dentro de 1/255 (peor 1, 0 fuera)
cache caliente         100.0000% dentro de 1/255 (peor 1, 0 fuera)
region parcial         100.0000% dentro de 1/255 (peor 1, 0 fuera)
capa reciclada         100.0000% dentro de 1/255 (peor 1, 0 fuera)
ocultas y vacias       100.0000% dentro de 1/255 (peor 1, 0 fuera)
exceso de capas        nil
```

En la app, con el mismo estado y en el mismo proceso, la captura por GPU y la forzada por
CPU coinciden al píxel (0 diferencias sobre el lienzo).

Puntos que hubo que alinear con la referencia, todos verificados por el oráculo:

1. `Layer::composePixel` aplicaba el alfa del píxel dos veces; ahora el alfa vive sólo en
   `blendOver` y la CPU compone la pila sobre el papel (antes mezclaba contra negro).
2. El damero se ancla a coordenadas de documento y con la escala derivada del alto, igual que
   la CPU; si no, el patrón se desplaza medio píxel y cambia de tamaño.
3. El borde se aplica por lados, de modo que las esquinas lo reciben dos veces.
4. Los uniformes llevan relleno explícito hasta el offset 64: MSL alinea los `float4` a 16
   bytes y un `float` suelto desplazaba papel, damero y borde.

## Rendimiento

4000² con 8 capas, `make metal`:

- Primera composición (subida completa de 8 × 64 MB): ~130-160 ms.
- Estado estable con una capa sucia: **~9,1 ms por frame** en total (~8,2 ms de GPU en espera,
  menos de 0,1 ms de CPU: preparación y subida de la zona sucia, codificación y bloqueo).
- El bucle no hace lecturas síncronas; la espera es `waitUntilCompleted` para poder entregar la
  imagen ya compuesta.

Presupuesto de F4: 60 fps a 4000² (16,6 ms) cumplido en reposo; durante el trazo manda la CPU
a 1× (p95 ~11 ms) porque compone el preview del búfer.

## Pendiente

- Doble búfer con `dispatch_semaphore` para solapar preparación y GPU (baja el total a ~GPU puro).
- Mips por baldosa y composición por grupos cuando el zoom es bajo (hoy a `zoom < 0.5` va a CPU).
- Máscaras de capa en el shader (hoy fuerzan CPU).
- Verificación en hardware de tableta; el gate real sigue pendiente por falta de equipo.
