#include "DocumentHistory.h"

#include <algorithm>

namespace {

std::unique_ptr<TileCanvas> copyCanvas(const TileCanvas* src) {
  if (!src) return nullptr;
  auto out = std::make_unique<TileCanvas>(src->width(), src->height());
  for (int y = 0; y < src->height(); ++y)
    for (int x = 0; x < src->width(); ++x) out->set(x, y, src->get(x, y));
  return out;
}

}  // namespace

DocumentHistory::DocumentHistory(size_t limit) : limit_(std::max<size_t>(1, limit)) {}

void DocumentHistory::push(Command cmd) {
  redo_.clear();
  undo_.push_back(std::move(cmd));
  if (undo_.size() > limit_) undo_.erase(undo_.begin());
}

void DocumentHistory::apply(Document& doc, Command& cmd) {
  switch (cmd.kind) {
    case Command::Kind::Insert:
      doc.insertLayer(cmd.index, std::move(cmd.layer));
      break;
    case Command::Kind::Remove:
      cmd.layer = doc.takeLayer(cmd.index);
      if (doc.layerCount() > 0)
        doc.setActive(std::min(cmd.to, static_cast<int>(doc.layerCount()) - 1));
      break;
    case Command::Kind::Move:
      doc.moveLayer(cmd.index, cmd.to);
      break;
    case Command::Kind::Property:
      if (cmd.index < static_cast<int>(doc.layerCount())) doc.layer(cmd.index).props() = cmd.after;
      doc.bumpRevision();
      break;
    case Command::Kind::Mask: {
      if (cmd.index >= static_cast<int>(doc.layerCount())) break;
      Layer& layer = doc.layer(cmd.index);
      if (cmd.hadMaskAfter) {
        auto mask = copyCanvas(cmd.maskAfter.get());
        layer.ensureMask();
        for (int y = 0; y < mask->height(); ++y)
          for (int x = 0; x < mask->width(); ++x) layer.mask()->set(x, y, mask->get(x, y));
      } else {
        layer.removeMask();
      }
      doc.bumpRevision();
      break;
    }
  }
}

void DocumentHistory::revert(Document& doc, Command& cmd) {
  switch (cmd.kind) {
    case Command::Kind::Insert:
      cmd.layer = doc.takeLayer(cmd.index);
      if (doc.layerCount() > 0)
        doc.setActive(std::min(cmd.to, static_cast<int>(doc.layerCount()) - 1));
      else
        doc.setActive(0);
      break;
    case Command::Kind::Remove:
      doc.insertLayer(cmd.index, std::move(cmd.layer));
      break;
    case Command::Kind::Move:
      doc.moveLayer(cmd.to, cmd.index);
      break;
    case Command::Kind::Property:
      if (cmd.index < static_cast<int>(doc.layerCount())) doc.layer(cmd.index).props() = cmd.before;
      doc.bumpRevision();
      break;
    case Command::Kind::Mask: {
      if (cmd.index >= static_cast<int>(doc.layerCount())) break;
      Layer& layer = doc.layer(cmd.index);
      if (cmd.hadMaskBefore && cmd.maskBefore) {
        auto mask = copyCanvas(cmd.maskBefore.get());
        layer.ensureMask();
        for (int y = 0; y < mask->height(); ++y)
          for (int x = 0; x < mask->width(); ++x) layer.mask()->set(x, y, mask->get(x, y));
      } else {
        layer.removeMask();
      }
      doc.bumpRevision();
      break;
    }
  }
}

Layer* DocumentHistory::insertLayer(Document& doc, int index, std::unique_ptr<Layer> layer) {
  if (!layer) return nullptr;
  int before = doc.activeIndex();
  Command cmd{Command::Kind::Insert};
  cmd.index = std::max(0, std::min(index, static_cast<int>(doc.layerCount())));
  cmd.to = before;
  cmd.layer = std::move(layer);
  apply(doc, cmd);
  Layer* raw = &doc.layer(cmd.index);
  push(std::move(cmd));
  return raw;
}

std::unique_ptr<Layer> DocumentHistory::removeLayer(Document& doc, int index) {
  if (index < 0 || index >= static_cast<int>(doc.layerCount())) return nullptr;
  Command cmd{Command::Kind::Remove};
  cmd.index = index;
  cmd.to = doc.activeIndex();
  apply(doc, cmd);
  auto layer = std::move(cmd.layer);
  // Se guarda la copia del comando; el llamador puede llevarse otra.
  auto copy = std::make_unique<Layer>(layer->width(), layer->height(), layer->props().name,
                                      layer->kind());
  copy->props() = layer->props();
  for (int y = 0; y < layer->height(); ++y)
    for (int x = 0; x < layer->width(); ++x) {
      Color c = layer->pixels().get(x, y);
      if (c.a) copy->pixels().set(x, y, c);
    }
  cmd.layer = std::move(layer);
  push(std::move(cmd));
  return copy;
}

bool DocumentHistory::moveLayer(Document& doc, int from, int to) {
  int count = static_cast<int>(doc.layerCount());
  if (from < 0 || from >= count) return false;
  to = std::max(0, std::min(to, count - 1));
  if (from == to) return false;
  Command cmd{Command::Kind::Move};
  cmd.index = from;
  cmd.to = to;
  apply(doc, cmd);
  push(std::move(cmd));
  return true;
}

bool DocumentHistory::setProps(Document& doc, int index, const LayerProps& after) {
  if (index < 0 || index >= static_cast<int>(doc.layerCount())) return false;
  LayerProps before = doc.layer(index).props();
  if (before == after) return false;
  // Arrastrar un control genera muchos cambios: se funden en el paso anterior.
  if (redo_.empty() && !undo_.empty() && undo_.back().kind == Command::Kind::Property &&
      undo_.back().index == index) {
    undo_.back().after = after;
    apply(doc, undo_.back());
    return true;
  }
  Command cmd{Command::Kind::Property};
  cmd.index = index;
  cmd.before = before;
  cmd.after = after;
  apply(doc, cmd);
  push(std::move(cmd));
  return true;
}

bool DocumentHistory::toggleMask(Document& doc, int index, bool present) {
  if (index < 0 || index >= static_cast<int>(doc.layerCount())) return false;
  Layer& layer = doc.layer(index);
  if (present == layer.hasMask()) return false;
  Command cmd{Command::Kind::Mask};
  cmd.index = index;
  cmd.hadMaskBefore = layer.hasMask();
  if (cmd.hadMaskBefore) cmd.maskBefore = copyCanvas(layer.mask());
  cmd.hadMaskAfter = present;
  if (present) {
    auto mask = std::make_unique<TileCanvas>(layer.width(), layer.height());
    for (int y = 0; y < layer.height(); ++y)
      for (int x = 0; x < layer.width(); ++x) mask->set(x, y, Color{255, 255, 255, 255});
    cmd.maskAfter = std::move(mask);
  }
  apply(doc, cmd);
  push(std::move(cmd));
  return true;
}

bool DocumentHistory::undo(Document& doc) {
  if (undo_.empty()) return false;
  Command cmd = std::move(undo_.back());
  undo_.pop_back();
  revert(doc, cmd);
  redo_.push_back(std::move(cmd));
  return true;
}

bool DocumentHistory::redo(Document& doc) {
  if (redo_.empty()) return false;
  Command cmd = std::move(redo_.back());
  redo_.pop_back();
  apply(doc, cmd);
  undo_.push_back(std::move(cmd));
  return true;
}

void DocumentHistory::clear() {
  undo_.clear();
  redo_.clear();
}
