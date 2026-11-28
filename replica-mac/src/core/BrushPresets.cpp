#include "BrushPresets.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>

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

std::string curveText(const Curve& curve) {
  std::ostringstream out;
  out << curve.count();
  for (int i = 0; i < curve.count(); ++i) out << ' ' << curve.x(i) << ',' << curve.y(i);
  return out.str();
}

bool parseCurve(const std::string& text, Curve* out) {
  std::istringstream in(text);
  int count = 0;
  if (!(in >> count)) return false;
  count = std::max(0, std::min(Curve::kPoints, count));
  out->reset();
  for (int i = 0; i < count; ++i) {
    float x = 0, y = 0;
    char comma = 0;
    if (!(in >> x >> comma >> y)) return false;
    out->setPoint(i, x, y);
  }
  return true;
}

const Curve* curveOf(const Brush& b, int which) {
  switch (which) {
    case 0: return &b.pressureSize;
    case 1: return &b.pressureOpacity;
    case 2: return &b.pressureFlow;
  }
  return nullptr;
}

Curve* curveOf(Brush& b, int which) {
  switch (which) {
    case 0: return &b.pressureSize;
    case 1: return &b.pressureOpacity;
    case 2: return &b.pressureFlow;
  }
  return nullptr;
}

float clampf(float v, float lo, float hi) { return std::max(lo, std::min(hi, v)); }

}  // namespace

