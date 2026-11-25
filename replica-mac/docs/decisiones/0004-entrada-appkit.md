# 0004 — Entrada por AppKit, muestras ricas

Estado: aceptada · 2026-11-25

## Contexto
`PWBrushTrackingCollect` guarda muestras de trazo con estado y capacidad propia (buffer de 0xE8 y
capacidad inicial 4), y `PWBrushTrackingTool` mantiene máquina de estados en +0x430…+0x43C.
La dinámica del pincel necesita presión, inclinación, rotación y tiempo, no solo posición.

## Decisión
El shell es AppKit y entrega `StrokeSample` (x, y, presión, tiltX, tiltY, rotación, tiempo, tableta).
La UI coalesce por fotograma y el motor interpola por longitud de arco.

## Consecuencias
- Se soportan tabletas reales por `NSEventSubtypeTabletPoint` sin depender de SDL.
- Ratón y trackpad usan un modelo de velocidad como respaldo, marcado como no-tableta.
- El contrato queda estable para F3 (motores) y para las pruebas de latencia.
