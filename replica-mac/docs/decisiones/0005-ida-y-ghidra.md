# 0005 — IDA como fuente primaria, Ghidra como contraste

Estado: aceptada · 2026-11-25

## Contexto
Hay Ghidra 12.2 instalada y el IDB de IDA está abierto con Hex-Rays. Ambos son admisibles porque se
trata de una réplica y el pseudocódigo solo se usa como referencia.

## Decisión
IDA sigue siendo la fuente principal (tipos, renombres, xrefs, RTTI). Ghidra se usa en modo headless
para contrastar funciones donde Hex-Rays produce variables sin tipo o símbolos mal atribuidos.

## Consecuencias
- Se añade `tools/ghidra_diff.sh` para volcar una función concreta y comparar.
- Ningún hallazgo se da por bueno sin contraste cuando afecta a estructura de datos.
- El material sigue siendo referencia; el código es propio.
