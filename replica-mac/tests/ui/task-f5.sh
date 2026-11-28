#!/bin/zsh
# Tarea guiada F5: documento, tres capas, filtro y exportación, sólo con ratón.
# Los pasos usan la barra de menús (árbol de accesibilidad pequeño) porque
# enumerar el lateral ya poblado con `whose title is` cuesta segundos por clic.
cd "$(dirname "$0")/../.." || exit 1
UI=tests/ui
pkill -f ReplicaCSP; sleep 1
# Sin restos: el panel de guardado pediría reemplazar y el guion no lo confirma.
rm -f "$HOME/Documents/tarea-f5.png" /tmp/taskdone.png
CSP_SNAPSHOT_KEEP=1 CSP_SNAPSHOT_DELAY=15000 CSP_SNAPSHOT=/tmp/taskdone.png ./build/ReplicaCSP.app/Contents/MacOS/ReplicaCSP >/tmp/taskapp.txt 2>&1 &
sleep 8
osascript -e 'tell application "System Events" to tell process "ReplicaCSP" to set frontmost to true' >/dev/null 2>&1
sleep 0.4
T0=$(python3 -c 'import time;print(time.time())')
step() { echo "[$(python3 -c "import time;print(f'{time.time()-$T0:5.1f}')")] $*"; }
ok() { ! grep -q "execution error" <<< "$1"; }

# Reintenta: justo tras cerrar un menú, el proceso queda un instante sin
# responder a accesibilidad y la consulta falla aunque la app siga viva.
menu() {
  local out
  for i in {1..6}; do
    out=$(osascript -e "tell application \"System Events\" to tell process \"ReplicaCSP\" to click menu item \"$2\" of menu 1 of menu bar item \"$1\" of menu bar 1" 2>&1)
    ok "$out" && return 0
    sleep 0.4
  done
  echo "fallo menú $1/$2: $out"
}

press() {
  local out
  for i in {1..6}; do
    out=$(osascript "$UI/press.applescript" "$1" 2>&1)
    ok "$out" && return 0
    sleep 0.4
  done
  echo "fallo pulsación $1: $out"
}

step "Nuevo"
press "Nuevo"; sleep 0.5
step "Crear"
press "Crear"; sleep 0.8

step "pincel más grueso"
"$UI/drag" 1220 94 1220 94 1; sleep 0.3
step "trazo 1"
"$UI/drag" 288 278 816 353 18; sleep 0.3
step "capa 2"
menu "Capa" "Nueva capa"; sleep 0.4
step "trazo 2"
"$UI/drag" 364 561 779 485 18; sleep 0.3
step "capa 3"
menu "Capa" "Nueva capa"; sleep 0.4
step "trazo 3"
"$UI/drag" 553 221 628 674 20; sleep 0.3

step "filtro sepia"
menu "Filtro" "Sepia"; sleep 0.8

step "exportar"
menu "Archivo" "Exportar PNG…"
sleep 0.4
step "guardar"
osascript "$UI/save.applescript" "tarea-f5.png" 2>&1 | head -2
for i in {1..12}; do [[ -f "$HOME/Documents/tarea-f5.png" ]] && break; sleep 0.3; done
step "fin"
ls -l "$HOME/Documents/tarea-f5.png" 2>&1 | head -1
# La captura de estado llega con retraso: se espera antes de cerrar.
for i in {1..24}; do [[ -f /tmp/taskdone.png ]] && break; sleep 0.5; done
if [[ -f /tmp/taskdone.png ]]; then step "captura"; else step "sin captura"; fi
sleep 0.5
pkill -f ReplicaCSP
