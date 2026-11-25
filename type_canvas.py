#!/usr/bin/env python3
import json, os, urllib.request
URL = "http://127.0.0.1:13337/mcp"
OUT = "/Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/decomp_typed"

CTORS = [
    ("0x10290fb78", "__int64 __fastcall sub(PWCanvasModel *this, __int64 a2, void *a3, __int64 a4)", "PWCanvasModel__ctor"),
    ("0x10297b724", "__int64 __fastcall sub(PWCanvasOpenGLView *this, int a2)", "PWCanvasOpenGLView__ctor"),
    ("0x1029998ac", "__int64 __fastcall sub(PWCanvasView *this)", "PWCanvasView__ctor"),
    ("0x1028f31f8", "__int64 __fastcall sub(PWCanvasController *this)", "PWCanvasController__ctor"),
    ("0x1024e6ec4", "__int64 __fastcall sub(PWCanvas *this, void *a2, void *a3)", "PWCanvas__ctor"),
    ("0x102f34328", "__int64 __fastcall sub(PWCanvasNode *this, void *a2, void *a3)", "PWCanvasNode__ctor"),
    ("0x102f23a54", "__int64 __fastcall sub(PWCanvasItemBase *this, void *a2, void *a3, __int64 a4, __int64 a5, int a6)", "PWCanvasItemBase__ctor"),
    ("0x1020127e8", "__int64 __fastcall sub(PW3DCOpenGLRenderer *this, void *a2)", "PW3DCOpenGLRenderer__ctor"),
    ("0x102013e84", "__int64 __fastcall sub(PW3DCOpenGLRenderingManager *this, void *a2)", "PW3DCOpenGLRenderingManager__ctor"),
    ("0x1020121cc", "__int64 __fastcall sub(PW3DCOpenGLBufferManager *this)", "PW3DCOpenGLBufferManager__ctor"),
    ("0x102012930", "__int64 __fastcall sub(PW3DCOpenGLRenderer *this)", "PW3DCOpenGLRenderer__Begin"),
    ("0x102012948", "__int64 __fastcall sub(PW3DCOpenGLRenderer *this)", "PW3DCOpenGLRenderer__Setup"),
    ("0x10201296c", "void __fastcall sub(PW3DCOpenGLRenderer *this)", "PW3DCOpenGLRenderer__Finish"),
    ("0x1020129f8", "__int64 __fastcall sub(PW3DCOpenGLRenderer *this)", "PW3DCOpenGLRenderer__GetCtx"),
    ("0x102012c84", "void __fastcall sub(PW3DCOpenGLRenderer *this, void *a2)", "PW3DCOpenGLRenderer__DrawMesh"),
    ("0x102013fc8", "__int64 __fastcall sub(PW3DCOpenGLRenderingManager *this, void *a2)", "PW3DCOpenGLRenderingManager__GetRenderer"),
    ("0x102014098", "__int64 __fastcall sub(PW3DCOpenGLRenderingManager *this)", "PW3DCOpenGLRenderingManager__Render"),
    ("0x10297de18", "__int64 __fastcall sub(PWCanvasOpenGLView *this, __int64 a2)", "PWCanvasOpenGLView__Draw"),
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

# declare structs
decl = open("canvas_types.h").read()
r = call(sid, "declare_type", {"decls": decl})
print("declare:", "ERR" if "Failed" in str(r) else "ok")

for a, sig, n in CTORS:
    r = call(sid, "set_type", {"edits": {"addr": a, "signature": sig}})
    ok = "true" in str(r).lower() and "ok" in str(r).lower()
    print("set_type", n, "ok" if ok else ("ERR " + str(r)[:100]))

call(sid, "rename", {"batch": {"func": [{"addr": a, "name": n} for a, _, n in CTORS]}})
call(sid, "force_recompile", {"items": [{"addr": a} for a, _, _ in CTORS]})

os.makedirs(OUT, exist_ok=True)
for a, sig, n in CTORS:
    r = call(sid, "decompile", {"addr": a, "include_addresses": False, "max_lines": 5000})
    code = r.get("code", "") if isinstance(r, dict) else ""
    open(os.path.join(OUT, n + ".c"), "w", encoding="utf-8").write("// %s @ %s\n%s\n" % (n, a, code))
    print("saved", n, len(code))
print("DONE")
