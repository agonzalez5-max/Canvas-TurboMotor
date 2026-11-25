#!/usr/bin/env python3
"""Apply PWBrushDraw* this-type + rename to all PWBrushDraw methods, then re-decompile."""
import json, os, urllib.request

URL = "http://127.0.0.1:13337/mcp"
OUT = "/Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/decomp_typed"

# (addr, signature, new_name)
METHODS = [
    ("0x1024a045c", "__int64 __fastcall sub(PWBrushDraw *this)", "PWBrushDraw__ctor"),
    ("0x1024a05d8", "__int64 __fastcall sub(PWBrushDraw *this)", "PWBrushDraw__dtor"),
    ("0x1024a06b4", "__int64 __fastcall sub(PWBrushDraw *this, __int64 a2, __int64 a3)", "PWBrushDraw__SetupAndDraw"),
    ("0x1024a2b24", "__int64 __fastcall sub(PWBrushDraw *this, __int64 a2, int a3, void *a4)", "PWBrushDraw__GetTipParams"),
    ("0x1024a2c08", "__int64 __fastcall sub(PWBrushDraw *this, __int64 a2, double *a3)", "PWBrushDraw__ComputeOpacity"),
    ("0x1024a2cd0", "__int64 __fastcall sub(PWBrushDraw *this, __int64 a2, __int64 a3, __int64 a4, __int64 a5, __int64 a6)", "PWBrushDraw__Draw"),
    ("0x1024a3628", "double __fastcall sub(PWBrushDraw *this, void *a2, int a3, double a4, double a5)", "PWBrushDraw__MeasureDistance"),
    ("0x1024a36ec", "__int64 __fastcall sub(PWBrushDraw *this, double *a2)", "PWBrushDraw__PlotEllipse"),
    ("0x1024a3884", "__int64 __fastcall sub(PWBrushDraw *this, double a2, double a3, double a4, double a5)", "PWBrushDraw__ClipTest"),
    ("0x1024a39a4", "__int64 __fastcall sub(PWBrushDraw *this, void *a2, __int64 *a3)", "PWBrushDraw__InitFromStroke"),
    ("0x1024a3dc0", "__int64 __fastcall sub(PWBrushDraw *this)", "PWBrushDraw__BuildPath"),
    ("0x1024a3e68", "__int64 __fastcall sub(PWBrushDraw *this, void *a2, __int64 *a3, void *a4)", "PWBrushDraw__DrawStroke"),
]


def post(sid, p):
    d = json.dumps(p).encode()
    h = {"Content-Type": "application/json", "Accept": "application/json, text/event-stream"}
    if sid:
        h["Mcp-Session-Id"] = sid
    r = urllib.request.Request(URL, data=d, headers=h, method="POST")
    with urllib.request.urlopen(r, timeout=180) as resp:
        return resp.headers.get("Mcp-Session-Id"), resp.headers.get("Content-Type", ""), resp.read().decode()


def parse(ct, b):
    if "text/event-stream" in ct:
        return [json.loads(l[5:].strip()) for l in b.splitlines() if l.startswith("data:") and l[5:].strip() and l[5:].strip() != "[DONE]"]
    return [json.loads(b)]


def call(sid, tool, args):
    _, ct, b = post(sid, {"jsonrpc": "2.0", "id": 99, "method": "tools/call", "params": {"name": tool, "arguments": args}})
    m = parse(ct, b)
    r = m[0].get("result", {}) if m else {}
    return r.get("structuredContent") or (r.get("content", [{}])[0].get("text") if r.get("content") else r)


sid, _, _ = post(None, {"jsonrpc": "2.0", "id": 0, "method": "initialize", "params": {"protocolVersion": "2025-03-26", "capabilities": {}, "clientInfo": {"name": "dsh-re", "version": "1.0"}}})
post(sid, {"jsonrpc": "2.0", "method": "notifications/initialized"})

# 1. set types
print("== set_type ==")
for addr, sig, name in METHODS:
    r = call(sid, "set_type", {"edits": {"addr": addr, "signature": sig}})
    print("  set_type", addr, r)

# 2. rename
print("== rename ==")
r = call(sid, "rename", {"batch": {"func": [{"addr": a, "name": n} for a, _, n in METHODS]}})
print(json.dumps(r)[:2000])

# 3. force recompile
print("== force_recompile ==")
r = call(sid, "force_recompile", {"items": [{"addr": a} for a, _, _ in METHODS]})
print(json.dumps(r)[:500])

# 4. re-decompile into OUT
os.makedirs(OUT, exist_ok=True)
print("== decompile ==")
for addr, sig, name in METHODS:
    r = call(sid, "decompile", {"addr": addr, "include_addresses": False, "max_lines": 5000})
    if isinstance(r, dict):
        code = r.get("code", "")
    else:
        try:
            code = json.loads(r).get("code", "")
        except Exception:
            code = str(r)
    with open(os.path.join(OUT, name + ".c"), "w", encoding="utf-8") as f:
        f.write("// %s @ %s\n%s\n" % (name, addr, code))
    print("  saved", name, len(code), "chars")
print("DONE")
