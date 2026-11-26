#!/bin/zsh
cd /Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/replica-mac || exit 1
pkill -f ReplicaCSP; sleep 1
./build/ReplicaCSP.app/Contents/MacOS/ReplicaCSP >/tmp/insp4.txt 2>&1 &
sleep 8
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to set frontmost to true' >/dev/null 2>&1
osascript tests/ui/press.applescript "Nuevo" >/dev/null 2>&1; sleep 0.6
osascript tests/ui/press.applescript "Crear" >/dev/null 2>&1; sleep 1.2
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to click menu item "Exportar PNG…" of menu 1 of menu bar item "Archivo" of menu bar 1' >/dev/null 2>&1
sleep 1.5
osascript -e 'tell application "System Events" to tell process "ReplicaCSP"
  set out to ""
  repeat with w in windows
    try
      set out to out & (count of sheets of w) & ";"
    on error e
      set out to out & "err:" & e & ";"
    end try
  end repeat
  return out
end tell' 2>&1 | head -3
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to get count of windows' 2>&1 | head -1
pkill -f ReplicaCSP
