// Document.h — documento con pila ordenada de capas (mapeo: PWDocument + PWLayerManager).
// La composición es por región y en espacio lineal; nunca copia el documento entero.
#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Layer.h"
#include "Types.h"

class Document {
 public:
  static constexpr int kMaxLayers = 64;

  explicit Document(int w, int h, bool withLayer = true);
  Document(const Document&) = delete;
  Document& operator=(const Document&) = delete;

  int width() const { return w_; }
  int height() const { return h_; }
  RectI bounds() const { return RectI{0, 0, w_, h_}; }

  size_t layerCount() const { return layers_.size(); }
  bool empty() const { return layers_.empty(); }
  Layer& layer(int index);
  const Layer& layer(int index) const;

  int activeIndex() const { return active_; }
  Layer* active();
  const Layer* active() const;
  bool setActive(int index);

  // Inserta por encima de la activa y la selecciona. Devuelve la capa creada.
  Layer* addLayer(LayerKind kind = LayerKind::Raster, std::string name = {});
  void insertLayer(int index, std::unique_ptr<Layer> layer);
  std::unique_ptr<Layer> takeLayer(int index);

  // Cambia el tamaño del lienzo sin tocar las capas (el llamador las recorta).
  void resizeCanvas(int w, int h);

  bool moveLayer(int from, int to);
  std::unique_ptr<Layer> duplicateLayer(int index);

  void composite(RectI region, uint8_t* dst, int dstWidth, Color bg) const;
  // Color compuesto de un píxel (alfa 0 fuera del documento).
  Color colorAt(int x, int y) const;
  Color colorAtRange(int x, int y, int first, int last) const;

  // Cambia cuando cambian estructura o propiedades; las capas aportan su revisión.
  // Cambia sólo al alterar la pila de capas (no con el trazo): sirve para invalidar cachés.
  uint64_t structureRevision() const { return structure_; }
  uint64_t revision() const;
  uint64_t revisionOf(int index) const;
  // Revisión de un rango de capas [first, last), para cachés por partición.
  uint64_t revisionRange(int first, int last) const;
  void bumpRevision() { ++structure_; }

  static std::string nextName(LayerKind kind, size_t ordinal);

 private:
  void fixActive();

  int w_ = 1, h_ = 1;
  std::vector<std::unique_ptr<Layer>> layers_;  // índice 0 = fondo
  int active_ = 0;
  uint64_t structure_ = 1;
};
