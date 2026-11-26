#!/bin/zsh
# Réplica de los pasos de la tarea hasta la exportación, con diagnóstico de guardado.
cd /Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/replica-mac || exit 1
UI=tests/ui
rm -f "$HOME/Documents/tarea-f5.png"
pkill -f ReplicaCSP; sleep 1
./build/ReplicaCSP.app/Contents/MacOS/ReplicaCSP >/tmp/insp6.txt 2>&1 &
sleep 8
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to set frontmost to true' >/dev/null 2>&1
osascript "$UI/press.applescript" "Nuevo" >/dev/null 2>&1; sleep 0.5
osascript "$UI/press.applescript" "Crear" >/dev/null 2>&1; sleep 0.8
"$UI/drag" 1220 94 1220 94 1; sleep 0.3
"$UI/drag" 288 278 816 353 18; sleep 0.3
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to click menu item "Nueva capa" of menu 1 of menu bar item "Capa" of menu bar 1' >/dev/null 2>&1; sleep 0.4
"$UI/drag" 364 561 779 485 18; sleep 0.3
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to click menu item "Nueva capa" of menu 1 of menu bar item "Capa" of menu bar 1' >/dev/null 2>&1; sleep 0.4
"$UI/drag" 553 221 628 674 20; sleep 0.3
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to click menu item "Sepia" of menu 1 of menu bar item "Filtro" of menu bar 1' >/dev/null 2>&1; sleep 0.8
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to click menu item "Exportar PNG…" of menu 1 of menu bar item "Archivo" of menu bar 1' >/dev/null 2>&1
sleep 1.2
echo "save: $(osascript "$UI/save.applescript" tarea-f5.png 2>&1 | head -3)"
sleep 1
ls -l "$HOME/Documents/tarea-f5.png" 2>&1 | head -1
pkill -f ReplicaCSP
