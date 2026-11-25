// TileSink.h — observador que captura el contenido de una baldosa antes de tocarla.
// Permite undo por baldosa sin copiar el lienzo completo.
#pragma once

#include <cstdint>

class TileSink {
 public:
  virtual ~TileSink() = default;
  // ¿Falta capturar esta baldosa en el paso actual?
  virtual bool needsTile(int tx, int ty) = 0;
  // `oldPixels` es nullptr si la baldosa aún no existe (contenido cero).
  virtual void onTileWillChange(int tx, int ty, const uint8_t* oldPixels) = 0;
};
