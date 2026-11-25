# F3 — Motor de pincel

Estado: **en curso** · 2026-11-25 · Presupuesto de gate en [`PLAN.md`](../../PLAN.md)

Hecho: `Curve` con evaluación por tramos, `TipShape` (circular, cuadrada, tiza, rociado) con ruido
determinista, velocidad→tamaño y →espaciado, dispersión y ángulo por semilla, biblioteca de presets
en el núcleo y selector en el inspector. El borrador usa `Blend::Erase` y se verifica en la demo.
Pendiente: aerógrafo por tiempo, acuarela de doble búfer, dedo, editor de curvas, atlas con texturas
y banco comparativo.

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

- Trazo de 10 s sin “rosarios” a 800 % con espaciado mínimo.
- Curvas monótonas sin saltos: prueba de evaluación y de escala.
- 500 estampas por trazo sin pérdida de frames y p95 ≤ 12 ms.
- Revisión visual a ciegas contra el banco de referencia.
- Ninguna punta deja bordes duros no deseados ni cobertura > 255 en cruces.
