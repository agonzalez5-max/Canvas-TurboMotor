# Presupuesto y calendario

Estimación para **un desarrollador senior** a jornada completa, con los criterios de `PLAN.md`.
Un equipo de tres (motor, UI, IO/QA) reduce el calendario a ~8 semanas a costa de más coordinación.

> Decisión vigente (ADR 0001): se ejecuta **v1 completa del canvas**. El MVP de 6 semanas se mantiene
> como entrega intermedia, no como sustituto.

## 1. Esfuerzo por fase

| Fase | Días | Acumulado | Confianza |
|---|---:|---:|---|
| F0 Fundaciones | 2 | 2 | alta |
| F1 Shell y captura | 5 | 7 | media |
| F2 Documento, capas, undo | 8 | 15 | media |
| F3 Motor de pincel | 10 | 25 | media |
| F4 Render Metal | 12 | 37 | media-baja |
| F5 UI de producto | 15 | 52 | media |
| F6 Persistencia e interoperabilidad | 15 | 67 | baja (`.clip`) |
| F7 Calidad y rendimiento | 8 | 75 | media |
| F8 Distribución | 5 | 80 | alta |
| **Contingencia 20 %** | 16 | **96** | — |

96 días ≈ **19 semanas** para v1. El MVP es un subconjunto y no requiere las fases completas.

## 2. MVP en 6 semanas

| Semana | Contenido | Gate |
|---|---|---|
| 1 | F0 + F1 (shell, tableta, baldosas, HUD) | latencia p95 ≤ 16 ms |
| 2–3 | F2 reducido: 8 capas, 6 modos, undo por región, guardar propio | 4000² sin artefactos; undo ≤ 80 ms |
| 4–5 | F3 reducido: 3 motores, presión/inclinación, estabilizador | revisión visual y 500 estampas/trazo |
| 6 | F7 reducido + F8: pruebas, `.app` firmada, DMG ad-hoc | instalación limpia en 2 Macs |

MVP ≈ 30 días; se publica como beta.

## 3. Hitos y evidencia

| Hito | Fecha objetivo | Evidencia |
|---|---|---|
| G1 captura | fin semana 1 | vídeo de trazo con tableta + HUD de latencia |
| G2 documento | fin semana 3 | documento de 4000² con 8 capas y undo grabado |
| G3 pincel | fin semana 5 | comparativa a ciegas contra el banco de referencia |
| G4 beta | fin semana 6 | DMG instalado en Mac Intel y Apple Silicon |
| G5 release | semana 19 | notarización aceptada, suite verde, informes de rendimiento |

## 4. Reparto si hay equipo

- **Motor**: F1–F4, F7 (núcleo, GPU, rendimiento).
- **UI**: F5 y accesibilidad; consume el contrato del motor desde F2.
- **IO/QA**: corpus, F6, fuzz, distribución.

## 5. Costes externos

| Concepto | Coste |
|---|---|
| Apple Developer Program | 99 USD/año |
| Mac de pruebas Intel | equipo existente o 400–700 USD |
| Tabletas de prueba (3 marcas) | 150–500 USD |
| Repositorio y CI | 0 (local) o 20 USD/mes |

## 6. Definición de terminado (recordatorio)

Compila sin warnings · prueba que falla antes y pasa después · dentro del presupuesto · documentado ·
`make check` verde · evidencia adjunta al PR.

## 7. Qué recorta primero si hay retraso

1. Modos de mezcla exóticos (hue/saturation/color/luminosity).
2. Import `.clip` de texto y vector.
3. Rotación de vista y reglas de simetría.
4. Export TIFF.
5. i18n (solo español).

Nunca se recorta: undo, autoguardado, tableta, reserva CPU, accesibilidad básica.