const std::vector<BrushPreset>& brushPresets() {
  static const std::vector<BrushPreset> list = [] {
    const Color blue{28, 86, 214, 255};
    const Color black{20, 20, 20, 255};
    std::vector<BrushPreset> out;

    {
      Brush b = makeBrush(18.0f, 0.28f, 0.82f, 0.07f, 0.42f, Color{196, 108, 74, 255});
      b.sizePressure = 0.55f;
      b.opacityPressure = 0.35f;
      b.taperIn = 12.0f;
      b.taperOut = 28.0f;
      out.push_back({"redondo-suave", "Redondo suave", b, false});
    }
    {
      Brush b = makeBrush(22.0f, 0.90f, 1.0f, 0.055f, 0.20f, Color{32, 28, 24, 255});
      b.tip = TipShape::Square;
      b.roundness = 0.72f;
      b.grain = 0.10f;
      b.sizePressure = 0.50f;
      b.opacityPressure = 0.40f;
      b.taperIn = 6.0f;
      b.taperOut = 14.0f;
      b.stabilizeHold = 0.30f;
      out.push_back({"gouache-plano", "Gouache plano", b, false});
    }
    {
      Brush b = makeBrush(26.0f, 0.70f, 0.92f, 0.05f, 0.26f, Color{122, 78, 48, 255});
      b.tip = TipShape::Chalk;
      b.tipTexture = 0.62f;
      b.grain = 0.30f;
      b.scatter = 0.035f;
      b.angleJitter = 0.12f;
      b.roundness = 0.65f;
      b.sizePressure = 0.45f;
      b.opacityPressure = 0.30f;
      out.push_back({"oleo-cerdas", "Óleo con cerdas", b, false});
    }
    {
      Brush b = makeBrush(20.0f, 0.30f, 0.36f, 0.04f, 0.38f, Color{88, 152, 198, 255});
      b.wetness = 0.52f;
      b.buildup = true;
      b.flow = 0.42f;
      b.tip = TipShape::Chalk;
      b.tipTexture = 0.28f;
      b.grain = 0.20f;
      b.sizePressure = 0.35f;
      b.opacityPressure = 0.25f;
      out.push_back({"acuarela-humeda", "Acuarela húmeda", b, false});
    }
    {
      Brush b = makeBrush(24.0f, 0.35f, 0.95f, 0.035f, 0.45f, Color{150, 150, 150, 255});
      b.mode = Blend::Smudge;
      b.smudgePickup = 0.62f;
      b.sizePressure = 0.25f;
      out.push_back({"mezclador", "Mezclador de color", b, false});
    }
    {
      Brush b = makeBrush(18.0f, 0.55f, 1.0f, 0.10f, 0.35f, blue);
      b.sizePressure = 0.6f;
      b.opacityPressure = 0.5f;
      b.pressureSize.set({{0.0f, 0.25f}, {0.5f, 0.72f}, {1.0f, 1.0f}});
      b.pressureOpacity.set({{0.0f, 0.35f}, {1.0f, 1.0f}});
      b.taperIn = 8.0f;
      b.taperOut = 24.0f;
      b.stabilizeHold = 0.35f;
      out.push_back({"pincel", "Pincel", b, false});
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
      out.push_back({"lapiz", "Lápiz", b, false});
    }
    {
      Brush b = makeBrush(60.0f, 0.15f, 0.9f, 0.04f, 0.25f, blue);
      b.flow = 0.10f;
      b.buildup = true;
      b.flowTime = true;
      b.flowRate = 48.0f;
      b.velocitySize = 0.10f;
      b.pressureFlow.set({{0.0f, 0.30f}, {1.0f, 1.0f}});
      out.push_back({"aerografo", "Aerógrafo", b, false});
    }
    {
      Brush b = makeBrush(16.0f, 0.82f, 0.95f, 0.045f, 0.22f, Color{44, 34, 26, 255});
      b.tip = TipShape::Chalk;
      b.tipTexture = 0.42f;
      b.grain = 0.26f;
      b.stabilizeHold = 0.45f;
      b.scatter = 0.025f;
      b.angleJitter = 0.05f;
      b.roundness = 0.8f;
      b.sizePressure = 0.45f;
      b.opacityPressure = 0.25f;
      out.push_back({"tiza", "Tiza", b, false});
    }
    {
      Brush b = makeBrush(40.0f, 0.40f, 0.85f, 0.15f, 0.30f, Color{214, 62, 168, 255});
      b.flow = 0.8f;
      b.tip = TipShape::Spray;
      b.tipTexture = 0.9f;
      b.scatter = 0.5f;
      out.push_back({"rociado", "Rociado", b, false});
    }
    {
      Brush b = makeBrush(22.0f, 0.48f, 0.42f, 0.04f, 0.38f, Color{46, 120, 196, 255});
      b.flow = 0.34f;
      b.wetness = 0.34f;
      b.buildup = true;
      b.tip = TipShape::Chalk;
      b.tipTexture = 0.22f;
      b.grain = 0.18f;
      b.stabilizeHold = 0.35f;
      b.roundness = 0.95f;
      b.sizePressure = 0.35f;
      b.opacityPressure = 0.30f;
      out.push_back({"acuarela", "Acuarela", b, false});
    }
    {
      Brush b = makeBrush(20.0f, 0.38f, 0.9f, 0.035f, 0.42f, Color{150, 150, 150, 255});
      b.mode = Blend::Smudge;
      b.smudgePickup = 0.40f;
      b.sizePressure = 0.25f;
      b.stabilizeHold = 0.30f;
      out.push_back({"dedo", "Dedo", b, false});
    }
    {
      Brush b = makeBrush(26.0f, 0.20f, 1.0f, 0.06f, 0.30f, black);
      b.mode = Blend::Erase;
      out.push_back({"borrador-suave", "Borrador suave", b, false});
    }
    {
      Brush b = makeBrush(12.0f, 0.95f, 1.0f, 0.06f, 0.15f, black);
      b.mode = Blend::Erase;
      out.push_back({"borrador-duro", "Borrador duro", b, false});
    }
    return out;
  }();
  return list;
}

const BrushPreset* brushPresetByIndex(int index) {
  const auto& list = brushPresets();
  if (index < 0 || index >= static_cast<int>(list.size())) return nullptr;
  return &list[static_cast<size_t>(index)];
}

const BrushPreset* brushPresetById(std::string_view id) {
  for (const auto& preset : brushPresets())
    if (preset.id == id) return &preset;
  return nullptr;
}

std::string serializeBrush(const Brush& b) {
  std::ostringstream o;
  o.setf(std::ios::fixed);
  o.precision(6);
  o << "radius " << b.radius << "\nminRadius " << b.minRadius << "\nhardness " << b.hardness
    << "\nopacity " << b.opacity << "\nflow " << b.flow << "\nspacing " << b.spacing
    << "\nsmoothing " << b.smoothing << "\nsizePressure " << b.sizePressure
    << "\nopacityPressure " << b.opacityPressure << "\ntiltSize " << b.tiltSize
    << "\nangle " << b.angle << "\nroundness " << b.roundness << "\njitter " << b.jitter
    << "\ntaperIn " << b.taperIn << "\ntaperOut " << b.taperOut
    << "\ntip " << static_cast<int>(b.tip) << "\ntipTexture " << b.tipTexture
    << "\nvelocitySize " << b.velocitySize << "\nvelocitySpacing " << b.velocitySpacing
    << "\nangleJitter " << b.angleJitter << "\nscatter " << b.scatter
    << "\nbuildup " << (b.buildup ? 1 : 0) << "\nflowTime " << (b.flowTime ? 1 : 0)
    << "\nflowRate " << b.flowRate << "\nsmudgePickup " << b.smudgePickup
    << "\nwetness " << b.wetness << "\ngrain " << b.grain
    << "\nstabilizeHold " << b.stabilizeHold << "\nmode " << static_cast<int>(b.mode)
    << "\nangleFollowsDirection " << (b.angleFollowsDirection ? 1 : 0)
    << "\ncolor " << static_cast<int>(b.color.r) << ' ' << static_cast<int>(b.color.g) << ' '
    << static_cast<int>(b.color.b) << ' ' << static_cast<int>(b.color.a);
  for (int i = 0; i < 3; ++i) o << "\ncurve" << i << ' ' << curveText(*curveOf(b, i));
  return o.str();
}

