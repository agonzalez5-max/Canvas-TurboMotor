# 0001 — Alcance de v1: canvas completo

Estado: aceptada · 2026-11-25

## Contexto
El objetivo es una réplica usable del motor de canvas, no un visor. El usuario pidió v1 completa
«por lo menos del canvas».

## Decisión
v1 cubre todo el canvas: capas y grupos, 16 modos de mezcla, máscaras, selección, transformación,
filtros raster, relleno, reglas, pincel con dinámica completa, undo, autoguardado, export y GPU.
Quedan fuera 3D/anicon, IA, animación, nube y plugins.

## Consecuencias
- El plan F0–F8 se ejecuta completo; no se recorta ninguna fase del canvas.
- Se puede recortar superficie periférica (i18n, reglas avanzadas) solo si un gate peligra.
- Presupuesto de referencia: 96 días con contingencia.
