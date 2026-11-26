-- Guarda con el nombre dado en la hoja de guardado de la ventana principal.
-- Reintenta porque la hoja tarda en estar accesible justo después del clic.
on run argv
  set want to item 1 of argv
  tell application "System Events" to tell process "ReplicaCSP"
    repeat 15 times
      try
        set value of text field 1 of splitter group 1 of sheet 1 of window 1 to want
        delay 0.2
        click button "Guardar" of splitter group 1 of sheet 1 of window 1
        return "ok"
      end try
      delay 0.4
    end repeat
  end tell
  return "no"
end run
