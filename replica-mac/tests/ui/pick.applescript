-- Elige un valor del emergente de filtros del inspector.
-- uso: osascript pick.applescript "Sepia"
on run argv
  set want to item 1 of argv
  tell application "System Events" to tell process "ReplicaCSP"
    try
      perform action "AXPress" of (first pop up button of scroll area 1 of window 1 whose description contains "filtro")
      delay 0.15
      click menu item want of menu 1 of (first pop up button of scroll area 1 of window 1 whose description contains "filtro")
      return "ok"
    end try
  end tell
  return "no"
end run
