#!/usr/bin/env python3
"""Declare PWBrushDraw struct in IDA local types and verify layout."""
import json, urllib.request

URL = "http://127.0.0.1:13337/mcp"

def post(sid, payload):
    data = json.dumps(payload).encode()
    h = {"Content-Type": "application/json", "Accept": "application/json, text/event-stream"}
    if sid: h["Mcp-Session-Id"] = sid
    r = urllib.request.Request(URL, data=data, headers=h, method="POST")
    with urllib.request.urlopen(r, timeout=120) as resp:
        return resp.headers.get("Mcp-Session-Id"), resp.headers.get("Content-Type",""), resp.read().decode()

def parse(ctype, body):
    if "text/event-stream" in ctype:
        msgs=[]
        for line in body.splitlines():
            if line.startswith("data:"):
                d=line[5:].strip()
                if d and d!="[DONE]":
                    try: msgs.append(json.loads(d))
                    except: pass
        return msgs
    try: return [json.loads(body)]
    except: return [{"raw":body}]

sid,ct,b = post(None, {"jsonrpc":"2.0","id":0,"method":"initialize","params":{"protocolVersion":"2025-03-26","capabilities":{},"clientInfo":{"name":"dsh-re","version":"1.0"}}})
post(sid, {"jsonrpc":"2.0","method":"notifications/initialized"})

decl = open("/Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/PWBrushDraw_clean.h").read()

# declare
sid,ct,b = post(sid, {"jsonrpc":"2.0","id":1,"method":"tools/call","params":{"name":"declare_type","arguments":{"decls":decl}}})
print("=== declare_type result ===")
print(json.dumps(parse(ct,b), indent=1)[:2000])

# verify
sid,ct,b = post(sid, {"jsonrpc":"2.0","id":2,"method":"tools/call","params":{"name":"type_inspect","arguments":{"queries":{"name":"PWBrushDraw","include_members":True,"max_members":80}}}})
print("=== type_inspect PWBrushDraw ===")
print(json.dumps(parse(ct,b), indent=1)[:6000])
