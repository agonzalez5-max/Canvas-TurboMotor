# Réplica ejecutable macOS — ingeniería inversa de CLIP STUDIO PAINT

Proyecto **clean-room**: el pseudocódigo de IDA se usa como referencia; el código es propio.
Este directorio contiene la auditoría del material ya existente, el plan por fases y el
**esqueleto nativo ejecutable (M0)** que sirve de base.

## Estado

| Elemento | Estado |
|---|---|
| Auditoría del material previo | hecha — [`AUDITORIA.md`](AUDITORIA.md) |
| Plan por fases con criterios de aceptación | hecho — [`PLAN.md`](PLAN.md) |
| Arquitectura técnica y de build | hecha — [`ARQUITECTURA.md`](ARQUITECTURA.md) |
| Presupuesto / calendario | hecho — [`PRESUPUESTO.md`](PRESUPUESTO.md) |
| Decisiones cerradas (ADR) | [`docs/decisiones/`](docs/decisiones) |
| F0 fundaciones (git, build, corpus, etapa) | hecha |
| F1 captura y lienzo de 8000² con HUD | en curso — pendiente la tableta física |
| F1.5 lienzo, herramientas y motor | **hecha** — gate G1.5 cumplido (p95 4,7 ms) |
| F2 documento, capas y `.crea` | **hecha** — gate G2 cumplido (oráculo de mezcla queda para F6) |
| F3 motor de pincel | **cerrada** — curvas, puntas, aerógrafo, acuarela, dedo, presets y banco |
| F4 render GPU | **cerrada** — shader de mezcla, caché por capa, oráculo y reserva CPU |
| F5 superficie de producto | **en curso** — selección, transformación, filtros, reglas, color con muestras, barra configurable, capas por arrastre, foco completo e i18n; falta la tarea guiada cronometrada y el repaso con VoiceOver |

## Compilar y ejecutar

```bash
cd replica-mac
tools/bootstrap.sh   # comprueba entorno
make                 # → build/ReplicaCSP.app (arm64, firma ad-hoc)
make run             # abre la app
make check           # pruebas del núcleo, oráculo GPU, coste GPU y smoke de arranque
make metal           # sólo el oráculo GPU↔CPU y la medición de composición
make perf            # presupuesto de estampado y undo
make selftest        # trazo sintético a 120 Hz y métricas del HUD
```

Controles: arrastrar dibuja · `B` pincel · `N` lápiz · `E` borrador · `G` relleno · `L` línea ·
`R` rectángulo · `O` elipse · `I` cuentagotas · `H` mano · `[` `]` tamaño · `,` `.` rotar vista ·
`⌘0` ajustar · `⌘1` tamaño real · `⌥` o espacio + arrastrar mueve · rueda/pellizco = zoom ·
`⌘Z`/`⌘⇧Z` deshacer/rehacer · `Esc` cancela la forma en curso · `⇧⌘E` exportar PNG ·
`⌘S` guardar `.crea` · `⌘O` abrir.

Variables de diagnóstico: `CSP_CPU=1` fuerza la composición en CPU, `CSP_DIAG=1` muestra ruta,
capas, milisegundos de GPU y baldosas subidas, `CSP_SNAPSHOT`/`CSP_SNAPSHOT_CPU` guardan la misma
escena por GPU y por CPU para compararlas.

Motor de trazo con acumulación por trazo (opacidad uniforme, sin oscurecer en cruces), estabilizador,
presión, remate, jitter, tilt y punta elíptica. Relleno por difusión con tolerancia y borde
antialias, formas con previsualización, undo por baldosa, render HiDPI con caché y navegador.

Capas con visibilidad, opacidad, modo de mezcla y máscara; composición con alfa por píxel; guardado y
apertura en el formato propio `.crea` (v0, con CRC y escritura atómica); undo unificado de píxel y
capa; panel de capas y diálogo de tamaño de documento.

Autoguardado cada 30 s en `~/Library/Application Support/ReplicaCSP/` y recuperación al abrir.

Límites actuales: sin grupos/ajustes ni oráculo de mezcla de capas (F6). La tableta física aún
no está validada en el gate. Con muchas capas el blit de particiones encarece el fotograma.

## Documentos

1. [`AUDITORIA.md`](AUDITORIA.md) — qué hay, qué se puede reutilizar, qué falta y con qué calidad.
2. [`PLAN.md`](PLAN.md) — fases, entregables, criterios medibles, riesgos y orden de ejecución.
3. [`ARQUITECTURA.md`](ARQUITECTURA.md) — módulos, modelo de datos, Metal, formatos, build y distribución.
4. [`PRESUPUESTO.md`](PRESUPUESTO.md) — esfuerzo por fase, hitos y definición de terminado.
5. [`docs/ida/`](docs/ida) — referencias del binario por fase (capas y composición en F2).

El material de análisis original sigue en el directorio padre (`REPORT.md`, `decomp_typed/`, etc.).
