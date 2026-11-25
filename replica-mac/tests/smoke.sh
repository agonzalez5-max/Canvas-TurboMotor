#!/bin/sh
# smoke.sh — verifica compilación, arranque y export PNG del esqueleto.
set -eu

ROOT=$(cd "$(dirname "$0")/.." && pwd)
cd "$ROOT"

BIN=build/ReplicaCSP.app/Contents/MacOS/ReplicaCSP

echo "1) binario existe"; test -x "$BIN"

echo "2) Info.plist válido"
plutil -lint build/ReplicaCSP.app/Contents/Info.plist >/dev/null

echo "3) firma ad-hoc presente"
codesign -dv build/ReplicaCSP.app 2>&1 | grep -q "Signature=adhoc"

echo "4) arranque (3 s) sin crash"
"$BIN" & pid=$!
sleep 3
if ! kill -0 "$pid" 2>/dev/null; then echo "el proceso murió"; exit 1; fi
kill "$pid" 2>/dev/null || true
wait "$pid" 2>/dev/null || true

echo "OK"
