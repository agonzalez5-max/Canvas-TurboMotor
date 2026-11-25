#!/bin/sh
# Comprueba el entorno mínimo para compilar y probar.
set -eu

fail=0
note() { printf '%s\n' "$*"; }

os=$(sw_vers -productVersion)
major=$(printf '%s' "$os" | cut -d. -f1)
note "macOS $os"
[ "$major" -ge 13 ] || { note "ERROR: se requiere macOS 13 o superior"; fail=1; }

arch=$(uname -m)
note "arquitectura $arch"
[ "$arch" = "arm64" ] || note "AVISO: el build por defecto es arm64; usa ARCHS='-arch x86_64'"

command -v git >/dev/null || { note "ERROR: falta git"; fail=1; }
xcode-select -p >/dev/null 2>&1 || { note "ERROR: faltan Command Line Tools (xcode-select --install)"; fail=1; }
command -v clang++ >/dev/null || { note "ERROR: falta clang++"; fail=1; }

if [ -d /Applications/ghidra_12.2_PUBLIC ]; then
  note "Ghidra: presente (opcional)"
else
  note "Ghidra: ausente (opcional)"
fi

if [ "$fail" -ne 0 ]; then exit 1; fi
note "entorno listo"
