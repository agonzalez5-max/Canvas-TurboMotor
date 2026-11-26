#!/bin/zsh
cd /Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/replica-mac || exit 1
UI=tests/ui
pkill -f ReplicaCSP; sleep 1
./build/ReplicaCSP.app/Contents/MacOS/ReplicaCSP >/tmp/insp7.txt 2>&1 &
sleep 8
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to set frontmost to true' >/dev/null 2>&1
osascript "$UI/press.applescript" "Nuevo" >/dev/null 2>&1; sleep 0.6
osascript "$UI/press.applescript" "Crear" >/dev/null 2>&1; sleep 1.2
"$UI/drag" 288 278 816 353 18; sleep 0.4
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to click menu item "Exportar PNG…" of menu 1 of menu bar item "Archivo" of menu bar 1' >/dev/null 2>&1
sleep 1.5
echo "nivel1: $(osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to tell sheet 1 of window 1 to get role of every UI element' 2>&1 | head -2)"
echo "textos: $(osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to tell sheet 1 of window 1 to get title of every button' 2>&1 | head -2)"
echo "arbol: $(osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to tell sheet 1 of window 1 to get {role, title} of every UI element' 2>&1 | head -3)"
pkill -f ReplicaCSP
