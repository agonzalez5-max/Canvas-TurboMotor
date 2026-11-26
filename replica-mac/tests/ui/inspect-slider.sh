#!/bin/zsh
cd /Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/replica-mac || exit 1
q() { osascript -e "tell application \"System Events\" to tell process \"ReplicaCSP\" to $1" 2>&1 | head -1; }
pkill -f ReplicaCSP; sleep 1
./build/ReplicaCSP.app/Contents/MacOS/ReplicaCSP >/tmp/insp3.txt 2>&1 &
sleep 8
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to set frontmost to true' >/dev/null 2>&1
osascript tests/ui/press.applescript "Nuevo" >/dev/null 2>&1; sleep 0.6
osascript tests/ui/press.applescript "Crear" >/dev/null 2>&1; sleep 1.2
echo "tam antes=$(q 'get value of static text 3 of scroll area 1 of window 1')"
tests/ui/drag 1220 94 1220 94 1; sleep 0.4
echo "tam tras=$(q 'get value of static text 3 of scroll area 1 of window 1')"
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to click menu item "Exportar PNG…" of menu 1 of menu bar item "Archivo" of menu bar 1' 2>&1 | head -1
sleep 2
echo "ventanas=$(q 'count windows') hojas=$(q 'count sheets of window 1')"
pkill -f ReplicaCSP
