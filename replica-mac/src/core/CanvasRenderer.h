// CanvasRenderer.h — composición de pantalla del lienzo (workspace, papel, tablero, borde).
// Trabaja en píxeles de dispositivo; el escalado lo fija el llamador.
#pragma once

#include <cstdint>

#include "TileCanvas.h"
#include "Types.h"

class Document;
#include "Types.h"

struct RenderOptions {
  Color paper{255, 255, 255, 255};
  Color checkerLight{255, 255, 255, 255};
  Color checkerDark{232, 233, 236, 255};
  Color workspace{233, 230, 240, 255};
  Color border{207, 205, 196, 255};
  Color dot{201, 196, 216, 255};
  bool checkerboard = true;
  int checkerSize = 12;
  bool drawBorder = true;
  bool workspaceDots = false;
  float dotSpacing = 16;
  float dotRadius = 1;
};

// Compone `region` (coords de lienzo, puede salirse) en `dst` de outW×outH.
void renderCanvasRegion(const TileCanvas& canvas, RectI region, int outW, int outH, uint8_t* dst,
                        const RenderOptions& options);


// Miniatura que cabe en maxW×maxH; devuelve el tamaño real usado en `outW`/`outH`.
void renderThumbnail(const TileCanvas& canvas, int maxW, int maxH, uint8_t* dst,
                     const RenderOptions& options, int* outW, int* outH);

// Miniatura del documento compuesto (compone por muestra, sin búfer completo).
void renderDocumentThumbnail(const Document& doc, int maxW, int maxH, uint8_t* dst,
                             const RenderOptions& options, int* outW, int* outH);

// Compone la región del documento directamente a resolución de salida.
void renderDocumentRegion(const Document& doc, RectI region, int outW, int outH, uint8_t* dst,
                          const RenderOptions& options);

// Igual, limitado a las capas [first, last).
void renderDocumentRangeRegion(const Document& doc, int first, int last, RectI region, int outW,
                               int outH, uint8_t* dst, const RenderOptions& options);
