# 0005 — IDA como fuente primaria, Ghidra como contraste

Estado: aceptada con salvedad · 2026-11-25

## Contexto
Hay Ghidra 12.2 instalada y el IDB de IDA está abierto con Hex-Rays. La instalación de Ghidra para
macOS arm64 **no trae el descompilador nativo compilado**: al importar un Mach-O arm64 responde
`os/mac_arm_64/decompile does not exist`. Sin ese componente solo se puede desensamblar y ver tipos.

## Decisión
IDA es la fuente primaria y, hoy, el único descompilador utilizable. Ghidra se usará para estructura,
xrefs y contraste **después** de compilar su componente nativo (`support/buildNativeComponents.sh`,
requiere toolchain y tiempo). Ningún hallazgo estructural se fija sin contraste cuando sea posible.

## Consecuencias
- `tools/ghidra_diff.sh` comprueba el componente y avisa si falta.
- El contraste con Ghidra se pospone; no bloquea F2.
- El material sigue siendo referencia; el código es propio.
