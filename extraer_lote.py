#!/usr/bin/env python3
"""Batch decompile a list of functions via ida-pro-mcp and save pseudocode.

Reads a TSV: <label>\t<addr-or-name>  (one per line, '#' comments allowed).
Writes extractos_crudos/<sanitized-label>.c
"""
import json
import os
import sys
import urllib.request

URL = "http://127.0.0.1:13337/mcp"
OUTDIR = "/Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/decomp"


def post(session_id, payload):
    data = json.dumps(payload).encode("utf-8")
    headers = {"Content-Type": "application/json",
               "Accept": "application/json, text/event-stream"}
    if session_id:
        headers["Mcp-Session-Id"] = session_id
    req = urllib.request.Request(URL, data=data, headers=headers, method="POST")
    with urllib.request.urlopen(req, timeout=180) as resp:
        new_session = resp.headers.get("Mcp-Session-Id")
        body = resp.read().decode("utf-8", "replace")
        ctype = resp.headers.get("Content-Type", "")
        return new_session, ctype, body


def parse_body(ctype, body):
    if "text/event-stream" in ctype:
        msgs = []
        for line in body.splitlines():
            if line.startswith("data:"):
                d = line[5:].strip()
                if d and d != "[DONE]":
                    try:
                        msgs.append(json.loads(d))
                    except Exception:
                        pass
        return msgs
    try:
        return [json.loads(body)]
    except Exception:
        return [{"raw": body}]


def tool_result(msg):
    r = msg.get("result", {})
    if isinstance(r, dict) and "structuredContent" in r:
        return r["structuredContent"]
    if isinstance(r, dict) and "content" in r and r["content"]:
        c = r["content"][0]
        if isinstance(c, dict) and c.get("type") == "text":
            try:
                return json.loads(c["text"])
            except Exception:
                return c["text"]
    return r


def main():
    os.makedirs(OUTDIR, exist_ok=True)
    items = []
    with open(sys.argv[1]) as f:
        for ln in f:
            ln = ln.rstrip("\n")
            if not ln.strip() or ln.lstrip().startswith("#"):
                continue
            parts = ln.split("\t")
            label = parts[0].strip()
            addr = parts[1].strip() if len(parts) > 1 else parts[0].strip()
            items.append((label, addr))

    # handshake
    sid, ctype, body = post(None, {"jsonrpc": "2.0", "id": 0, "method": "initialize",
                                   "params": {"protocolVersion": "2025-03-26",
                                              "capabilities": {},
                                              "clientInfo": {"name": "dsh-re", "version": "1.0"}}})
    post(sid, {"jsonrpc": "2.0", "method": "notifications/initialized"})

    for i, (label, addr) in enumerate(items):
        payload = {"jsonrpc": "2.0", "id": 2, "method": "tools/call",
                   "params": {"name": "decompile",
                              "arguments": {"addr": addr, "include_addresses": False,
                                            "max_lines": 5000}}}
        _, ctype, body = post(sid, payload)
        msgs = parse_body(ctype, body)
        code = ""
        err = ""
        if msgs:
            r = tool_result(msgs[0])
            if isinstance(r, dict):
                code = r.get("code", "")
                err = r.get("error", "")
                if r.get("truncated"):
                    err += " [TRUNCATED]"
            else:
                err = "unexpected: %s" % str(r)[:200]
            if msgs[0].get("error"):
                err = json.dumps(msgs[0]["error"])
        safe = "".join(c if c.isalnum() or c in "._- " else "_" for c in label).strip().replace(" ", "_")
        path = os.path.join(OUTDIR, safe + ".c")
        header = "// label: %s\n// addr: %s\n// vfunc_source: decompile\n" % (label, addr)
        if err:
            header += "// ERROR: %s\n" % err
        with open(path, "w", encoding="utf-8") as out:
            out.write(header + code + "\n")
        print("%02d/%02d %s -> %s (%d chars)%s" % (i + 1, len(items), addr, safe, len(code),
                                                   (" ERR:" + err) if err else ""))

    print("done")


if __name__ == "__main__":
    main()
