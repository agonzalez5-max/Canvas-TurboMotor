#!/bin/zsh
cd /Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/replica-mac || exit 1
q() { osascript -e "tell application \"System Events\" to tell process \"ReplicaCSP\" to $1" 2>&1 | head -1; }
pkill -f ReplicaCSP; sleep 1
./build/ReplicaCSP.app/Contents/MacOS/ReplicaCSP >/tmp/insp2.txt 2>&1 &
sleep 8
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to set frontmost to true' >/dev/null 2>&1
echo "SIN HOJA ventanas=$(q 'count windows') rol1=$(q 'get role of window 1') hoja1=$(q 'exists sheet 1 of window 1') hojas=$(q 'count sheets of window 1')"
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to click menu item "Exportar PNG…" of menu 1 of menu bar item "Archivo" of menu bar 1' >/dev/null 2>&1
sleep 2
echo "CON HOJA ventanas=$(q 'count windows') rol1=$(q 'get role of window 1') hoja1=$(q 'exists sheet 1 of window 1') hojas=$(q 'count sheets of window 1')"
echo "nombre hoja=$(q 'get name of sheet 1 of window 1')"
echo "hijos=$(q 'get role of every UI element of sheet 1 of window 1' | cut -c1-120)"
pkill -f ReplicaCSP
