#include "BrushPresets.h"

#include <cstring>

namespace {

Brush makeBrush(float radius, float hardness, float opacity, float spacing, float smoothing,
                Color color) {
  Brush b;
  b.radius = radius;
  b.hardness = hardness;
  b.opacity = opacity;
  b.spacing = spacing;
  b.smoothing = smoothing;
  b.color = color;
  return b;
}

std::vector<BrushPreset> build() {
  const Color blue{28, 86, 214, 255};
  const Color black{20, 20, 20, 255};
  std::vector<BrushPreset> list;

  {
    Brush b = makeBrush(18.0f, 0.55f, 1.0f, 0.10f, 0.35f, blue);
    b.sizePressure = 0.6f;
    b.opacityPressure = 0.5f;
    b.pressureSize.set({{0.0f, 0.25f}, {0.5f, 0.72f}, {1.0f, 1.0f}});
    b.pressureOpacity.set({{0.0f, 0.35f}, {1.0f, 1.0f}});
    b.taperIn = 8.0f;
    b.taperOut = 24.0f;
    b.stabilizeHold = 0.35f;
    list.push_back({"pincel", "Pincel", b});
  }
  {
    Brush b = makeBrush(3.0f, 0.98f, 1.0f, 0.05f, 0.08f, black);
    b.minRadius = 0.3f;
    b.sizePressure = 0.25f;
    b.opacityPressure = 0.0f;
    b.tip = TipShape::Square;
    b.roundness = 0.55f;
    b.grain = 0.14f;
    b.stabilizeHold = 0.55f;
    list.push_back({"lapiz", "Lápiz", b});
  }
  {
    Brush b = makeBrush(60.0f, 0.15f, 0.9f, 0.04f, 0.25f, blue);
    b.flow = 0.10f;
    b.buildup = true;
    b.flowTime = true;
    b.flowRate = 48.0f;
    b.velocitySize = 0.10f;
    b.pressureFlow.set({{0.0f, 0.30f}, {1.0f, 1.0f}});
    list.push_back({"aerografo", "Aerógrafo", b});
  }
  {
    Brush b = makeBrush(24.0f, 0.70f, 0.9f, 0.09f, 0.20f, Color{40, 30, 24, 255});
    b.tip = TipShape::Chalk;
    b.tipTexture = 0.70f;
    b.grain = 0.50f;
    b.stabilizeHold = 0.40f;
    b.scatter = 0.08f;
    b.angleJitter = 0.12f;
    b.sizePressure = 0.5f;
    list.push_back({"tiza", "Tiza", b});
  }
  {
    Brush b = makeBrush(40.0f, 0.40f, 0.85f, 0.15f, 0.30f, Color{214, 62, 168, 255});
    b.flow = 0.8f;
    b.tip = TipShape::Spray;
    b.tipTexture = 0.8f;
    b.scatter = 0.5f;
    list.push_back({"rociado", "Rociado", b});
  }
  {
    Brush b = makeBrush(34.0f, 0.30f, 0.55f, 0.05f, 0.35f, Color{46, 120, 196, 255});
    b.flow = 0.55f;
    b.wetness = 0.65f;
    b.buildup = true;
    b.tip = TipShape::Chalk;
    b.tipTexture = 0.45f;
    b.grain = 0.38f;
    b.stabilizeHold = 0.30f;
    b.roundness = 0.85f;
    b.sizePressure = 0.4f;
    b.opacityPressure = 0.35f;
    list.push_back({"acuarela", "Acuarela", b});
  }
  {
    Brush b = makeBrush(30.0f, 0.15f, 1.0f, 0.03f, 0.30f, Color{150, 150, 150, 255});
    b.mode = Blend::Smudge;
    b.smudgePickup = 0.85f;
    b.sizePressure = 0.3f;
    list.push_back({"dedo", "Dedo", b});
  }
  {
    Brush b = makeBrush(26.0f, 0.20f, 1.0f, 0.06f, 0.30f, black);
    b.mode = Blend::Erase;
    list.push_back({"borrador-suave", "Borrador suave", b});
  }
  {
    Brush b = makeBrush(12.0f, 0.95f, 1.0f, 0.06f, 0.15f, black);
    b.mode = Blend::Erase;
    list.push_back({"borrador-duro", "Borrador duro", b});
  }
  return list;
}

}  // namespace

const std::vector<BrushPreset>& brushPresets() {
  static const std::vector<BrushPreset> list = build();
  return list;
}

const BrushPreset* brushPresetByIndex(int index) {
  const auto& list = brushPresets();
  if (index < 0 || index >= static_cast<int>(list.size())) return nullptr;
  return &list[static_cast<size_t>(index)];
}

const BrushPreset* brushPresetById(const char* id) {
  if (!id) return nullptr;
  for (const auto& preset : brushPresets())
    if (std::strcmp(preset.id, id) == 0) return &preset;
  return nullptr;
}
