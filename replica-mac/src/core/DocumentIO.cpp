#include "DocumentIO.h"

#include <zlib.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <fstream>

namespace {

constexpr char kMagic[4] = {'C', 'R', 'E', 'A'};
constexpr char kEnd[4] = {'E', 'N', 'D', 'C'};
constexpr uint16_t kVersion = 0;
constexpr size_t kTileBytes = 256 * 256 * 4;
constexpr uint32_t kMaxName = 512;
constexpr uint32_t kMaxThumb = 8u << 20;

uint32_t crc32Of(const uint8_t* data, size_t size) {
  uLong c = ::crc32(0L, Z_NULL, 0);
  c = ::crc32(c, data, static_cast<uInt>(size));
  return static_cast<uint32_t>(c);
}

void put8(std::vector<uint8_t>& out, uint8_t v) { out.push_back(v); }
void put16(std::vector<uint8_t>& out, uint16_t v) {
  out.push_back(static_cast<uint8_t>(v));
  out.push_back(static_cast<uint8_t>(v >> 8));
}
void put32(std::vector<uint8_t>& out, uint32_t v) {
  for (int i = 0; i < 4; ++i) out.push_back(static_cast<uint8_t>(v >> (i * 8)));
}
void putBytes(std::vector<uint8_t>& out, const void* p, size_t n) {
  const auto* b = static_cast<const uint8_t*>(p);
  out.insert(out.end(), b, b + n);
}

struct Reader {
  const std::vector<uint8_t>& data;
  size_t pos = 0;
  bool ok = true;

  bool need(size_t n) {
    if (!ok || pos + n > data.size()) { ok = false; return false; }
    return true;
  }
  uint8_t u8() { return need(1) ? data[pos++] : 0; }
  uint16_t u16() {
    if (!need(2)) return 0;
    uint16_t v = static_cast<uint16_t>(data[pos] | (data[pos + 1] << 8));
    pos += 2;
    return v;
  }
  uint32_t u32() {
    if (!need(4)) return 0;
    uint32_t v = 0;
    for (int i = 0; i < 4; ++i) v |= static_cast<uint32_t>(data[pos + i]) << (i * 8);
    pos += 4;
    return v;
  }
  float f32() {
    uint32_t v = u32();
    float f = 0;
    std::memcpy(&f, &v, 4);
    return f;
  }
  const uint8_t* bytes(size_t n) {
    if (!need(n)) return nullptr;
    const uint8_t* p = data.data() + pos;
    pos += n;
    return p;
  }
};

bool inflateTile(const uint8_t* src, uint32_t compSize, uint8_t* dst, uint32_t rawSize) {
  uLongf out = rawSize;
  return ::uncompress(dst, &out, src, compSize) == Z_OK && out == rawSize;
}

void writeTiles(std::vector<uint8_t>& out, const TileCanvas& canvas) {
  auto keys = canvas.tileKeys();
  put32(out, static_cast<uint32_t>(keys.size()));
  for (const auto& key : keys) {
    const uint8_t* src = canvas.tilePixels(key.first, key.second);
    if (!src) continue;
    std::vector<uint8_t> comp(kTileBytes + kTileBytes / 2 + 128);
    uLongf compSize = static_cast<uLongf>(comp.size());
    if (::compress(comp.data(), &compSize, src, kTileBytes) != Z_OK) {
      put32(out, 0);  // sin compresión válida: se marca tamaño 0
      continue;
    }
    put32(out, static_cast<uint32_t>(key.first));
    put32(out, static_cast<uint32_t>(key.second));
    put32(out, static_cast<uint32_t>(kTileBytes));
    put32(out, static_cast<uint32_t>(compSize));
    put32(out, crc32Of(src, kTileBytes));
    putBytes(out, comp.data(), compSize);
  }
}

bool readTiles(Reader& r, TileCanvas& canvas, int docW, int docH) {
  uint32_t count = r.u32();
  if (!r.ok || count > 65536) return false;
  int cols = (docW + 255) / 256, rows = (docH + 255) / 256;
  std::vector<uint8_t> tile(kTileBytes);
  for (uint32_t i = 0; i < count && r.ok; ++i) {
    uint32_t tx = r.u32(), ty = r.u32(), rawSize = r.u32();
    uint32_t compSize = r.u32(), crc = r.u32();
    const uint8_t* src = r.bytes(compSize);
    if (!r.ok || !src) return false;
    if (rawSize != kTileBytes || compSize == 0 || compSize > 2 * kTileBytes) return false;
    if (static_cast<int>(tx) >= cols || static_cast<int>(ty) >= rows) return false;
    if (!inflateTile(src, compSize, tile.data(), rawSize)) return false;
    if (crc32Of(tile.data(), rawSize) != crc) return false;
    uint8_t* dst = canvas.tilePixels(static_cast<int>(tx), static_cast<int>(ty), true);
    std::memcpy(dst, tile.data(), kTileBytes);
  }
  return r.ok;
}

}  // namespace

