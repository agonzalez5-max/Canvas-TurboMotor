#!/bin/zsh
# Sonda: tras aplicar sepia con tres capas, mide CPU y respuesta AX/cursor.
cd /Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/replica-mac || exit 1
pkill -f ReplicaCSP; sleep 1
./build/ReplicaCSP.app/Contents/MacOS/ReplicaCSP >/tmp/pr.txt 2>&1 &
sleep 8
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to set frontmost to true' >/dev/null 2>&1
osascript tests/ui/press.applescript "Nuevo" >/dev/null 2>&1; sleep 0.6
osascript tests/ui/press.applescript "Crear" >/dev/null 2>&1; sleep 1.2
tests/ui/drag 800 330 1120 430 14; sleep 0.4
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to click menu item "Nueva capa" of menu 1 of menu bar item "Capa" of menu bar 1' >/dev/null 2>&1; sleep 0.4
tests/ui/drag 830 560 1150 400 14; sleep 0.4
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to click menu item "Nueva capa" of menu 1 of menu bar item "Capa" of menu bar 1' >/dev/null 2>&1; sleep 0.4
tests/ui/drag 900 280 1180 540 16; sleep 0.4
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to click menu item "Sepia" of menu 1 of menu bar item "Filtro" of menu bar 1' >/dev/null 2>&1
sleep 0.8
T=$(python3 -c 'import time;print(time.time())')
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to click menu item "Exportar PNG…" of menu 1 of menu bar item "Archivo" of menu bar 1' 2>&1 | head -2
python3 -c "import time;print('exportar tras %.2fs' % (time.time()-$T))"
for i in {1..6}; do
  cpu=$(ps -o %cpu= -p $(pgrep -f "ReplicaCSP.app/Contents/MacOS/ReplicaCSP") 2>/dev/null)
  osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to get name of window 1' >/dev/null 2>&1 &
  ap=$!
  sleep 2
  if kill -0 $ap 2>/dev/null; then ax="AX lento"; kill $ap 2>/dev/null; else ax="AX ok"; fi
  echo "[$i] cpu=${cpu:-?} $ax"
done
pkill -f ReplicaCSP
