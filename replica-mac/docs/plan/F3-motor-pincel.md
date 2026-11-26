# F3 — Motor de pincel

Estado: **en curso** · 2026-11-25 · Presupuesto de gate en [`PLAN.md`](../../PLAN.md)

## Hecho hasta ahora

- `Curve` de 8 puntos con evaluación monótona y `set({...})` para presets.
- `TipShape` circular, cuadrada, tiza y rociado con ruido determinista por semilla.
- Dinámica presión→tamaño/opacidad/flujo, velocidad→tamaño/espaciado, dispersión y ángulo por
  semilla; el remate de entrada/salida sigue cubierto por pruebas.
- Modos: `Blend::Erase` real para los borradores y `Blend::Smudge` para el dedo, que arrastra el
  pigmento bajo la punta con promedio ponderado por alfa.
- Acuarela: difusión separable de la cobertura con umbral de antialias y realce de reborde; los
  presets de agua usan `buildup` para no saturar de golpe.
- Aerógrafo: `flowTime` + `flowRate` depositan con la punta quieta y `buildup` acumula cobertura.
- Biblioteca de 9 presets en el núcleo y selector en el inspector.
- Editor de curvas de presión (tamaño/opacidad/flujo) en el inspector, con restablecer y puntos
  añadibles por doble clic.
- Grano de papel: atlas tileable de 256² con tres octavas, muestreado en coordenadas de
  documento y modulado por `Brush.grain` (tiza, acuarela y lápiz).
- Histéresis del estabilizador: banda proporcional a `stabilizeHold` que frena los
  micro-movimientos sin recortar los trazos rápidos.
- Tiza, acuarela y dedo afinados: fibra sólo en el borde, difusión más corta, arrastre
  ponderado al centro, presets con menos dispersión y grano.
- Editor de curvas rediseñado: rejilla con ejes y diagonal 1:1, curva suave, burbuja de
  porcentaje, añadir con doble clic y quitar con ⌥ clic.
- Textura de papel importada (PNG/JPEG/TIFF): remuestreo a 256², realce de contraste,
  ruta recordada en preferencias, botones Cargar/Quitar y deslizador de grano.
- Presets propios: serialización estable, límite de 64, guardado en
  `~/Library/Application Support/ReplicaCSP/pinceles.txt`, botones Guardar/Eliminar y marca ★.
- Banco comparativo `make bench` (rejilla PPM→PNG con un trazo por preset y presión variable).

## Pendiente

- Texturas importadas por el usuario sobre el atlas (hoy el grano es procedural).
- Remate independiente del tamaño y control de presión por curva en el banco.
- Banco de referencia real y revisión visual a ciegas del gate G3.
- Renombrar y reordenar presets propios; exportarlos dentro de un `.crea` o `.pinceles`.
- Recordar la textura importada por preset en vez de una sola global.

## Motivo

F1.5 dejó un motor correcto pero de una sola punta radial y dinámica lineal. F3 lo convierte en un
motor expresivo con puntas, curvas, estabilizador afinado y motores especializados, manteniendo la
acumulación por trazo y el undo por baldosa.

## Alcance

1. Puntas: circular, plana, cuadrada, tiza, rociado y acuarela; atlas procedural determinista y
   rotación por dab.
2. Dinámica por curvas: presión→tamaño/opacidad/flujo, velocidad→tamaño/espaciado,
   inclinación→redondez/ángulo, azar→dispersión y ángulo.
3. Estabilizador con histéresis y remate de entrada/salida afinable.
4. Motores: pincel, lápiz, aerógrafo, borrador duro/suave, acuarela de doble búfer, rociado, dedo.
5. Presets guardables y banco comparativo.

## Portabilidad (decidido con el alcance de plataformas)

- Nada de Cocoa/Win32 en `src/core`; ya se cumple.
- El motor no conoce el backend: escribe cobertura y el render decide Metal/D3D12/Vulkan/GLES.
- Sin estado global: toda variación usa semilla por trazo.
- Presupuesto móvil: las puntas viven en memoria compacta (≤ 1 MB en el atlas activo) y el motor
  acepta documentos reducidos sin cambiar API.
- La API pública será una capa C estable para FFI (Dart/Flutter y shells nativos).

## Gate G3

- Trazo de 10 s sin “rosarios” a 800 % con espaciado mínimo. **Medido**: `make gate` deja el
  trazo de 600 muestras en `build/gate_stroke.png`; el borde sólo muestra escalones de píxel,
  sin huecos entre estampas.
- Curvas monótonas sin saltos: prueba de evaluación y de escala. **Hecho** en `tests/core_test.cpp`.
- 500 estampas por trazo sin pérdida de frames y p95 ≤ 12 ms. **Medido**: 90,6 ms totales
  (0,18 ms por estampa) y p95 de 8,6 ms en la autoprueba.
- Revisión visual a ciegas contra el banco de referencia. **Pendiente del usuario**.
- Ninguna punta deja bordes duros no deseados ni cobertura > 255 en cruces. **Hecho**: la
  cobertura satura a 255 y las puntas suaves se difuminan por antialias.