bool saveDocument(const Document& doc, const std::string& path,
                  const std::vector<uint8_t>& thumbnailPng, std::string* error) {
  if (doc.layerCount() == 0) {
    if (error) *error = "documento sin capas";
    return false;
  }
  std::vector<uint8_t> out;
  out.reserve(1024);
  putBytes(out, kMagic, 4);
  put16(out, kVersion);
  put16(out, 0);
  put32(out, static_cast<uint32_t>(doc.width()));
  put32(out, static_cast<uint32_t>(doc.height()));
  put32(out, static_cast<uint32_t>(doc.layerCount()));
  put32(out, static_cast<uint32_t>(doc.activeIndex()));
  put32(out, static_cast<uint32_t>(thumbnailPng.size()));
  putBytes(out, thumbnailPng.data(), thumbnailPng.size());

  for (size_t i = 0; i < doc.layerCount(); ++i) {
    const Layer& layer = doc.layer(static_cast<int>(i));
    const LayerProps& props = layer.props();
    uint8_t flags = (props.visible ? 1 : 0) | (props.locked ? 2 : 0) | (layer.hasMask() ? 4 : 0);
    put8(out, static_cast<uint8_t>(layer.kind()));
    put8(out, flags);
    put8(out, static_cast<uint8_t>(props.blend));
    put8(out, 0);
    float opacity = props.opacity;
    uint32_t raw = 0;
    std::memcpy(&raw, &opacity, 4);
    put32(out, raw);
    std::string name = props.name.substr(0, kMaxName);
    put32(out, static_cast<uint32_t>(name.size()));
    putBytes(out, name.data(), name.size());
    writeTiles(out, layer.pixels());
    if (layer.hasMask()) writeTiles(out, *layer.mask());
  }
  putBytes(out, kEnd, 4);
  put32(out, crc32Of(out.data(), out.size()));

  std::string tmp = path + ".tmp";
  {
    std::ofstream file(tmp, std::ios::binary | std::ios::trunc);
    if (!file) {
      if (error) *error = "no se pudo crear el archivo";
      return false;
    }
    file.write(reinterpret_cast<const char*>(out.data()), static_cast<std::streamsize>(out.size()));
    if (!file) {
      if (error) *error = "fallo al escribir";
      return false;
    }
  }
  if (std::rename(tmp.c_str(), path.c_str()) != 0) {
    std::remove(tmp.c_str());
    if (error) *error = "no se pudo reemplazar el archivo";
    return false;
  }
  return true;
}

