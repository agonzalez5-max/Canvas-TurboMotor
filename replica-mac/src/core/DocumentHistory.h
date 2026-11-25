// DocumentHistory.h — undo estructural de capas (mapeo: PWLayer*DoCommand).
// Reutiliza el patrón de comandos reversibles y guarda el estado previo, como
// PWLayerInvisibleFlagSaver para la visibilidad.
#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "Document.h"
#include "Layer.h"

class DocumentHistory {
 public:
  explicit DocumentHistory(size_t limit = 100);

  Layer* insertLayer(Document& doc, int index, std::unique_ptr<Layer> layer);
  std::unique_ptr<Layer> removeLayer(Document& doc, int index);
  bool moveLayer(Document& doc, int from, int to);
  bool setProps(Document& doc, int index, const LayerProps& after);
  bool toggleMask(Document& doc, int index, bool present);

  bool undo(Document& doc);
  bool redo(Document& doc);
  void clear();
  void clearRedo() { redo_.clear(); }
  size_t undoSize() const { return undo_.size(); }
  size_t redoSize() const { return redo_.size(); }

 private:
  struct Command {
    enum class Kind { Insert, Remove, Move, Property, Mask } kind = Kind::Insert;
    int index = 0;
    int to = 0;
    std::unique_ptr<Layer> layer = nullptr;
    LayerProps before{};
    LayerProps after{};
    std::unique_ptr<TileCanvas> maskBefore = nullptr;
    std::unique_ptr<TileCanvas> maskAfter = nullptr;
    bool hadMaskBefore = false;
    bool hadMaskAfter = false;
  };

  void push(Command cmd);
  static void apply(Document& doc, Command& cmd);
  static void revert(Document& doc, Command& cmd);

  std::vector<Command> undo_;
  std::vector<Command> redo_;
  size_t limit_;
};
