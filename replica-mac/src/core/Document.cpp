#include "Document.h"

#include <algorithm>

Document::Document(int w, int h, bool withLayer) : w_(std::max(1, w)), h_(std::max(1, h)) {
  if (withLayer) addLayer(LayerKind::Raster, nextName(LayerKind::Raster, 1));
}

Layer& Document::layer(int index) { return *layers_[static_cast<size_t>(index)]; }
const Layer& Document::layer(int index) const { return *layers_[static_cast<size_t>(index)]; }

Layer* Document::active() {
  if (layers_.empty()) return nullptr;
  active_ = std::min(active_, static_cast<int>(layers_.size()) - 1);
  return layers_[static_cast<size_t>(active_)].get();
}

const Layer* Document::active() const {
  if (layers_.empty()) return nullptr;
  return layers_[static_cast<size_t>(std::min(active_, static_cast<int>(layers_.size()) - 1))]
      .get();
}

bool Document::setActive(int index) {
  if (index < 0 || index >= static_cast<int>(layers_.size())) return false;
  active_ = index;
  return true;
}

std::string Document::nextName(LayerKind kind, size_t ordinal) {
  const char* base = kind == LayerKind::Group      ? "Grupo"
                     : kind == LayerKind::Adjustment ? "Ajuste"
                                                     : "Capa";
  return std::string(base) + " " + std::to_string(ordinal);
}

Layer* Document::addLayer(LayerKind kind, std::string name) {
  if (static_cast<int>(layers_.size()) >= kMaxLayers) return nullptr;
  if (name.empty()) name = nextName(kind, layers_.size() + 1);
  auto layer = std::make_unique<Layer>(w_, h_, std::move(name), kind);
  Layer* raw = layer.get();
  int index = layers_.empty() ? 0 : active_ + 1;
  layers_.insert(layers_.begin() + index, std::move(layer));
  active_ = index;
  bumpRevision();
  return raw;
}

void Document::insertLayer(int index, std::unique_ptr<Layer> layer) {
  ++structure_;
  if (!layer || static_cast<int>(layers_.size()) >= kMaxLayers) return;
  index = std::max(0, std::min(index, static_cast<int>(layers_.size())));
  layers_.insert(layers_.begin() + index, std::move(layer));
  active_ = index;
  bumpRevision();
}

std::unique_ptr<Layer> Document::takeLayer(int index) {
  ++structure_;
  if (index < 0 || index >= static_cast<int>(layers_.size())) return nullptr;
  auto layer = std::move(layers_[static_cast<size_t>(index)]);
  layers_.erase(layers_.begin() + index);
  fixActive();
  bumpRevision();
  return layer;
}

void Document::resizeCanvas(int w, int h) {
  w_ = std::max(1, w);
  h_ = std::max(1, h);
  ++structure_;
}

bool Document::moveLayer(int from, int to) {
  ++structure_;
  int count = static_cast<int>(layers_.size());
  if (from < 0 || from >= count) return false;
  to = std::max(0, std::min(to, count - 1));
  if (from == to) return false;
  auto layer = std::move(layers_[static_cast<size_t>(from)]);
  layers_.erase(layers_.begin() + from);
  layers_.insert(layers_.begin() + to, std::move(layer));
  active_ = to;
  bumpRevision();
  return true;
}

std::unique_ptr<Layer> Document::duplicateLayer(int index) {
  if (index < 0 || index >= static_cast<int>(layers_.size())) return nullptr;
  if (static_cast<int>(layers_.size()) >= kMaxLayers) return nullptr;
  const Layer& src = *layers_[static_cast<size_t>(index)];
  auto copy = std::make_unique<Layer>(w_, h_, src.props().name + " copia", src.kind());
  copy->props() = src.props();
  RectI all = bounds();
  for (int y = 0; y < h_; ++y) {
    for (int x = 0; x < w_; ++x) {
      Color c = src.pixels().get(x, y);
      if (c.a) copy->pixels().set(x, y, c);
    }
  }
  if (src.hasMask()) {
    copy->ensureMask();
    for (int y = 0; y < h_; ++y)
      for (int x = 0; x < w_; ++x) copy->mask()->set(x, y, src.mask()->get(x, y));
  }
  (void)all;
  return copy;
}

void Document::composite(RectI region, uint8_t* dst, int dstWidth, Color bg) const {
  RectI r = region.intersected(bounds());
  if (r.empty()) return;
  for (int y = 0; y < r.h; ++y) {
    uint8_t* row = dst + static_cast<size_t>(y) * dstWidth * 4;
    for (int x = 0; x < r.w; ++x) {
      uint8_t* p = row + static_cast<size_t>(x) * 4;
      p[0] = bg.r; p[1] = bg.g; p[2] = bg.b; p[3] = bg.a;
    }
  }
  for (auto& layer : layers_) layer->composeRegion(r, dst, dstWidth);
}

Color Document::colorAt(int x, int y) const {
  return colorAtRange(x, y, 0, static_cast<int>(layers_.size()));
}

Color Document::colorAtRange(int x, int y, int first, int last) const {
  if (x < 0 || y < 0 || x >= w_ || y >= h_) return Color{0, 0, 0, 0};
  first = std::max(0, first);
  last = std::min(last, static_cast<int>(layers_.size()));
  Color acc{0, 0, 0, 0};
  for (int i = first; i < last; ++i) acc = layers_[static_cast<size_t>(i)]->composePixel(x, y, acc);
  return acc;
}

namespace {
uint64_t mixLayer(uint64_t h, const Layer& layer) {
  h = (h ^ layer.pixels().revision()) * 1099511628211ull;
  h = (h ^ static_cast<uint64_t>(layer.props().visible)) * 1099511628211ull;
  h = (h ^ static_cast<uint64_t>(layer.props().opacity * 1000.0f)) * 1099511628211ull;
  h = (h ^ static_cast<uint64_t>(layer.props().blend)) * 1099511628211ull;
  h = (h ^ (layer.hasMask() ? layer.mask()->revision() : 0ull)) * 1099511628211ull;
  return h;
}
}  // namespace

uint64_t Document::revision() const {
  uint64_t h = 1469598103934665603ull;
  h = (h ^ structure_) * 1099511628211ull;
  for (const auto& layer : layers_) h = mixLayer(h, *layer);
  return h;
}

uint64_t Document::revisionOf(int index) const {
  if (index < 0 || index >= static_cast<int>(layers_.size())) return 0;
  return mixLayer(1469598103934665603ull, *layers_[static_cast<size_t>(index)]);
}

uint64_t Document::revisionRange(int first, int last) const {
  uint64_t h = 1469598103934665603ull;
  h = (h ^ structure_) * 1099511628211ull;
  h = (h ^ static_cast<uint64_t>(layers_.size())) * 1099511628211ull;
  first = std::max(0, first);
  last = std::min(last, static_cast<int>(layers_.size()));
  for (int i = first; i < last; ++i) h = mixLayer(h, *layers_[static_cast<size_t>(i)]);
  return h;
}

void Document::fixActive() {
  if (layers_.empty()) {
    addLayer(LayerKind::Raster, nextName(LayerKind::Raster, 1));
    return;
  }
  active_ = std::max(0, std::min(active_, static_cast<int>(layers_.size()) - 1));
}
