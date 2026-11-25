// brush_engine.cpp — prototipo educativo (clean-room) que prueba los conceptos
// extraídos de CLIP STUDIO PAINT vía IDA Pro.
//
// Mapeo conceptual → clase analizada:
//   Canvas  (lienzo por baldosas 256px)        ~ PWCanvas + tileado
//   Tile                                        ~ PWBrushOffscreenSet (slot/buffer)
//   Brush (punta con dureza)                    ~ PWBrushStyle
//   stamp() (estampa "dab")                     ~ PWBrushDraw
//   stroke() (colocar estampas con espaciado)   ~ PWBrushPlot / PWBrushToolStroke
//   Dynamics (presión/velocidad → tamaño/opac.) ~ PWBrushParameterEffector
//   blend() (normal/multiply/grayscale)         ~ PWBrushComposite / PWCompositeGray
//   UndoStack (comando + región)                ~ PWDoCommand / PWUndoModel
//
// Sin dependencias externas: escribe PNG con deflate "stored" (sin compresión).

#include <cstdint>
#include <cstring>
#include <cmath>
#include <vector>
#include <map>
#include <array>
#include <string>
#include <fstream>
#include <algorithm>
#include <cstdio>

// ============================== tipos básicos ==============================

struct Vec2 { double x = 0, y = 0; };

struct Color {  // RGBA 8 bits (alfa recta)
    uint8_t r = 0, g = 0, b = 0, a = 0;
};

enum BlendMode { BLEND_NORMAL = 0, BLEND_MULTIPLY = 1, BLEND_GRAYSCALE = 2 };

// ============================== escritor PNG ==============================

static uint32_t g_crc[256];
static bool g_crcInit = false;

static void crcInit() {
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t c = i;
        for (int k = 0; k < 8; k++) c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
        g_crc[i] = c;
    }
    g_crcInit = true;
}

static uint32_t crc32(const uint8_t* d, size_t n) {
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i = 0; i < n; i++) c = g_crc[(c ^ d[i]) & 0xFF] ^ (c >> 8);
    return c ^ 0xFFFFFFFFu;
}

static uint32_t adler32(const uint8_t* d, size_t n) {
    uint32_t a = 1, b = 0;
    for (size_t i = 0; i < n; i++) { a = (a + d[i]) % 65521; b = (b + a) % 65521; }
    return (b << 16) | a;
}

static void putBE(std::vector<uint8_t>& v, uint32_t x) {
    v.push_back((uint8_t)(x >> 24));
    v.push_back((uint8_t)(x >> 16));
    v.push_back((uint8_t)(x >> 8));
    v.push_back((uint8_t)(x));
}

// Escribe un PNG RGBA (top-down). w,h = dimensiones. rgba = w*h*4.
static void writePng(const std::string& path, int w, int h, const uint8_t* rgba) {
    if (!g_crcInit) crcInit();

    // ---- raw: cada scanline con byte de filtro 0 (None) ----
    std::vector<uint8_t> raw;
    raw.reserve((size_t)h * (w * 4 + 1));
    for (int y = 0; y < h; y++) {
        raw.push_back(0);
        for (int x = 0; x < w; x++) {
            const uint8_t* p = rgba + ((size_t)y * w + x) * 4;
            raw.push_back(p[0]); raw.push_back(p[1]); raw.push_back(p[2]); raw.push_back(p[3]);
        }
    }

    // ---- zlib: header 0x78 0x01 + bloques "stored" + adler32 ----
    std::vector<uint8_t> z;
    z.push_back(0x78); z.push_back(0x01);
    size_t off = 0;
    while (off < raw.size()) {
        size_t len = std::min<size_t>(raw.size() - off, 65535u);
        bool fin = (off + len == raw.size());
        z.push_back(fin ? 1 : 0);
        uint16_t l = (uint16_t)len, nl = (uint16_t)(~l);
        z.push_back((uint8_t)(l & 0xFF)); z.push_back((uint8_t)(l >> 8));
        z.push_back((uint8_t)(nl & 0xFF)); z.push_back((uint8_t)(nl >> 8));
        z.insert(z.end(), raw.begin() + off, raw.begin() + off + len);
        off += len;
    }
    putBE(z, adler32(raw.data(), raw.size()));

    // ---- chunks ----
    std::vector<uint8_t> out;
    const uint8_t sig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    out.insert(out.end(), sig, sig + 8);

    auto chunk = [&](const char t[4], const std::vector<uint8_t>& data) {
        putBE(out, (uint32_t)data.size());
        uint8_t crcbuf[4] = {(uint8_t)t[0], (uint8_t)t[1], (uint8_t)t[2], (uint8_t)t[3]};
        out.insert(out.end(), crcbuf, crcbuf + 4);
        out.insert(out.end(), data.begin(), data.end());
        // CRC sobre type + data
        std::vector<uint8_t> forCrc;
        forCrc.insert(forCrc.end(), crcbuf, crcbuf + 4);
        forCrc.insert(forCrc.end(), data.begin(), data.end());
        putBE(out, crc32(forCrc.data(), forCrc.size()));
    };

    std::vector<uint8_t> ihdr;
    putBE(ihdr, (uint32_t)w); putBE(ihdr, (uint32_t)h);
    ihdr.push_back(8);  // bit depth
    ihdr.push_back(6);  // color type: RGBA
    ihdr.push_back(0); ihdr.push_back(0); ihdr.push_back(0);
    chunk("IHDR", ihdr);
    chunk("IDAT", z);
    chunk("IEND", {});

    std::ofstream f(path, std::ios::binary);
    f.write((const char*)out.data(), out.size());
}

