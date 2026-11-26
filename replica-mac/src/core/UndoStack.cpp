#include "UndoStack.h"

#include <algorithm>
#include <cstring>

namespace {
constexpr size_t kTileBytes = static_cast<size_t>(TileCanvas::kTile) * TileCanvas::kTile * 4;
uint64_t key(int tx, int ty) {
  return (static_cast<uint64_t>(static_cast<uint32_t>(tx)) << 32) |
         static_cast<uint32_t>(ty);
}
}  // namespace

UndoStack::UndoStack(size_t limit) : limit_(limit) {}

UndoStack::~UndoStack() {
  if (active_) active_->setSink(nullptr);
}

void UndoStack::beginStroke(TileCanvas& canvas) {
  if (active_) endStroke();
  active_ = &canvas;
  pending_ = Step{};
  captured_.clear();
  canvas.setSink(this);
}

bool UndoStack::needsTile(int tx, int ty) { return captured_.insert(key(tx, ty)).second; }

void UndoStack::onTileWillChange(int tx, int ty, const uint8_t* oldPixels) {
  TileSnap snap;
  snap.tx = tx;
  snap.ty = ty;
  if (oldPixels) {
    snap.pixels.assign(oldPixels, oldPixels + kTileBytes);
  } else {
    snap.pixels.assign(kTileBytes, 0);
  }
  pending_.tiles.push_back(std::move(snap));
}

void UndoStack::clearRedo() { redo_.clear(); }

void UndoStack::discardStroke() {
  if (!active_) return;
  active_->setSink(nullptr);
  active_ = nullptr;
  captured_.clear();
  pending_ = Step{};
}

bool UndoStack::endStroke() {
  if (!active_) return false;
  active_->setSink(nullptr);
  active_ = nullptr;
  captured_.clear();
  bool pushed = !pending_.tiles.empty();
  if (pushed) push(std::move(pending_));
  pending_ = Step{};
  return pushed;
}

void UndoStack::captureRegion(const TileCanvas& canvas, RectI region, Step& step) {
  step.region = region;
  step.fullRegion = true;
  step.pixels.reserve(static_cast<size_t>(region.w) * region.h * 4);
  for (int y = region.y; y < region.bottom(); ++y) {
    for (int x = region.x; x < region.right(); ++x) {
      Color c = canvas.get(x, y);
      step.pixels.push_back(c.r); step.pixels.push_back(c.g);
      step.pixels.push_back(c.b); step.pixels.push_back(c.a);
    }
  }
}

void UndoStack::restoreRegion(TileCanvas& canvas, const Step& step) {
  size_t i = 0;
  for (int y = step.region.y; y < step.region.bottom(); ++y) {
    for (int x = step.region.x; x < step.region.right(); ++x) {
      canvas.set(x, y, Color{step.pixels[i], step.pixels[i + 1],
                             step.pixels[i + 2], step.pixels[i + 3]});
      i += 4;
    }
  }
}

void UndoStack::captureTiles(const TileCanvas& canvas, const Step& from, Step& out) {
  out.tiles.reserve(from.tiles.size());
  for (const TileSnap& t : from.tiles) {
    TileSnap copy;
    copy.tx = t.tx;
    copy.ty = t.ty;
    copy.pixels.resize(kTileBytes);
    for (int y = 0; y < TileCanvas::kTile; ++y) {
      for (int x = 0; x < TileCanvas::kTile; ++x) {
        Color c = canvas.get(t.tx * TileCanvas::kTile + x, t.ty * TileCanvas::kTile + y);
        uint8_t* p = copy.pixels.data() + (static_cast<size_t>(y) * TileCanvas::kTile + x) * 4;
        p[0] = c.r; p[1] = c.g; p[2] = c.b; p[3] = c.a;
      }
    }
    out.tiles.push_back(std::move(copy));
  }
}

void UndoStack::restoreTiles(TileCanvas& canvas, const Step& step) {
  for (const TileSnap& t : step.tiles) {
    for (int y = 0; y < TileCanvas::kTile; ++y) {
      for (int x = 0; x < TileCanvas::kTile; ++x) {
        const uint8_t* p = t.pixels.data() + (static_cast<size_t>(y) * TileCanvas::kTile + x) * 4;
        canvas.set(t.tx * TileCanvas::kTile + x, t.ty * TileCanvas::kTile + y,
                   Color{p[0], p[1], p[2], p[3]});
      }
    }
  }
}

void UndoStack::push(Step step) {
  undo_.push_back(std::move(step));
  if (undo_.size() > limit_) undo_.erase(undo_.begin());
  redo_.clear();
}

void UndoStack::snapshot(TileCanvas& canvas, RectI region, int sizeW, int sizeH) {
  region = region.intersected(canvas.bounds());
  if (region.empty()) return;
  Step step;
  captureRegion(canvas, region, step);
  if (sizeW > 0 && sizeH > 0) {
    step.sizeW = sizeW;
    step.sizeH = sizeH;
  }
  push(std::move(step));
}

void UndoStack::pushSize(int w, int h) {
  if (w <= 0 || h <= 0) return;
  Step step;
  step.sizeW = w;
  step.sizeH = h;
  push(std::move(step));
}

bool UndoStack::undo(TileCanvas& canvas, int* outW, int* outH) {
  if (undo_.empty()) return false;
  if (active_) endStroke();

  Step step = std::move(undo_.back());
  undo_.pop_back();

  Step current;
  if (step.hasSize()) {
    // El paso de tamaño guarda la instantánea del tamaño viejo: se captura el
    // estado actual completo, se redimensiona y se restaura.
    current.sizeW = canvas.width();
    current.sizeH = canvas.height();
    captureRegion(canvas, canvas.bounds(), current);
    if (outW) *outW = step.sizeW;
    if (outH) *outH = step.sizeH;
    canvas.resize(step.sizeW, step.sizeH);
    if (step.fullRegion) restoreRegion(canvas, step);
  } else if (step.fullRegion) {
    captureRegion(canvas, step.region, current);
    restoreRegion(canvas, step);
  } else {
    current.region = step.region;
    captureTiles(canvas, step, current);
    restoreTiles(canvas, step);
  }

  redo_.push_back(std::move(current));
  return true;
}

bool UndoStack::redo(TileCanvas& canvas, int* outW, int* outH) {
  if (redo_.empty()) return false;

  Step step = std::move(redo_.back());
  redo_.pop_back();

  Step current;
  if (step.hasSize()) {
    // El paso de tamaño guarda la instantánea del tamaño viejo: se captura el
    // estado actual completo, se redimensiona y se restaura.
    current.sizeW = canvas.width();
    current.sizeH = canvas.height();
    captureRegion(canvas, canvas.bounds(), current);
    if (outW) *outW = step.sizeW;
    if (outH) *outH = step.sizeH;
    canvas.resize(step.sizeW, step.sizeH);
    if (step.fullRegion) restoreRegion(canvas, step);
  } else if (step.fullRegion) {
    captureRegion(canvas, step.region, current);
    restoreRegion(canvas, step);
  } else {
    current.region = step.region;
    captureTiles(canvas, step, current);
    restoreTiles(canvas, step);
  }

  undo_.push_back(std::move(current));
  if (undo_.size() > limit_) undo_.erase(undo_.begin());
  return true;
}

void UndoStack::clear() {
  undo_.clear();
  redo_.clear();
  pending_ = Step{};
  captured_.clear();
  if (active_) {
    active_->setSink(nullptr);
    active_ = nullptr;
  }
}