bool deserializeBrush(const std::string& text, Brush* out) {
  if (!out) return false;
  Brush b;
  std::istringstream in(text);
  std::string line;
  bool any = false;
  while (std::getline(in, line)) {
    std::istringstream ls(line);
    std::string key;
    if (!(ls >> key)) continue;
    any = true;
    if (key == "color") {
      int r = 0, g = 0, bl = 0, a = 255;
      if (ls >> r >> g >> bl >> a) b.color = Color{uint8_t(clampf(r, 0, 255)),
                                                   uint8_t(clampf(g, 0, 255)),
                                                   uint8_t(clampf(bl, 0, 255)),
                                                   uint8_t(clampf(a, 0, 255))};
    } else if (key.rfind("curve", 0) == 0 && key.size() == 6) {
      int which = key[5] - '0';
      Curve* c = curveOf(b, which);
      std::string rest;
      std::getline(ls, rest);
      if (c && !rest.empty()) parseCurve(rest, c);
    } else {
      float v = 0;
      if (!(ls >> v)) continue;
      if (key == "radius") b.radius = clampf(v, 0.2f, 4000.0f);
      else if (key == "minRadius") b.minRadius = clampf(v, 0.0f, 4000.0f);
      else if (key == "hardness") b.hardness = clampf(v, 0.0f, 1.0f);
      else if (key == "opacity") b.opacity = clampf(v, 0.01f, 1.0f);
      else if (key == "flow") b.flow = clampf(v, 0.02f, 1.0f);
      else if (key == "spacing") b.spacing = clampf(v, 0.01f, 1.0f);
      else if (key == "smoothing") b.smoothing = clampf(v, 0.0f, 0.95f);
      else if (key == "sizePressure") b.sizePressure = clampf(v, 0.0f, 1.0f);
      else if (key == "opacityPressure") b.opacityPressure = clampf(v, 0.0f, 1.0f);
      else if (key == "tiltSize") b.tiltSize = clampf(v, 0.0f, 1.0f);
      else if (key == "angle") b.angle = clampf(v, -50.0f, 50.0f);
      else if (key == "roundness") b.roundness = clampf(v, 0.05f, 1.0f);
      else if (key == "jitter") b.jitter = clampf(v, 0.0f, 1.0f);
      else if (key == "taperIn") b.taperIn = clampf(v, 0.0f, 4000.0f);
      else if (key == "taperOut") b.taperOut = clampf(v, 0.0f, 4000.0f);
      else if (key == "tip") b.tip = static_cast<TipShape>(std::max(0, std::min(3, (int)v)));
      else if (key == "tipTexture") b.tipTexture = clampf(v, 0.0f, 1.0f);
      else if (key == "velocitySize") b.velocitySize = clampf(v, 0.0f, 1.0f);
      else if (key == "velocitySpacing") b.velocitySpacing = clampf(v, 0.0f, 1.0f);
      else if (key == "angleJitter") b.angleJitter = clampf(v, 0.0f, 3.2f);
      else if (key == "scatter") b.scatter = clampf(v, 0.0f, 1.0f);
      else if (key == "buildup") b.buildup = v > 0.5f;
      else if (key == "flowTime") b.flowTime = v > 0.5f;
      else if (key == "flowRate") b.flowRate = clampf(v, 4.0f, 240.0f);
      else if (key == "smudgePickup") b.smudgePickup = clampf(v, 0.0f, 1.0f);
      else if (key == "wetness") b.wetness = clampf(v, 0.0f, 1.0f);
      else if (key == "grain") b.grain = clampf(v, 0.0f, 1.0f);
      else if (key == "stabilizeHold") b.stabilizeHold = clampf(v, 0.0f, 1.0f);
      else if (key == "mode") b.mode = static_cast<Blend>(std::max(0, std::min(5, (int)v)));
      else if (key == "angleFollowsDirection") b.angleFollowsDirection = v > 0.5f;
    }
  }
  if (!any) return false;
  b.minRadius = std::min(b.minRadius, b.radius);
  *out = b;
  return true;
}

