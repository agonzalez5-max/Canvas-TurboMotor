#!/bin/zsh
cd /Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/replica-mac || exit 1
UI=tests/ui
pkill -f ReplicaCSP; sleep 1
./build/ReplicaCSP.app/Contents/MacOS/ReplicaCSP >/tmp/insp8.txt 2>&1 &
sleep 8
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to set frontmost to true' >/dev/null 2>&1
osascript "$UI/press.applescript" "Nuevo" >/dev/null 2>&1; sleep 0.6
osascript "$UI/press.applescript" "Crear" >/dev/null 2>&1; sleep 1.2
"$UI/drag" 288 278 816 353 18; sleep 0.4
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to click menu item "Exportar PNG…" of menu 1 of menu bar item "Archivo" of menu bar 1' >/dev/null 2>&1
sleep 1.5
echo "A: $(osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to tell sheet 1 of window 1 to get role of every UI element of splitter group 1' 2>&1 | cut -c1-90)"
echo "B: $(osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to tell sheet 1 of window 1 to tell splitter group 1 to get role of every UI element' 2>&1 | cut -c1-120)"
echo "C: $(osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to tell sheet 1 of window 1 to tell splitter group 1 to get title of every button' 2>&1 | cut -c1-120)"
echo "D: $(osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to tell sheet 1 of window 1 to tell splitter group 1 to set value of text field 1 to "zz.png"' 2>&1 | cut -c1-90)"
pkill -f ReplicaCSP
