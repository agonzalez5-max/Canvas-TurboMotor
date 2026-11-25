#!/usr/bin/env python3
# app_nativa.py — Motor de lienzo nativo con interfaz completa (Tkinter).
# Ventana de escritorio real: barra de herramientas, sliders, selector de color,
# panel de capas, filtros, selección, undo/redo, guardar/cargar/exportar.
# Código propio (clean-room), mapeado a la arquitectura analizada en IDA.
#
# Ejecutar: python3 app_nativa.py

import math
import zlib
import struct
import json
import base64

# ============================== MOTOR ==============================
TILE = 256
BLEND_MODES = ["normal","multiply","screen","overlay","darken","lighten","colorDodge","colorBurn","hardLight","softLight","difference","exclusion","grayscale","erase"]

def hex_to_rgb(h):
    n = int(h.lstrip('#'), 16)
    return [(n >> 16) & 255, (n >> 8) & 255, n & 255]

def rgb_to_hex(r, g, b):
    return "#%02x%02x%02x" % (r, g, b)

def rgb_to_hsv(r, g, b):
    r, g, b = r/255, g/255, b/255
    mx, mn = max(r, g, b), min(r, g, b)
    d = mx - mn
    if d == 0:
        h = 0
    elif mx == r:
        h = 60 * (((g - b) / d) % 6)
    elif mx == g:
        h = 60 * ((b - r) / d + 2)
    else:
        h = 60 * ((r - g) / d + 4)
    s = 0 if mx == 0 else d / mx
    return [h, s, mx]

def hsv_to_rgb(h, s, v):
    h = h % 360
    c = v * s
    x = c * (1 - abs((h / 60) % 2 - 1))
    m = v - c
    if h < 60: r, g, b = c, x, 0
    elif h < 120: r, g, b = x, c, 0
    elif h < 180: r, g, b = 0, c, x
    elif h < 240: r, g, b = 0, x, c
    elif h < 300: r, g, b = x, 0, c
    else: r, g, b = c, 0, x
    return [int((r+m)*255), int((g+m)*255), int((b+m)*255)]

def blend_over(src, dst, mode):
    sr, sg, sb, sa = src[0]/255, src[1]/255, src[2]/255, src[3]/255
    dr, dg, db, da = dst[0]/255, dst[1]/255, dst[2]/255, dst[3]/255
    m = mode or "normal"
    if m == "multiply": sr, sg, sb = sr*dr, sg*dg, sb*db
    elif m == "screen": sr, sg, sb = 1-(1-sr)*(1-dr), 1-(1-sg)*(1-dg), 1-(1-sb)*(1-db)
    elif m == "overlay":
        sr = 2*sr*dr if dr < .5 else 1-2*(1-sr)*(1-dr)
        sg = 2*sg*dg if dg < .5 else 1-2*(1-sg)*(1-dg)
        sb = 2*sb*db if db < .5 else 1-2*(1-sb)*(1-db)
    elif m == "darken": sr, sg, sb = min(sr, dr), min(sg, dg), min(sb, db)
    elif m == "lighten": sr, sg, sb = max(sr, dr), max(sg, dg), max(sb, db)
    elif m == "colorDodge":
        sr = min(1, dr/(1-sr)) if sr < 1 else 1
        sg = min(1, dg/(1-sg)) if sg < 1 else 1
        sb = min(1, db/(1-sb)) if sb < 1 else 1
    elif m == "colorBurn":
        sr = 1-min(1, (1-dr)/sr) if sr > 0 else 0
        sg = 1-min(1, (1-dg)/sg) if sg > 0 else 0
        sb = 1-min(1, (1-db)/sb) if sb > 0 else 0
    elif m == "hardLight":
        sr = 2*sr*dr if sr < .5 else 1-2*(1-sr)*(1-dr)
        sg = 2*sg*dg if sg < .5 else 1-2*(1-sg)*(1-dg)
        sb = 2*sb*db if sb < .5 else 1-2*(1-sb)*(1-db)
    elif m == "softLight":
        sr = dr*(1-dr)*(2*sr-1) + dr if sr < .5 else dr + (2*sr-1)*(math.sqrt(dr)-dr)
        sg = dg*(1-dg)*(2*sg-1) + dg if sg < .5 else dg + (2*sg-1)*(math.sqrt(dg)-dg)
        sb = db*(1-db)*(2*sb-1) + db if sb < .5 else db + (2*sb-1)*(math.sqrt(db)-db)
    elif m == "difference": sr, sg, sb = abs(dr-sr), abs(dg-sg), abs(db-sb)
    elif m == "exclusion": sr, sg, sb = dr+sr-2*dr*sr, dg+sg-2*dg*sg, db+sb-2*db*sb
    elif m in ("grayscale", "luminosity"):
        g = .299*sr + .587*sg + .114*sb
        sr = sg = sb = g
    elif m == "erase":
        oa = da*(1-sa)
        return [0,0,0,0] if oa <= 0 else [int(dr*255+.5), int(dg*255+.5), int(db*255+.5), int(oa*255+.5)]
    oa = sa + da*(1-sa)
    if oa <= 0: return [0,0,0,0]
    return [int((sr*sa+dr*da*(1-sa))/oa*255+.5), int((sg*sa+dg*da*(1-sa))/oa*255+.5), int((sb*sa+db*da*(1-sa))/oa*255+.5), int(oa*255+.5)]

