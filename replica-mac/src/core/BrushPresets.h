// BrushPresets.h — biblioteca base de pinceles (clean-room).
// Los presets son datos puros del núcleo: sirven a cualquier shell (nativa o Flutter).
#pragma once

#include <vector>

#include "Brush.h"

struct BrushPreset {
  const char* id;
  const char* name;
  Brush brush;
};

const std::vector<BrushPreset>& brushPresets();
const BrushPreset* brushPresetByIndex(int index);
const BrushPreset* brushPresetById(const char* id);