BrushPresetStore::BrushPresetStore(std::string path) : path_(std::move(path)) {}

std::string BrushPresetStore::defaultPath() {
  const char* home = std::getenv("HOME");
  std::string base = home ? home : ".";
  return base + "/Library/Application Support/ReplicaCSP/pinceles.txt";
}

bool BrushPresetStore::load(std::string* error) {
  user_.clear();
  std::ifstream in(path_);
  if (!in) return true;  // sin archivo: lista vacía
  std::string line;
  while (std::getline(in, line)) {
    if (line.rfind("P ", 0) == 0) {
      if (user_.size() >= kMax) break;
      user_.push_back({line.substr(2), "Preset", Brush{}, true});
    } else if (!user_.empty() && line.rfind("N ", 0) == 0) {
      user_.back().name = line.substr(2);
    } else if (!user_.empty() && line.rfind("b.", 0) == 0) {
      // Se acumulan y se aplican al final del bloque.
    }
  }
  // Segunda pasada: bloques de pincel.
  in.clear();
  in.seekg(0);
  size_t index = 0;
  std::string brushText;
  auto flushBrush = [&] {
    if (index > 0 && index <= user_.size() && !brushText.empty()) {
      Brush b;
      if (!deserializeBrush(brushText, &b)) user_.erase(user_.begin() + index - 1), --index;
      else user_[index - 1].brush = b;
    }
    brushText.clear();
  };
  while (std::getline(in, line)) {
    if (line.rfind("P ", 0) == 0) {
      flushBrush();
      ++index;
    } else if (line.rfind("b.", 0) == 0) {
      brushText += line.substr(2) + "\n";
    }
  }
  flushBrush();
  for (auto& preset : user_)
    if (preset.name.empty()) preset.name = "Preset";
  if (error) error->clear();
  return true;
}

bool BrushPresetStore::save(std::string* error) const {
  std::string dir;
  size_t slash = path_.find_last_of('/');
  if (slash != std::string::npos) dir = path_.substr(0, slash);
  if (!dir.empty()) {
    std::string cmd = "mkdir -p '" + dir + "'";
    if (std::system(cmd.c_str()) != 0 && error) *error = "no se pudo crear la carpeta";
  }
  std::ofstream out(path_, std::ios::trunc);
  if (!out) {
    if (error) *error = "no se pudo escribir " + path_;
    return false;
  }
  out << "version 1\n";
  for (const auto& preset : user_) {
    out << "P " << preset.id << "\nN " << preset.name << "\n";
    std::istringstream lines(serializeBrush(preset.brush));
    std::string line;
    while (std::getline(lines, line)) out << "b." << line << "\n";
  }
  return true;
}

BrushPreset* BrushPresetStore::findUser(std::string_view id) {
  for (auto& preset : user_)
    if (preset.id == id) return &preset;
  return nullptr;
}

int BrushPresetStore::add(const std::string& name, const Brush& brush) {
  if (user_.size() >= kMax) return -1;
  size_t next = 1;
  for (const auto& preset : user_) {
    if (preset.id.size() > 1 && preset.id[0] == 'u') {
      int n = std::atoi(preset.id.c_str() + 1);
      if (n >= (int)next) next = (size_t)n + 1;
    }
  }
  BrushPreset preset;
  preset.id = "u" + std::to_string(next);
  preset.name = name.empty() ? "Preset" : name;
  preset.brush = brush;
  preset.user = true;
  user_.push_back(preset);
  return static_cast<int>(user_.size() - 1);
}

bool BrushPresetStore::removeAt(size_t index) {
  if (index >= user_.size()) return false;
  user_.erase(user_.begin() + static_cast<long>(index));
  return true;
}

std::vector<const BrushPreset*> BrushPresetStore::all() const {
  std::vector<const BrushPreset*> out;
  for (const auto& preset : brushPresets()) out.push_back(&preset);
  for (const auto& preset : user_) out.push_back(&preset);
  return out;
}
