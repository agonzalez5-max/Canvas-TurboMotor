// BrushPresets.h — biblioteca de pinceles (clean-room) y presets del usuario.
// Los presets son datos puros del núcleo: sirven a cualquier shell (nativa o Flutter).
#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "Brush.h"

struct BrushPreset {
  std::string id;
  std::string name;
  Brush brush;
  bool user = false;
};

const std::vector<BrushPreset>& brushPresets();
const BrushPreset* brushPresetByIndex(int index);
const BrushPreset* brushPresetById(std::string_view id);

// Serialización de un pincel (clave valor; tolerante a claves ausentes).
std::string serializeBrush(const Brush& brush);
bool deserializeBrush(const std::string& text, Brush* out);

// Presets propios, persistidos fuera del documento.
class BrushPresetStore {
 public:
  explicit BrushPresetStore(std::string path = defaultPath());

  static std::string defaultPath();

  bool load(std::string* error);
  bool save(std::string* error) const;

  const std::vector<BrushPreset>& user() const { return user_; }
  BrushPreset* findUser(std::string_view id);
  // Añade copiando; devuelve el índice dentro de la lista de usuario o -1.
  int add(const std::string& name, const Brush& brush);
  bool removeAt(size_t index);
  // Lista combinada (built-ins y usuario) para la interfaz.
  std::vector<const BrushPreset*> all() const;

  static constexpr size_t kMax = 64;

 private:
  std::string path_;
  std::vector<BrushPreset> user_;
};
