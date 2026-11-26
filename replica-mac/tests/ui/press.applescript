-- Pulsa un botón por título, buscando en los contenedores conocidos.
-- uso: osascript press.applescript "Nuevo"
on run argv
  set want to item 1 of argv
  tell application "System Events" to tell process "ReplicaCSP"
    try
      perform action "AXPress" of (first button of window 1 whose title is want)
      return "ok"
    end try
    try
      perform action "AXPress" of (first button of scroll area 1 of window 1 whose title is want)
      return "ok"
    end try
    try
      perform action "AXPress" of (first button of scroll area 1 of window 1 whose description is want)
      return "ok"
    end try
    try
      perform action "AXPress" of (first button of splitter group 1 of sheet 1 of window 1 whose title is want)
      return "ok"
    end try
    try
      perform action "AXPress" of (first button of sheet 1 of window 1 whose title is want)
      return "ok"
    end try
  end tell
  return "no"
end run