def tip_alpha(d, hardness):
    if d >= 1: return 0
    if d <= hardness: return 1
    t = (d - hardness) / (1 - hardness)
    return 1 - t*t*(3-2*t)

def hash01(x, y):
    n = (x*374761393 + y*668265263) & 0xFFFFFFFF
    n = (n ^ (n >> 13)) * 1274126177
    return ((n & 0xFFFFFFFF) / 4294967295)

class TiledCanvas:
    def __init__(self, w, h, name="Capa"):
        self.w, self.h, self.name = w, h, name
        self.tiles = {}          # (tx,ty) -> bytearray(TILE*TILE*4)
        self.visible = True
        self.opacity = 1.0
        self.blend = "normal"
    def get(self, x, y):
        if x < 0 or y < 0 or x >= self.w or y >= self.h: return [0,0,0,0]
        t = self.tiles.get((x//TILE, y//TILE))
        if t is None: return [0,0,0,0]
        i = ((y % TILE)*TILE + (x % TILE))*4
        return [t[i], t[i+1], t[i+2], t[i+3]]
    def set(self, x, y, rgba):
        if x < 0 or y < 0 or x >= self.w or y >= self.h: return
        key = (x//TILE, y//TILE)
        t = self.tiles.get(key)
        if t is None:
            t = bytearray(TILE*TILE*4)
            self.tiles[key] = t
        i = ((y % TILE)*TILE + (x % TILE))*4
        t[i], t[i+1], t[i+2], t[i+3] = rgba[0], rgba[1], rgba[2], rgba[3]
    def tile_count(self): return len(self.tiles)
    def stamp(self, x, y, r, hardness, opacity, color, blend, roundness=1.0, angle=0.0, texture=0.0):
        x0, x1 = math.floor(x-r), math.ceil(x+r)
        y0, y1 = math.floor(y-r), math.ceil(y+r)
        cs, sn = math.cos(angle), math.sin(angle)
        for py in range(y0, y1+1):
            for px in range(x0, x1+1):
                dx, dy = px-x, py-y
                rx = dx*cs + dy*sn
                ry = -dx*sn + dy*cs
                d = math.hypot(rx, ry/roundness) / r
                a = tip_alpha(d, hardness) * opacity
                if texture > 0:
                    a *= 1 - texture*hash01(px, py)*0.5
                if a <= 0: continue
                dst = self.get(px, py)
                self.set(px, py, blend_over([color[0], color[1], color[2], int(a*255)], dst, blend))
    def read_region(self, x, y, w, h):
        out = bytearray(w*h*4)
        for yy in range(y, y+h):
            for xx in range(x, x+w):
                p = self.get(xx, yy)
                i = ((yy-y)*w + (xx-x))*4
                out[i], out[i+1], out[i+2], out[i+3] = p
        return bytes(out)
    def write_region(self, x, y, w, h, data):
        for yy in range(h):
            for xx in range(w):
                i = (yy*w + xx)*4
                self.set(x+xx, y+yy, [data[i], data[i+1], data[i+2], data[i+3]])

class Document:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.layers = [TiledCanvas(w, h, "Fondo")]
        self.active = 0
        self.undo = UndoStack()
    @property
    def active_layer(self): return self.layers[self.active]

class Brush:
    def __init__(self):
        self.radius = 22; self.hardness = .55; self.opacity = 1.0; self.spacing = .25
        self.roundness = 1.0; self.angle = 0.0; self.texture = 0.0
        self.color = [30, 90, 220]; self.blend = "normal"
        self.size_pressure = .6; self.speed_spacing = .05

class UndoStack:
    def __init__(self): self.undo_steps, self.redo_steps, self.limit = [], [], 200
    def snapshot(self, layer, x, y, w, h):
        self.undo_steps.append((layer, x, y, w, h, layer.read_region(x, y, w, h)))
        if len(self.undo_steps) > self.limit: self.undo_steps.pop(0)
        self.redo_steps.clear()
    def undo(self):
        if not self.undo_steps: return False
        layer, x, y, w, h, data = self.undo_steps.pop()
        self.redo_steps.append((layer, x, y, w, h, layer.read_region(x, y, w, h)))
        layer.write_region(x, y, w, h, data)
        return True
    def redo(self):
        if not self.redo_steps: return False
        layer, x, y, w, h, data = self.redo_steps.pop()
        self.undo_steps.append((layer, x, y, w, h, layer.read_region(x, y, w, h)))
        layer.write_region(x, y, w, h, data)
        return True

def write_png(path, w, h, rgba):
    def chunk(t, d):
        out = struct.pack(">I", len(d)) + t + d
        out += struct.pack(">I", zlib.crc32(t + d) & 0xFFFFFFFF)
        return out
    raw = bytearray()
    for y in range(h):
        raw.append(0)
        raw.extend(rgba[y*w*4:(y+1)*w*4])
    raw = bytes(raw)
    z = zlib.compress(raw)
    png = b"\x89PNG\r\n\x1a\n"
    png += chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0))
    png += chunk(b"IDAT", z)
    png += chunk(b"IEND", b"")
    with open(path, "wb") as f: f.write(png)

class Serializer:
    @staticmethod
    def save(doc):
        data = {"w": doc.w, "h": doc.h, "active": doc.active, "layers": []}
        for l in doc.layers:
            # aplanar tiles a una imagen completa RGBA (base64)
            rgba = bytearray(doc.w*doc.h*4)
            for (tx, ty), t in l.tiles.items():
                for yy in range(TILE):
                    for xx in range(TILE):
                        gx, gy = tx*TILE+xx, ty*TILE+yy
                        if gx >= doc.w or gy >= doc.h: continue
                        i = (gy*doc.w+gx)*4
                        j = (yy*TILE+xx)*4
                        rgba[i:i+4] = t[j:j+4]
            data["layers"].append({"name": l.name, "visible": l.visible, "opacity": l.opacity,
                                   "blend": l.blend, "pixels": base64.b64encode(bytes(rgba)).decode()})
        return json.dumps(data)
    @staticmethod
    def load(json_str):
        d = json.loads(json_str)
        doc = Document(d["w"], d["h"])
        doc.layers = []
        for o in d["layers"]:
            l = TiledCanvas(d["w"], d["h"], o["name"])
            l.visible, l.opacity, l.blend = o["visible"], o["opacity"], o["blend"]
            px = base64.b64decode(o["pixels"])
            for y in range(d["h"]):
                for x in range(d["w"]):
                    i = (y*d["w"]+x)*4
                    if px[i+3] > 0:
                        l.set(x, y, [px[i], px[i+1], px[i+2], px[i+3]])
            doc.layers.append(l)
        doc.active = d.get("active", 0)
        return doc

# ============================== fuente 5x7 para texto ==============================
FONT5 = {
 'A':["01110","10001","10001","11111","10001","10001","10001"],
 'B':["11110","10001","11110","10001","10001","10001","11110"],
 'C':["01110","10001","10000","10000","10000","10001","01110"],
 'D':["11100","10010","10001","10001","10001","10010","11100"],
 'E':["11111","10000","11110","10000","10000","10000","11111"],
 'F':["11111","10000","11110","10000","10000","10000","10000"],
 'G':["01110","10001","10000","10111","10001","10001","01110"],
 'H':["10001","10001","11111","10001","10001","10001","10001"],
 'I':["11111","00100","00100","00100","00100","00100","11111"],
 'J':["00111","00010","00010","00010","00010","10010","01100"],
 'K':["10001","10010","11100","10000","11100","10010","10001"],
 'L':["10000","10000","10000","10000","10000","10000","11111"],
 'M':["10001","11011","10101","10101","10001","10001","10001"],
 'N':["10001","11001","10101","10011","10001","10001","10001"],
 'O':["01110","10001","10001","10001","10001","10001","01110"],
 'P':["11110","10001","10001","11110","10000","10000","10000"],
 'Q':["01110","10001","10001","10001","10101","10010","01101"],
 'R':["11110","10001","10001","11110","10100","10010","10001"],
 'S':["01111","10000","10000","01110","00001","00001","11110"],
 'T':["11111","00100","00100","00100","00100","00100","00100"],
 'U':["10001","10001","10001","10001","10001","10001","01110"],
 'V':["10001","10001","10001","10001","10001","01010","00100"],
 'W':["10001","10001","10001","10101","10101","10101","01010"],
 'X':["10001","10001","01010","00100","01010","10001","10001"],
 'Y':["10001","10001","01010","00100","00100","00100","00100"],
 'Z':["11111","00001","00010","00100","01000","10000","11111"],
 '0':["01110","10001","10011","10101","11001","10001","01110"],
 '1':["00100","01100","00100","00100","00100","00100","01110"],
 '2':["01110","10001","00001","00110","01000","10000","11111"],
 '3':["11110","00001","00001","01110","00001","00001","11110"],
 '4':["00010","00110","01010","10010","11111","00010","00010"],
 '5':["11111","10000","11110","00001","00001","10001","01110"],
 '6':["01110","10000","10000","11110","10001","10001","01110"],
 '7':["11111","00001","00010","00100","01000","01000","01000"],
 '8':["01110","10001","10001","01110","10001","10001","01110"],
 '9':["01110","10001","10001","01111","00001","00001","01110"],
 ' ':[ "00000"]*7, '.':["00000","00000","00000","00000","00000","00110","00110"],
 '!':["00100","00100","00100","00100","00100","00000","00100"],
}

# ============================== INTERFAZ (Tkinter) ==============================
import tkinter as tk
from tkinter import colorchooser, filedialog, messagebox, ttk

class App:
    def __init__(self, root):
        self.root = root
        root.title("Motor de lienzo (clean-room)")
        root.geometry("1280x820")
        self.doc = Document(1000, 650)
        self.brush = Brush()
        self.tool = "brush"
        self.zoom = 1.0
        self.swatches = ["#000000","#ffffff","#e6194b","#3cb44b","#ffe119","#4363d8","#f58231","#911eb4","#46f0f0","#f032e6"]
        self._last = None
        self._preview = None
        self.sel_shape = None
        self.sel_points = []
        self.sel_bbox = None
        self.build_ui()
        self.refresh()

    # ---------- construcción de la UI ----------
    def build_ui(self):
        root = self.root
        # barra de herramientas
        bar = tk.Frame(root, bd=1, relief="raised", padx=4, pady=4)
        bar.pack(side="top", fill="x")
        self.tool_btns = {}
        tools = [("brush","🖌 Pincel"),("pencil","✏ Lápiz"),("airbrush","💨 Aerógrafo"),
                 ("eraser","🧽 Borrador"),("fill","🪣 Relleno"),("watercolor","💧 Acuarela"),
                 ("spray","✨ Rociado"),("line","📏 Línea"),("gradient","🌅 Degradado"),
                 ("text","🔤 Texto"),("eyedropper","💉 Cuentagotas"),
                 ("selRect","⬜ Sel"),("selEllipse","⬭ SelE"),("selLasso","🪢 Lazo")]
        for t, label in tools:
            b = tk.Button(bar, text=label, relief="raised", command=lambda t=t: self.set_tool(t))
            b.pack(side="left", padx=1)
            self.tool_btns[t] = b
        tk.Button(bar, text="↩ Deshacer", command=self.undo).pack(side="left", padx=6)
        tk.Button(bar, text="↪ Rehacer", command=self.redo).pack(side="left")
        tk.Button(bar, text="🗑 Limpiar", command=self.clear).pack(side="left", padx=6)
        self.filter_var = tk.StringVar(value="Filtros…")
        filters = ["Desenfoque","Movimiento","Radial","Enfoque","Grises","Invertir","Umbral","Posterizar","Sepia","Ruido","Pixelado"]
        mb = tk.Menubutton(bar, text="Filtros ▾", relief="raised")
        menu = tk.Menu(mb, tearoff=0)
        for f in filters: menu.add_command(label=f, command=lambda f=f: self.apply_filter(f))
        mb["menu"] = menu
        mb.pack(side="left", padx=6)
        tk.Button(bar, text="💾 Guardar", command=self.save).pack(side="right", padx=2)
        tk.Button(bar, text="📂 Cargar", command=self.load).pack(side="right")
        tk.Button(bar, text="🖼 PNG", command=self.export).pack(side="right")
        tk.Button(bar, text="＋", command=lambda: self.set_zoom(1.2)).pack(side="right")
        tk.Button(bar, text="−", command=lambda: self.set_zoom(1/1.2)).pack(side="right")

        # panel lateral
        panel = tk.Frame(root, width=240, bd=1, relief="sunken", padx=6, pady=6)
        panel.pack(side="left", fill="y")
        panel.pack_propagate(False)

        def slider(parent, label, from_, to, init, cmd):
            f = tk.Frame(parent); f.pack(fill="x", pady=1)
            tk.Label(f, text=label, width=12, anchor="w").pack(side="left")
            s = tk.Scale(f, from_=from_, to=to, orient="horizontal", resolution=(to-from_)/100,
                         showvalue=False, command=cmd)
            s.set(init); s.pack(side="left", fill="x", expand=True)
            return s

        tk.Label(panel, text="PINCEL", font=("Helvetica", 9, "bold")).pack(anchor="w", pady=(0,3))
        self.s_size = slider(panel, "Tamaño", 1, 150, 22, lambda v: self.set_brush("radius", float(v)))
        self.s_hard = slider(panel, "Dureza", 0, 100, 55, lambda v: self.set_brush("hardness", float(v)/100))
        self.s_opac = slider(panel, "Opacidad", 1, 100, 100, lambda v: self.set_brush("opacity", float(v)/100))
        self.s_spac = slider(panel, "Espaciado", 5, 100, 25, lambda v: self.set_brush("spacing", float(v)/100))
        self.s_round= slider(panel, "Redondez", 10, 100, 100, lambda v: self.set_brush("roundness", float(v)/100))
        self.s_angle= slider(panel, "Ángulo", 0, 180, 0, lambda v: self.set_brush("angle", math.radians(float(v))))
        self.s_text = slider(panel, "Textura", 0, 100, 0, lambda v: self.set_brush("texture", float(v)/100))
        self.s_pres = slider(panel, "Presión", 0, 100, 60, lambda v: self.set_brush("size_pressure", float(v)/100))

        tk.Label(panel, text="COLOR", font=("Helvetica", 9, "bold")).pack(anchor="w", pady=(10,3))
        self.color_btn = tk.Button(panel, text="Elegir color…", command=self.pick_color)
        self.color_btn.pack(fill="x")
        self.color_btn.config(bg="#4363d8", fg="white")
        tk.Label(panel, text="Muestras").pack(anchor="w", pady=(6,2))
        sw = tk.Frame(panel); sw.pack(fill="x")
        for c in self.swatches:
            b = tk.Button(sw, bg=c, width=2, command=lambda c=c: self.set_color(c))
            b.pack(side="left", padx=1)

        tk.Label(panel, text="MEZCLA (capa)", font=("Helvetica", 9, "bold")).pack(anchor="w", pady=(10,3))
        self.blend_var = tk.StringVar(value="normal")
        tk.OptionMenu(panel, self.blend_var, *BLEND_MODES, command=lambda _: self.apply_layer_blend()).pack(fill="x")

        tk.Label(panel, text="CAPAS", font=("Helvetica", 9, "bold")).pack(anchor="w", pady=(10,3))
        self.layer_box = tk.Listbox(panel, height=6, exportselection=False)
        self.layer_box.pack(fill="x")
        self.layer_box.bind("<<ListboxSelect>>", self.on_select_layer)
        lf = tk.Frame(panel); lf.pack(fill="x", pady=4)
        tk.Button(lf, text="+", command=self.add_layer).pack(side="left")
        tk.Button(lf, text="−", command=self.del_layer).pack(side="left")
        tk.Button(lf, text="↑", command=self.up_layer).pack(side="left")
        tk.Button(lf, text="↓", command=self.down_layer).pack(side="left")
        tk.Button(lf, text="⧉", command=self.dup_layer).pack(side="left")
        self.vis_var = tk.BooleanVar(value=True)
        tk.Checkbutton(panel, text="Visible", variable=self.vis_var, command=self.toggle_visible).pack(anchor="w")
        self.opac_layer = slider(panel, "Op. capa", 0, 100, 100, lambda v: self.set_layer_opacity(float(v)/100))

        tk.Label(panel, text="SELECCIÓN", font=("Helvetica", 9, "bold")).pack(anchor="w", pady=(10,3))
        sf = tk.Frame(panel); sf.pack(fill="x")
        tk.Button(sf, text="Rellenar", command=self.sel_fill).pack(side="left", fill="x", expand=True)
        tk.Button(sf, text="Borrar", command=self.sel_delete).pack(side="left", fill="x", expand=True)
        sf2 = tk.Frame(panel); sf2.pack(fill="x", pady=2)
        tk.Button(sf2, text="Copiar a capa", command=self.sel_copy).pack(side="left", fill="x", expand=True)
        tk.Button(sf2, text="Quitar sel.", command=self.sel_clear).pack(side="left", fill="x", expand=True)

        # lienzo
        self.canvas = tk.Canvas(root, bg="#101018", cursor="crosshair")
        self.canvas.pack(side="left", fill="both", expand=True)
        self.canvas.bind("<Button-1>", self.on_down)
        self.canvas.bind("<B1-Motion>", self.on_move)
        self.canvas.bind("<ButtonRelease-1>", self.on_up)

        self.status = tk.Label(root, text="", anchor="w", bd=1, relief="sunken")
        self.status.pack(side="bottom", fill="x")

    def set_brush(self, attr, val): setattr(self.brush, attr, val)
    def set_tool(self, t):
        self.tool = t
        for k, b in self.tool_btns.items(): b.config(relief="sunken" if k == t else "raised")
        self.brush.blend = "normal"
    def set_color(self, hexc):
        self.brush.color = hex_to_rgb(hexc)
        self.color_btn.config(bg=hexc, fg="white" if sum(hex_to_rgb(hexc)) < 400 else "black")
    def pick_color(self):
        _, h = colorchooser.askcolor(color=rgb_to_hex(*self.brush.color), title="Color")
        if h: self.set_color(h)

    # ---------- capas ----------
    def add_layer(self):
        self.doc.layers.append(TiledCanvas(self.doc.w, self.doc.h, f"Capa {len(self.doc.layers)+1}"))
        self.doc.active = len(self.doc.layers)-1
        self.refresh()
    def del_layer(self):
        if len(self.doc.layers) > 1:
            self.doc.layers.pop(self.doc.active)
            self.doc.active = max(0, self.doc.active-1)
            self.refresh()
    def dup_layer(self):
        src = self.doc.active_layer
        nl = TiledCanvas(src.w, src.h, src.name+" copia")
        nl.tiles = {k: bytearray(v) for k, v in src.tiles.items()}
        nl.blend, nl.opacity = src.blend, src.opacity
        self.doc.layers.insert(self.doc.active+1, nl)
        self.doc.active += 1
        self.refresh()
    def up_layer(self):
        i = self.doc.active
        if i < len(self.doc.layers)-1:
            self.doc.layers[i], self.doc.layers[i+1] = self.doc.layers[i+1], self.doc.layers[i]
            self.doc.active = i+1; self.refresh()
    def down_layer(self):
        i = self.doc.active
        if i > 0:
            self.doc.layers[i], self.doc.layers[i-1] = self.doc.layers[i-1], self.doc.layers[i]
            self.doc.active = i-1; self.refresh()
    def on_select_layer(self, e):
        sel = self.layer_box.curselection()
        if sel: self.doc.active = sel[0]; self.refresh()
    def toggle_visible(self):
        self.doc.active_layer.visible = self.vis_var.get(); self.refresh()
    def apply_layer_blend(self):
        self.doc.active_layer.blend = self.blend_var.get(); self.refresh()
    def set_layer_opacity(self, v):
        self.doc.active_layer.opacity = v; self.refresh()

    # ---------- dibujo ----------
    def to_canvas(self, ex, ey):
        return ex/self.zoom, ey/self.zoom
    def on_down(self, e):
        x, y = self.to_canvas(e.x, e.y)
        self._last = (x, y)
        if self.tool == "eyedropper":
            p = self.doc.active_layer.get(int(x), int(y))
            if p[3] > 0: self.set_color(rgb_to_hex(p[0], p[1], p[2]))
            return
        if self.tool == "fill":
            self.flood_fill(int(x), int(y)); return
        if self.tool == "text":
            self.text_at(int(x), int(y)); return
        if self.tool in ("selRect", "selEllipse", "selLasso"):
            self.sel_shape = {"selRect":"rect","selEllipse":"ellipse","selLasso":"lasso"}[self.tool]
            self.sel_start = (x, y); self.sel_points = [(x, y)]; self.sel_bbox = [x, y, x, y]
            return
        if self.tool == "line":
            self.line_start = (x, y)
            self._preview = self.doc.active_layer.read_region(0, 0, self.doc.w, self.doc.h)
            return
        if self.tool == "gradient":
            self.grad_start = (x, y)
            self._preview = self.doc.active_layer.read_region(0, 0, self.doc.w, self.doc.h)
            return
        # pincel y derivados: snapshot de toda la capa + estampa inicial (acumula)
        self.doc.undo.snapshot(self.doc.active_layer, 0, 0, self.doc.w, self.doc.h)
        self.stamp_at(x, y, 0.8)
        self.refresh()
    def on_move(self, e):
        if self._last is None: return
        x, y = self.to_canvas(e.x, e.y)
        if self.tool in ("selRect", "selEllipse", "selLasso"):
            self.sel_points.append((x, y))
            xs = [p[0] for p in self.sel_points]; ys = [p[1] for p in self.sel_points]
            self.sel_bbox = [min(xs), min(ys), max(xs), max(ys)]
            self.refresh(); return
        if self.tool == "line":
            self.doc.active_layer.write_region(0, 0, self.doc.w, self.doc.h, self._preview)
            self.draw_line(self.line_start[0], self.line_start[1], x, y)
            self.refresh(); return
        if self.tool == "gradient":
            self.doc.active_layer.write_region(0, 0, self.doc.w, self.doc.h, self._preview)
            self.gradient(self.grad_start[0], self.grad_start[1], x, y)
            self.refresh(); return
        # pincel: acumular segmentos (sin restaurar)
        self.stroke(self._last[0], self._last[1], x, y)
        self._last = (x, y)
        self.refresh()
    def on_up(self, e):
        x, y = self.to_canvas(e.x, e.y)
        if self.tool == "line" and hasattr(self, "line_start"):
            self.doc.active_layer.write_region(0, 0, self.doc.w, self.doc.h, self._preview)
            self.doc.undo.snapshot(self.doc.active_layer, 0, 0, self.doc.w, self.doc.h)
            self.draw_line(self.line_start[0], self.line_start[1], x, y)
            self.refresh()
        self._last = None; self._preview = None

    def stamp_at(self, x, y, pressure):
        size = self.brush.radius * (1 - self.brush.size_pressure*(1-pressure))
        self.doc.active_layer.stamp(x, y, size, self.brush.hardness, self.brush.opacity,
                                    self.brush.color, self.brush.blend, self.brush.roundness,
                                    self.brush.angle, self.brush.texture)
    def stroke(self, x0, y0, x1, y1):
        seg = math.hypot(x1-x0, y1-y0)
        if seg <= 0: return
        sp = self.brush.spacing * 2 * self.brush.radius * (1 + self.brush.speed_spacing*seg)
        sp = max(1, sp)
        n = max(1, int(seg/sp))
        for i in range(n+1):
            t = i/n
            pressure = max(0.2, 1 - 0.3*min(1, seg/30))
            self.stamp_at(x0+(x1-x0)*t, y0+(y1-y0)*t, pressure)
    def draw_line(self, x0, y0, x1, y1):
        n = max(2, int(math.hypot(x1-x0, y1-y0)/max(1, self.brush.radius*0.5)))
        for i in range(n+1):
            t = i/n
            self.stamp_at(x0+(x1-x0)*t, y0+(y1-y0)*t, 0.8)
    def gradient(self, x0, y0, x1, y1):
        l = self.doc.active_layer
        dx, dy = x1-x0, y1-y0
        ln = max(1, dx*dx+dy*dy)
        c0 = self.brush.color
        c1 = [255,255,255]
        for y in range(self.doc.h):
            for x in range(self.doc.w):
                t = max(0, min(1, ((x-x0)*dx+(y-y0)*dy)/ln))
                c = [int(c0[k]+(c1[k]-c0[k])*t) for k in range(3)]
                l.set(x, y, blend_over(c+[255], l.get(x, y), "normal"))
    def flood_fill(self, x, y):
        l = self.doc.active_layer
        target = l.get(x, y)
        fill = self.brush.color + [255]
        if target == fill: return
        self.doc.undo.snapshot(l, 0, 0, self.doc.w, self.doc.h)
        q = [(x, y)]; seen = {(x, y)}
        def match(px, py):
            c = l.get(px, py)
            return all(abs(c[k]-target[k]) < 16 for k in range(4))
        while q:
            px, py = q.pop()
            if not match(px, py): continue
            l.set(px, py, fill)
            for nx, ny in ((px-1,py),(px+1,py),(px,py-1),(px,py+1)):
                if 0 <= nx < l.w and 0 <= ny < l.h and (nx, ny) not in seen:
                    seen.add((nx, ny)); q.append((nx, ny))
    def text_at(self, x, y):
        from tkinter import simpledialog
        t = simpledialog.askstring("Texto", "Texto:", parent=self.root)
        if not t: return
        l = self.doc.active_layer
        self.doc.undo.snapshot(l, 0, 0, self.doc.w, self.doc.h)
        scale = max(1, int(self.brush.radius) // 4)  # tamaño de píxel por celda
        cx = int(x)
        for ch in t.upper():
            if ch not in FONT5: cx += 6*scale; continue
            for r, row in enumerate(FONT5[ch]):
                for c, bit in enumerate(row):
                    if bit == '1':
                        for dy in range(scale):
                            for dx in range(scale):
                                l.set(cx + c*scale + dx, int(y) + r*scale + dy, self.brush.color + [255])
            cx += 6*scale
        self.refresh()

    # ---------- selección ----------
    def sel_contains(self, px, py):
        if not self.sel_bbox: return False
        x0, y0, x1, y1 = self.sel_bbox
        if self.sel_shape == "rect": return x0 <= px <= x1 and y0 <= py <= y1
        if self.sel_shape == "ellipse":
            rx, ry = max(1,(x1-x0)/2), max(1,(y1-y0)/2)
            return ((px-(x0+x1)/2)/rx)**2 + ((py-(y0+y1)/2)/ry)**2 <= 1
        if self.sel_shape == "lasso" and len(self.sel_points) > 2:
            inside = False; n = len(self.sel_points)
            for i in range(n):
                a, b = self.sel_points[i], self.sel_points[(i+1)%n]
                if (a[1] > py) != (b[1] > py) and px < (b[0]-a[0])*(py-a[1])/(b[1]-a[1])+a[0]:
                    inside = not inside
            return inside
        return False
    def sel_apply(self, fn):
        if not self.sel_bbox: return
        x0, y0, x1, y1 = [int(v) for v in self.sel_bbox]
        l = self.doc.active_layer
        self.doc.undo.snapshot(l, x0, y0, x1-x0+1, y1-y0+1)
        for yy in range(max(0,y0), min(l.h,y1+1)):
            for xx in range(max(0,x0), min(l.w,x1+1)):
                if self.sel_contains(xx, yy):
                    l.set(xx, yy, fn(l.get(xx, yy)))
        self.refresh()
    def sel_delete(self):
        self.sel_apply(lambda c: [0,0,0,0])
    def sel_fill(self):
        col = self.brush.color + [255]
        self.sel_apply(lambda c: col)
    def sel_copy(self):
        if not self.sel_bbox: return
        x0, y0, x1, y1 = [int(v) for v in self.sel_bbox]
        l = self.doc.active_layer
        nl = TiledCanvas(l.w, l.h, "Selección")
        for yy in range(max(0,y0), min(l.h,y1+1)):
            for xx in range(max(0,x0), min(l.w,x1+1)):
                if self.sel_contains(xx, yy):
                    nl.set(xx, yy, l.get(xx, yy))
        self.doc.layers.append(nl); self.doc.active = len(self.doc.layers)-1
        self.refresh()
    def sel_clear(self):
        self.sel_shape = None; self.sel_points = []; self.sel_bbox = None
        self.refresh()

    # ---------- filtros ----------
    def apply_filter(self, name):
        l = self.doc.active_layer
        self.doc.undo.snapshot(l, 0, 0, self.doc.w, self.doc.h)
        w, h = l.w, l.h
        def per_pixel(fn):
            for (tx, ty), t in l.tiles.items():
                for yy in range(TILE):
                    for xx in range(TILE):
                        gx, gy = tx*TILE+xx, ty*TILE+yy
                        if gx >= w or gy >= h: continue
                        i = (yy*TILE+xx)*4
                        r, g, b, a = t[i], t[i+1], t[i+2], t[i+3]
                        nr, ng, nb, na = fn(r, g, b, a, gx, gy)
                        t[i], t[i+1], t[i+2], t[i+3] = nr, ng, nb, na
        if name == "Grises": per_pixel(lambda r,g,b,a,x,y: ((.299*r+.587*g+.114*b,)*3 + (a,)))
        elif name == "Invertir": per_pixel(lambda r,g,b,a,x,y: (255-r, 255-g, 255-b, a))
        elif name == "Umbral": per_pixel(lambda r,g,b,a,x,y: (((255 if (.299*r+.587*g+.114*b)>127 else 0),)*3 + (a,)))
        elif name == "Posterizar": per_pixel(lambda r,g,b,a,x,y: ((r>>4)<<4, (g>>4)<<4, (b>>4)<<4, a))
        elif name == "Sepia":
            per_pixel(lambda r,g,b,a,x,y: (min(255, r*.393+g*.769+b*.189), min(255, r*.349+g*.686+b*.168), min(255, r*.272+g*.534+b*.131), a))
        elif name == "Ruido":
            import random
            per_pixel(lambda r,g,b,a,x,y: (max(0,min(255,r+random.randint(-30,30))), max(0,min(255,g+random.randint(-30,30))), max(0,min(255,b+random.randint(-30,30))), a))
        elif name == "Pixelado":
            px = max(2, w//40)
            for by in range(0, h, px):
                for bx in range(0, w, px):
                    R=G=B=A=n=0
                    for yy in range(by, min(by+px,h)):
                        for xx in range(bx, min(bx+px,w)):
                            c = l.get(xx,yy); R+=c[0]; G+=c[1]; B+=c[2]; A+=c[3]; n+=1
                    R//=n; G//=n; B//=n; A//=n
                    for yy in range(by, min(by+px,h)):
                        for xx in range(bx, min(bx+px,w)):
                            l.set(xx,yy,[R,G,B,A])
        elif name in ("Desenfoque","Movimiento","Enfoque","Radial"):
            self.box_blur(l, 2)
        self.refresh()
    def box_blur(self, l, r):
        w, h = l.w, l.h
        src = [[l.get(x, y) for x in range(w)] for y in range(h)]
        for y in range(h):
            for x in range(w):
                R=G=B=A=n=0
                for dy in range(-r, r+1):
                    for dx in range(-r, r+1):
                        nx, ny = min(w-1,max(0,x+dx)), min(h-1,max(0,y+dy))
                        c = src[ny][nx]; R+=c[0]; G+=c[1]; B+=c[2]; A+=c[3]; n+=1
                l.set(x, y, [R//n, G//n, B//n, A//n])

    # ---------- undo/redo/clear/zoom ----------
    def undo(self):
        self.doc.undo.undo(); self.refresh()
    def redo(self):
        self.doc.undo.redo(); self.refresh()
    def clear(self):
        l = self.doc.active_layer
        self.doc.undo.snapshot(l, 0, 0, l.w, l.h)
        l.tiles.clear(); self.refresh()
    def set_zoom(self, f):
        self.zoom = max(0.2, min(4, self.zoom*f))
        self.refresh()

    # ---------- persistencia ----------
    def save(self):
        p = filedialog.asksaveasfilename(defaultextension=".json", filetypes=[("Proyecto","*.json")])
        if p:
            open(p, "w").write(Serializer.save(self.doc))
    def load(self):
        p = filedialog.askopenfilename(filetypes=[("Proyecto","*.json")])
        if p:
            self.doc = Serializer.load(open(p).read()); self.refresh()
    def export(self):
        rgba = self.composite_rgba()
        write_png("dibujo.png", self.doc.w, self.doc.h, rgba)
        messagebox.showinfo("Exportar", "Guardado como dibujo.png")

    # ---------- render ----------
    def composite_rgba(self):
        w, h = self.doc.w, self.doc.h
        out = bytearray([255]*w*h*4)  # blanco opaco
        for l in self.doc.layers:
            if not l.visible: continue
            op = l.opacity
            for (tx, ty), t in l.tiles.items():
                for yy in range(TILE):
                    for xx in range(TILE):
                        gx, gy = tx*TILE+xx, ty*TILE+yy
                        if gx >= w or gy >= h: continue
                        i = (gy*w+gx)*4
                        j = (yy*TILE+xx)*4
                        src = [t[j], t[j+1], t[j+2], int(t[j+3]*op)]
                        out[i:i+4] = bytes(blend_over(src, list(out[i:i+4]), l.blend))
        return bytes(out)
    def draw_selection(self):
        if not self.sel_bbox: return
        x0, y0, x1, y1 = self.sel_bbox
        z = self.zoom
        if self.sel_shape == "rect":
            self.canvas.create_rectangle(x0*z, y0*z, x1*z, y1*z, outline="black", dash=(4,3), width=1)
        elif self.sel_shape == "ellipse":
            self.canvas.create_oval(x0*z, y0*z, x1*z, y1*z, outline="black", dash=(4,3), width=1)
        elif self.sel_shape == "lasso" and len(self.sel_points) > 1:
            pts = [c for p in self.sel_points for c in (p[0]*z, p[1]*z)]
            self.canvas.create_line(*pts, fill="black", dash=(4,3))

    def refresh(self):
        w, h = self.doc.w, self.doc.h
        rgba = self.composite_rgba()
        # construir PPM P6
        rgb = bytearray(w*h*3)
        for i in range(w*h):
            rgb[i*3] = rgba[i*4]; rgb[i*3+1] = rgba[i*4+1]; rgb[i*3+2] = rgba[i*4+2]
        ppm = b"P6\n%d %d\n255\n" % (w, h) + bytes(rgb)
        self._photo = tk.PhotoImage(data=ppm)
        self.canvas.delete("all")
        self.canvas.create_image(0, 0, image=self._photo, anchor="nw")
        # zoom (escala del lienzo)
        self.canvas.scale("all", 0, 0, self.zoom, self.zoom)
        self.draw_selection()
        # actualizar capas
        self.layer_box.delete(0, "end")
        for i, l in enumerate(self.doc.layers):
            self.layer_box.insert("end", ("● " if i == self.doc.active else "  ") + l.name)
        self.vis_var.set(self.doc.active_layer.visible)
        self.blend_var.set(self.doc.active_layer.blend)
        self.opac_layer.set(self.doc.active_layer.opacity*100)
        self.status.config(text=f"Herramienta: {self.tool} · Color: {rgb_to_hex(*self.brush.color)} · "
                                f"Baldosas: {self.doc.active_layer.tile_count()} · Zoom: {int(self.zoom*100)}% · "
                                f"Capas: {len(self.doc.layers)}")

def main():
    root = tk.Tk()
    App(root)
    root.mainloop()

if __name__ == "__main__":
    main()
