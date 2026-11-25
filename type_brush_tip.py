#!/usr/bin/env python3
import json, os, urllib.request

URL = "http://127.0.0.1:13337/mcp"
OUT = "/Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/decomp_typed"

NEW = [
    ("0x1024c0b64", "__int64 __fastcall sub(PWBrushStyle *this, void *a2, void *a3)", "PWBrushStyle__ctor"),
    ("0x1024c0ea0", "__int64 __fastcall sub(PWBrushStyle *this)", "PWBrushStyle__dtor"),
    ("0x1024c0f88", "__int64 __fastcall sub(PWBrushStyle *this, void *a2)", "PWBrushStyle__clone"),
    ("0x1024ac140", "__int64 __fastcall sub(PWBrushOffscreenSet *this)", "PWBrushOffscreenSet__ctor"),
    ("0x1024ac8a4", "__int64 __fastcall sub(PWBrushOffscreenSet *this, __int64 a2, __int64 a3)", "PWBrushOffscreenSet__SetA"),
    ("0x1024ac90c", "__int64 __fastcall sub(PWBrushOffscreenSet *this, void *a2)", "PWBrushOffscreenSet__SetRect"),
    ("0x1024ac928", "__int64 __fastcall sub(PWBrushOffscreenSet *this)", "PWBrushOffscreenSet__Commit"),
    ("0x102770100", "__int64 __fastcall sub(PWVectorDraw *this)", "PWVectorDraw__ctor"),
    ("0x102770150", "__int64 __fastcall sub(PWVectorDraw *this)", "PWVectorDraw__dtor"),
]

# refresh PWBrushDraw this-type (struct now has typed pointers)
PWBD = [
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
    ("0x1024a2de4", "void __fastcall sub(PWBrushDraw *this, __int64 a2, __int64 a3, int a4, __int64 a5)", "PWBrushDraw__DrawWaterEdge"),
    ("0x1024a31a4", "void __fastcall sub(PWBrushDraw *this, void *a2, __int64 a3, int a4, int a5, __int64 a6)", "PWBrushDraw__DrawNormal"),
    ("0x1024a0874", "void __fastcall sub(PWBrushDraw *this, void *a2, void *a3, void *a4, __int64 a5, double a6)", "PWBrushDraw__DrawCore"),
    ("0x1024a07a0", "__int64 __fastcall sub(PWBrushDraw *this)", "PWBrushDraw__Setup"),
    ("0x1024a13d4", "void __fastcall sub(PWBrushDraw *this, void *a2, __int64 a3, int a4, __int64 a5, int a6, int a7, int a8)", "PWBrushDraw__ExecuteDraw"),
]


def post(sid, p):
    d = json.dumps(p).encode()
    h = {"Content-Type": "application/json", "Accept": "application/json, text/event-stream"}
    if sid: h["Mcp-Session-Id"] = sid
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

ALL = NEW + PWBD
for a, sig, n in ALL:
    r = call(sid, "set_type", {"edits": {"addr": a, "signature": sig}})
    ok = "ok" in str(r).lower() and "true" in str(r).lower()
    print("set_type", n, "ok" if ok else ("ERR " + str(r)[:120]))

r = call(sid, "rename", {"batch": {"func": [{"addr": a, "name": n} for a, _, n in ALL]}})
print("rename summary:", json.dumps(r.get("summary", {}))[:200])

call(sid, "force_recompile", {"items": [{"addr": a} for a, _, _ in ALL]})

os.makedirs(OUT, exist_ok=True)
for a, sig, n in ALL:
    r = call(sid, "decompile", {"addr": a, "include_addresses": False, "max_lines": 5000})
    code = r.get("code", "") if isinstance(r, dict) else ""
    open(os.path.join(OUT, n + ".c"), "w", encoding="utf-8").write("// %s @ %s\n%s\n" % (n, a, code))
    print("saved", n, len(code))
print("DONE")
