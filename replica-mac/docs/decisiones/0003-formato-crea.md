# 0003 — Formato propio `.crea`; `.clip` fuera de v1

Estado: aceptada · 2026-11-25

## Contexto
El formato `.clip` (Odyssey/ODC) no está documentado y su parser es un proyecto por sí mismo.
La app debe guardar y recuperar trabajo desde el primer día.

## Decisión
v1 usa un contenedor propio `.crea` (chunks, CRC32, versión, escritura atómica, autoguardado).
La lectura `.clip` se pospone a v2, con parser separado y corpus.

## Consecuencias
- No se bloquea ninguna fase por el formato propietario.
- Se documenta `.crea` en `docs/formato` y se prueba con fuzz.
- La interoperabilidad con CSP llega después, solo lectura y mejor esfuerzo.