// ============================== lienzo por baldosas ==============================

static constexpr int TILE = 256;  // baldosa 256×256 (como en el plan)

struct Tile {
    std::array<uint8_t, TILE * TILE * 4> px{};  // RGBA, inicializado en transparente
};

struct Canvas {
    int w, h;
    std::map<std::pair<int,int>, Tile> tiles;

    Canvas(int w_, int h_) : w(w_), h(h_) {}

    // Lee un píxel (0,0,0,0 si la baldosa no existe).
    Color get(int x, int y) const {
        if (x < 0 || y < 0 || x >= w || y >= h) return {};
        int tx = x / TILE, ty = y / TILE;
        auto it = tiles.find({tx, ty});
        if (it == tiles.end()) return {};
        const uint8_t* p = &it->second.px[((y % TILE) * TILE + (x % TILE)) * 4];
        return {p[0], p[1], p[2], p[3]};
    }

    // Escribe un píxel (crea la baldosa si no existe).
    void set(int x, int y, Color c) {
        if (x < 0 || y < 0 || x >= w || y >= h) return;
        int tx = x / TILE, ty = y / TILE;
        Tile& t = tiles[{tx, ty}];
        uint8_t* p = &t.px[((y % TILE) * TILE + (x % TILE)) * 4];
        p[0] = c.r; p[1] = c.g; p[2] = c.b; p[3] = c.a;
    }

    // Vuelca el lienzo completo a un buffer RGBA top-down.
    void toRGBA(std::vector<uint8_t>& out) const {
        out.assign((size_t)w * h * 4, 255);  // fondo blanco
        for (const auto& kv : tiles) {
            int tx = kv.first.first, ty = kv.first.second;
            for (int yy = 0; yy < TILE; yy++) {
                for (int xx = 0; xx < TILE; xx++) {
                    int gx = tx * TILE + xx, gy = ty * TILE + yy;
                    if (gx >= w || gy >= h) continue;
                    const uint8_t* s = &kv.second.px[(yy * TILE + xx) * 4];
                    uint8_t* d = &out[((size_t)gy * w + gx) * 4];
                    // composición source-over sobre blanco
                    float sa = s[3] / 255.0f;
                    float da = 1.0f;  // fondo blanco opaco
                    float oa = sa + da * (1 - sa);
                    if (oa > 0) {
                        d[0] = (uint8_t)((s[0] * sa + 255.0f * da * (1 - sa)) / oa + 0.5f);
                        d[1] = (uint8_t)((s[1] * sa + 255.0f * da * (1 - sa)) / oa + 0.5f);
                        d[2] = (uint8_t)((s[2] * sa + 255.0f * da * (1 - sa)) / oa + 0.5f);
                    }
                    d[3] = 255;
                }
            }
        }
    }

    int tileCount() const { return (int)tiles.size(); }
};

// ============================== mezcla (blend) ==============================

// Mezcla src (float 0..1, alfa recta) sobre dst y escribe en dst.
static void blendPixel(Color& dst, float sr, float sg, float sb, float sa, BlendMode mode) {
    float dr = dst.r / 255.0f, dg = dst.g / 255.0f, db = dst.b / 255.0f, da = dst.a / 255.0f;

    if (mode == BLEND_MULTIPLY) {
        // "multiply": src*dst, luego composición
        sr = sr * dr; sg = sg * dg; sb = sb * db;
    } else if (mode == BLEND_GRAYSCALE) {
        float g = 0.299f * sr + 0.587f * sg + 0.114f * sb;
        sr = sg = sb = g;
    }
    // source-over (alfa recta)
    float oa = sa + da * (1 - sa);
    if (oa <= 0) { dst = {}; return; }
    float r = (sr * sa + dr * da * (1 - sa)) / oa;
    float g = (sg * sa + dg * da * (1 - sa)) / oa;
    float b = (sb * sa + db * da * (1 - sa)) / oa;
    dst.r = (uint8_t)(r * 255 + 0.5f);
    dst.g = (uint8_t)(g * 255 + 0.5f);
    dst.b = (uint8_t)(b * 255 + 0.5f);
    dst.a = (uint8_t)(oa * 255 + 0.5f);
}

