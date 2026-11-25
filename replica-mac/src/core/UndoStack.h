// UndoStack.h — undo por región y por baldosa (mapeo: PWDoCommand / PWUndoModel).
// beginStroke/endStroke capturan sólo las baldosas tocadas, sin copiar el lienzo.
#pragma once

#include <cstddef>
#include <cstdint>
#include <unordered_set>
#include <vector>

#include "TileCanvas.h"
#include "TileSink.h"

class UndoStack : public TileSink {
 public:
  explicit UndoStack(size_t limit = 200);
  ~UndoStack() override;

  // Captura incremental por baldosa.
  void beginStroke(TileCanvas& canvas);
  // Cierra el paso; devuelve true si apiló algo.
  bool endStroke();
  // Abandona el paso en curso sin apilarlo (cancelar forma).
  void discardStroke();

  // Instantánea explícita de una región (operaciones globales, p. ej. limpiar).
  void snapshot(TileCanvas& canvas, RectI region);

  bool undo(TileCanvas& canvas);
  bool redo(TileCanvas& canvas);

  size_t undoSize() const { return undo_.size(); }
  size_t redoSize() const { return redo_.size(); }
  void clear();
  void clearRedo();

  bool needsTile(int tx, int ty) override;
  void onTileWillChange(int tx, int ty, const uint8_t* oldPixels) override;

 private:
  struct TileSnap {
    int tx = 0, ty = 0;
    std::vector<uint8_t> pixels;
  };
  struct Step {
    RectI region;                  // válido si fullRegion
    bool fullRegion = false;
    std::vector<uint8_t> pixels;   // válido si fullRegion
    std::vector<TileSnap> tiles;
  };

  static void captureRegion(const TileCanvas& canvas, RectI region, Step& step);
  static void restoreRegion(TileCanvas& canvas, const Step& step);
  static void captureTiles(const TileCanvas& canvas, const Step& from, Step& out);
  static void restoreTiles(TileCanvas& canvas, const Step& step);
  void push(Step step);

  std::vector<Step> undo_;
  std::vector<Step> redo_;
  size_t limit_;
  TileCanvas* active_ = nullptr;
  Step pending_;
  std::unordered_set<uint64_t> captured_;
};
