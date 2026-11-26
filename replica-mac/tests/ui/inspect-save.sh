#!/bin/zsh
cd /Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/replica-mac || exit 1
rm -f "$HOME/Documents/tarea-f5.png"
pkill -f ReplicaCSP; sleep 1
./build/ReplicaCSP.app/Contents/MacOS/ReplicaCSP >/tmp/insp5.txt 2>&1 &
sleep 8
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to set frontmost to true' >/dev/null 2>&1
osascript tests/ui/press.applescript "Nuevo" >/dev/null 2>&1; sleep 0.6
osascript tests/ui/press.applescript "Crear" >/dev/null 2>&1; sleep 1.2
tests/ui/drag 288 278 816 353 18; sleep 0.5
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to click menu item "Exportar PNG…" of menu 1 of menu bar item "Archivo" of menu bar 1' >/dev/null 2>&1
sleep 1.5
echo "save: $(osascript tests/ui/save.applescript tarea-f5.png 2>&1 | head -3)"
sleep 1
ls -l "$HOME/Documents/tarea-f5.png" 2>&1 | head -1
pkill -f ReplicaCSP
