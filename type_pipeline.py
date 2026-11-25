#!/usr/bin/env python3
import json, os, urllib.request
URL = "http://127.0.0.1:13337/mcp"
OUT = "/Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/decomp_typed"

ITEMS = [
    ("0x1028eb960", "__int64 __fastcall sub(PWBrushToolStroke *this)", "PWBrushToolStroke__ctor"),
    ("0x1028f1fd8", "__int64 __fastcall sub(PWBrushVelocityMeasure *this)", "PWBrushVelocityMeasure__ctor"),
    ("0x1028ee0d0", "__int64 __fastcall sub(PWBrushTrackingCollect *this)", "PWBrushTrackingCollect__ctor"),
    ("0x102888390", "__int64 __fastcall sub(PWBrushTool *this, int a2)", "PWBrushTool__ctor"),
    ("0x1028eec00", "__int64 __fastcall sub(PWBrushTrackingTool *this)", "PWBrushTrackingTool__ctor"),
    ("0x102888750", "void __fastcall sub(PWBrushTool *this, void *a2, void *a3)", "PWBrushTool__OnEvent"),
    ("0x10288d650", "__int64 __fastcall sub(PWBrushTool *this, void *a2)", "PWBrushTool__OnEvent2"),
    ("0x10288fa08", "void __fastcall sub(PWBrushTool *this, void *a2, void *a3)", "PWBrushTool__OnEvent3"),
    ("0x1028eed5c", "double __fastcall sub(PWBrushTrackingTool *this, void *a2, void *a3)", "PWBrushTrackingTool__OnStroke"),
    ("0x1028ef000", "double __fastcall sub(PWBrushTrackingTool *this, __int64 *a2)", "PWBrushTrackingTool__OnStroke2"),
    ("0x1028ef1d8", "void __fastcall sub(PWBrushTrackingTool *this, void *a2, void *a3)", "PWBrushTrackingTool__OnStroke3"),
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

for a, sig, n in ITEMS:
    r = call(sid, "set_type", {"edits": {"addr": a, "signature": sig}})
    ok = "true" in str(r).lower() and "ok" in str(r).lower()
    print("set_type", n, "ok" if ok else ("ERR " + str(r)[:100]))

call(sid, "rename", {"batch": {"func": [{"addr": a, "name": n} for a, _, n in ITEMS]}})
call(sid, "force_recompile", {"items": [{"addr": a} for a, _, _ in ITEMS]})

os.makedirs(OUT, exist_ok=True)
for a, sig, n in ITEMS:
    r = call(sid, "decompile", {"addr": a, "include_addresses": False, "max_lines": 5000})
    code = r.get("code", "") if isinstance(r, dict) else ""
    open(os.path.join(OUT, n + ".c"), "w", encoding="utf-8").write("// %s @ %s\n%s\n" % (n, a, code))
    print("saved", n, len(code))
print("DONE")