// ============================== pincel y dinámica ==============================

struct Brush {
    double radius = 20;     // radio base (px)
    double hardness = 0.6;  // 0..1 (núcleo duro)
    double opacity = 1.0;   // 0..1
    double spacing = 0.25;  // fracción del diámetro entre estampas
    Color color{0, 0, 255, 255};
    BlendMode mode = BLEND_NORMAL;
};

// Dinámica: presión y velocidad modulan tamaño/opacidad/espaciado.
struct Dynamics {
    double sizePressure = 0.6;     // cuánto crece el tamaño con la presión
    double opacityPressure = 0.5;  // cuánto baja la opacidad con menos presión
    double speedSpacing = 0.05;    // extra de espaciado por velocidad (px)
};

// Perfil de la punta (dureza): núcleo duro + caída suave.
static double tipAlpha(double d, double hardness) {
    if (d >= 1.0) return 0.0;
    if (d <= hardness) return 1.0;
    double t = (d - hardness) / (1.0 - hardness);
    return 1.0 - t * t * (3.0 - 2.0 * t);  // smoothstep
}

// Estampa la punta en (x,y) con tamaño y presión dadas (~ PWBrushDraw).
static void stamp(Canvas& cv, const Brush& b, const Dynamics& dyn, double x, double y,
                  double pressure, double size, long& placed) {
    double r = size;
    int x0 = (int)std::floor(x - r), x1 = (int)std::ceil(x + r);
    int y0 = (int)std::floor(y - r), y1 = (int)std::ceil(y + r);
    double op = b.opacity * (1.0 - dyn.opacityPressure * (1.0 - pressure));
    for (int py = y0; py <= y1; py++) {
        for (int px = x0; px <= x1; px++) {
            double dx = px - x, dy = py - y;
            double d = std::sqrt(dx * dx + dy * dy) / r;
            double a = tipAlpha(d, b.hardness) * op;
            if (a <= 0) continue;
            Color dst = cv.get(px, py);
            blendPixel(dst, b.color.r / 255.0f, b.color.g / 255.0f, b.color.b / 255.0f, a, b.mode);
            cv.set(px, py, dst);
        }
    }
    placed++;
}

// ============================== trazo (stroke) ==============================

struct StrokePoint { Vec2 p; double pressure; };

// Coloca estampas a lo largo de la polilínea con espaciado adaptativo (~ PWBrushPlot).
static long stroke(Canvas& cv, const Brush& b, const Dynamics& dyn,
                   const std::vector<StrokePoint>& pts) {
    long placed = 0;
    if (pts.size() < 2) return 0;
    // estampa inicial en el primer punto
    double p0 = pts[0].pressure;
    stamp(cv, b, dyn, pts[0].p.x, pts[0].p.y, p0,
          b.radius * (1.0 - dyn.sizePressure * (1.0 - p0)), placed);
    double since = 0.0;  // distancia acumulada desde la última estampa
    for (size_t i = 1; i < pts.size(); i++) {
        Vec2 a = pts[i - 1].p, c = pts[i].p;
        double dx = c.x - a.x, dy = c.y - a.y;
        double seg = std::sqrt(dx * dx + dy * dy);
        if (seg <= 0) continue;
        double vel = seg;  // velocidad ~ longitud del segmento (paso constante)
        double sp = b.spacing * (2.0 * b.radius) * (1.0 + dyn.speedSpacing * vel);
        if (sp < 1.0) sp = 1.0;
        double t = 0.0;
        while (t < 1.0) {
            double step = (sp - since) / seg;  // cuánto avanzar para completar una estampa
            if (step <= 0) step = 0;
            double t2 = t + step;
            if (t2 > 1.0) { since += (1.0 - t) * seg; break; }
            t = t2;
            Vec2 pos{a.x + dx * t, a.y + dy * t};
            double press = pts[i - 1].pressure + (pts[i].pressure - pts[i - 1].pressure) * t;
            double size = b.radius * (1.0 - dyn.sizePressure * (1.0 - press));
            stamp(cv, b, dyn, pos.x, pos.y, press, size, placed);
            since = 0.0;
        }
    }
    return placed;
}

