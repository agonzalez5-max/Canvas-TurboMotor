#!/bin/sh
# Reúne un corpus de documentos de prueba en docs/corpus/files y escribe el índice.
# Uso: tools/fetch_corpus.sh [directorio-con-.clip]
set -eu

ROOT=$(cd "$(dirname "$0")/.." && pwd)
DEST="$ROOT/docs/corpus/files"
INDEX="$ROOT/docs/corpus/index.tsv"
mkdir -p "$DEST"

copy_from() {
  find "$1" -maxdepth 3 -type f \( -name '*.clip' -o -name '*.psd' -o -name '*.abr' \) -print 2>/dev/null
}

if [ "$#" -ge 1 ]; then
  found=$(copy_from "$1")
else
  found=$(copy_from "$HOME/Documents"; copy_from "$HOME/Desktop")
fi

printf 'archivo\tbytes\torigen\n' > "$INDEX"
count=0
for f in $found; do
  base=$(basename "$f")
  if [ ! -e "$DEST/$base" ]; then cp "$f" "$DEST/"; fi
  size=$(wc -c < "$DEST/$base" | tr -d ' ')
  printf '%s\t%s\t%s\n' "$base" "$size" "$f" >> "$INDEX"
  count=$((count + 1))
done

printf 'copiados: %s\n' "$count"
if [ "$count" -eq 0 ]; then
  printf 'No se encontraron documentos. Genera 20 muestras en la app real y vuelve a ejecutar con la carpeta.\n'
fi
