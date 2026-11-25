#!/bin/sh
# Contrasta una función con Ghidra headless (fuente secundaria; ver ADR 0005).
# Uso: tools/ghidra_diff.sh <dirección-hex> [binario]
set -eu

ROOT=$(cd "$(dirname "$0")/.." && pwd)
GHIDRA_HOME=${GHIDRA_HOME:-/Applications/ghidra_12.2_PUBLIC}
BIN=${2:-"/Applications/CLIP STUDIO 1.5/App/CLIP STUDIO PAINT.app/Contents/MacOS/CLIP STUDIO PAINT"}
ADDR=${1:?uso: ghidra_diff.sh <dirección-hex> [binario]}

[ -x "$GHIDRA_HOME/support/analyzeHeadless" ] || { echo "no encuentro analyzeHeadless en $GHIDRA_HOME"; exit 1; }
[ -f "$BIN" ] || { echo "no encuentro el binario: $BIN"; exit 1; }

if [ ! -d "$GHIDRA_HOME/Ghidra/Features/Decompiler/os/mac_arm_64" ]; then
  echo "AVISO: falta el descompilador nativo de Ghidra para mac_arm_64."
  echo "Compílalo con $GHIDRA_HOME/support/buildNativeComponents.sh; si no, solo habrá desensamblado."
fi

PROJ=${TMPDIR:-/tmp}/ghidra_csp
mkdir -p "$PROJ"

"$GHIDRA_HOME/support/analyzeHeadless" "$PROJ" tmp -import "$BIN" -overwrite \
  -scriptPath "$ROOT/tools/ghidra" -postScript DecompileAt.java "$ADDR" -deleteProject