// ============================== undo (comando + región) ==============================

struct UndoStep {
    int x, y, w, h;
    std::vector<uint8_t> before;  // RGBA del rectángulo
};

struct UndoStack {
    std::vector<UndoStep> steps;
    int limit = 200;

    void snapshot(Canvas& cv, int x, int y, int w, int h) {
        UndoStep s{x, y, w, h, {}};
        s.before.reserve((size_t)w * h * 4);
        for (int yy = y; yy < y + h; yy++)
            for (int xx = x; xx < x + w; xx++) {
                Color c = cv.get(xx, yy);
                s.before.push_back(c.r); s.before.push_back(c.g); s.before.push_back(c.b); s.before.push_back(c.a);
            }
        steps.push_back(std::move(s));
        if ((int)steps.size() > limit) steps.erase(steps.begin());
    }

    bool undo(Canvas& cv) {
        if (steps.empty()) return false;
        UndoStep& s = steps.back();
        size_t k = 0;
        for (int yy = s.y; yy < s.y + s.h; yy++)
            for (int xx = s.x; xx < s.x + s.w; xx++) {
                cv.set(xx, yy, {s.before[k], s.before[k+1], s.before[k+2], s.before[k+3]});
                k += 4;
            }
        steps.pop_back();
        return true;
    }
};

// ============================== main: caso de prueba ==============================

int main() {
    const int W = 800, H = 600;
    Canvas cv(W, H);
    UndoStack undo;

    // --- trazo 1: pincel azul, onda, presión senoidal (normal) ---
    {
        Brush b; b.radius = 22; b.hardness = 0.55; b.opacity = 1.0; b.spacing = 0.25;
        b.color = {30, 90, 220, 255}; b.mode = BLEND_NORMAL;
        Dynamics d;
        std::vector<StrokePoint> pts;
        for (int i = 0; i <= 200; i++) {
            double t = i / 200.0;
            pts.push_back({ {60 + t * 680, 180 + 90 * std::sin(t * 4.0 * 3.14159)}, 0.3 + 0.7 * std::fabs(std::sin(t * 4.0 * 3.14159)) });
        }
        int x = 40, y = 90, w = 720, h = 180;  // región de undo
        undo.snapshot(cv, x, y, w, h);
        long n = stroke(cv, b, d, pts);
        printf("trazo 1 (normal, dinámica presión): %ld estampas\n", n);
    }

    // --- trazo 2: pincel rojo, arco, modo multiply ---
    {
        Brush b; b.radius = 30; b.hardness = 0.35; b.opacity = 0.7; b.spacing = 0.15;
        b.color = {220, 40, 40, 255}; b.mode = BLEND_MULTIPLY;
        Dynamics d;
        std::vector<StrokePoint> pts;
        for (int i = 0; i <= 120; i++) {
            double t = i / 120.0;
            pts.push_back({ {150 + 500 * t, 460 - 220 * std::sin(t * 3.14159)}, 0.5 });
        }
        int x = 130, y = 220, w = 540, h = 260;
        undo.snapshot(cv, x, y, w, h);
        long n = stroke(cv, b, d, pts);
        printf("trazo 2 (multiply): %ld estampas\n", n);
    }

    // --- trazo 3: pincel verde oscuro, espiral corta, modo grayscale ---
    {
        Brush b; b.radius = 14; b.hardness = 0.8; b.opacity = 0.9; b.spacing = 0.3;
        b.color = {0, 180, 80, 255}; b.mode = BLEND_GRAYSCALE;
        Dynamics d;
        std::vector<StrokePoint> pts;
        for (int i = 0; i <= 150; i++) {
            double t = i / 150.0;
            double ang = t * 6.0 * 3.14159;
            double rr = 15 + 55 * t;
            pts.push_back({ {400 + rr * std::cos(ang), 430 + rr * std::sin(ang)}, 0.7 });
        }
        undo.snapshot(cv, 330, 360, 140, 140);
        long n = stroke(cv, b, d, pts);
        printf("trazo 3 (grayscale): %ld estampas\n", n);
    }

    // --- prueba de undo: deshacer el trazo 2 (multiply) ---
    bool u = undo.undo(cv);
    printf("undo del trazo 2: %s (pasos restantes: %zu)\n", u ? "ok" : "falló", undo.steps.size());

    // --- salida PNG ---
    std::vector<uint8_t> rgba;
    cv.toRGBA(rgba);
    writePng("test.png", W, H, rgba.data());

    printf("lienzo: %dx%d, baldosas usadas: %d (tamaño %dpx)\n", W, H, cv.tileCount(), TILE);
    printf("salida: test.png\n");
    return 0;
}