std::unique_ptr<Document> loadDocument(const std::string& path, std::string* error) {
  std::ifstream file(path, std::ios::binary);
  if (!file) {
    if (error) *error = "no se pudo abrir";
    return nullptr;
  }
  std::vector<uint8_t> data((std::istreambuf_iterator<char>(file)),
                            std::istreambuf_iterator<char>());
  if (data.size() < 28) {
    if (error) *error = "archivo truncado";
    return nullptr;
  }
  Reader r{data};
  const uint8_t* magic = r.bytes(4);
  if (!magic || std::memcmp(magic, kMagic, 4) != 0) {
    if (error) *error = "no es un archivo .crea";
    return nullptr;
  }
  uint16_t version = r.u16();
  r.u16();
  if (version != kVersion) {
    if (error) *error = "versión no soportada";
    return nullptr;
  }
  uint32_t w = r.u32(), h = r.u32(), layers = r.u32(), active = r.u32();
  uint32_t thumbLen = r.u32();
  if (!r.ok || w == 0 || h == 0 || layers == 0 || layers > static_cast<uint32_t>(Document::kMaxLayers) ||
      thumbLen > kMaxThumb || !r.bytes(thumbLen)) {
    if (error) *error = "cabecera inválida";
    return nullptr;
  }

  auto doc = std::make_unique<Document>(static_cast<int>(w), static_cast<int>(h), false);
  for (uint32_t i = 0; i < layers; ++i) {
    uint8_t kind = r.u8(), flags = r.u8(), blend = r.u8();
    r.u8();
    float opacity = r.f32();
    uint32_t nameLen = r.u32();
    const uint8_t* namePtr = r.bytes(nameLen);
    if (!r.ok || nameLen > kMaxName) {
      if (error) *error = "capa inválida";
      return nullptr;
    }
    auto layer = std::make_unique<Layer>(static_cast<int>(w), static_cast<int>(h),
                                         std::string(reinterpret_cast<const char*>(namePtr), nameLen),
                                         static_cast<LayerKind>(kind));
    layer->props().visible = (flags & 1) != 0;
    layer->props().locked = (flags & 2) != 0;
    layer->props().blend = static_cast<Blend>(blend);
    layer->props().opacity = std::max(0.0f, std::min(1.0f, opacity));
    if (!readTiles(r, layer->pixels(), static_cast<int>(w), static_cast<int>(h))) {
      if (error) *error = "datos de capa corruptos";
      return nullptr;
    }
    if (flags & 4) {
      layer->ensureMask();
      if (!readTiles(r, *layer->mask(), static_cast<int>(w), static_cast<int>(h))) {
        if (error) *error = "máscara corrupta";
        return nullptr;
      }
    }
    doc->insertLayer(static_cast<int>(doc->layerCount()), std::move(layer));
  }

  const uint8_t* end = r.bytes(4);
  uint32_t fileCrc = r.u32();
  if (!end || std::memcmp(end, kEnd, 4) != 0 || !r.ok) {
    if (error) *error = "final inválido";
    return nullptr;
  }
  if (crc32Of(data.data(), r.pos - 4) != fileCrc) {
    if (error) *error = "CRC del archivo no coincide";
    return nullptr;
  }
  if (doc->layerCount() == 0 || !doc->setActive(static_cast<int>(active))) doc->setActive(0);
  doc->bumpRevision();
  return doc;
}

bool peekDocumentInfo(const std::string& path, int* width, int* height, uint32_t* layers,
                      std::string* error) {
  std::ifstream file(path, std::ios::binary);
  if (!file) {
    if (error) *error = "no se pudo abrir";
    return false;
  }
  uint8_t head[24]{};
  file.read(reinterpret_cast<char*>(head), sizeof(head));
  if (file.gcount() != static_cast<std::streamsize>(sizeof(head)) ||
      std::memcmp(head, kMagic, 4) != 0) {
    if (error) *error = "cabecera inválida";
    return false;
  }
  auto u32at = [&](int off) {
    uint32_t v = 0;
    for (int i = 0; i < 4; ++i) v |= static_cast<uint32_t>(head[off + i]) << (i * 8);
    return v;
  };
  if (width) *width = static_cast<int>(u32at(8));
  if (height) *height = static_cast<int>(u32at(12));
  if (layers) *layers = u32at(16);
  return true;
}
