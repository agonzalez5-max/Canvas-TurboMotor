#!/bin/zsh
cd /Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/replica-mac || exit 1
pkill -f ReplicaCSP; sleep 1
./build/ReplicaCSP.app/Contents/MacOS/ReplicaCSP >/tmp/insp.txt 2>&1 &
sleep 8
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to set frontmost to true' >/dev/null 2>&1
osascript tests/ui/press.applescript "Nuevo" >/dev/null 2>&1; sleep 0.6
osascript tests/ui/press.applescript "Crear" >/dev/null 2>&1; sleep 1.2
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to click menu item "Exportar PNG…" of menu 1 of menu bar item "Archivo" of menu bar 1' >/dev/null 2>&1
sleep 2
echo "windows: $(osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to get {subrole, role} of every window' 2>&1)"
echo "sheets: $(osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to count (windows whose subrole is "AXSheet")' 2>&1)"
echo "ex1: $(osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to exists sheet 1 of window 1' 2>&1)"
echo "ex2: $(osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to exists (first window whose subrole is "AXSheet")' 2>&1)"
pkill -f ReplicaCSP
