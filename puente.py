#!/usr/bin/env python3
"""Cliente HTTP mínimo del servicio de análisis (peticiones por stream).

Usage:
  python3 puente.py tools/list
  python3 puente.py tools/call '{"name":"get_metadata","arguments":{}}'
  python3 puente.py tools/call '{"name":"decompile_function","arguments":{"address":"0x..."}}'
"""
import json
import sys
import urllib.request
import urllib.error

URL = "http://127.0.0.1:13337/mcp"


def post(session_id, payload):
    data = json.dumps(payload).encode("utf-8")
    headers = {
        "Content-Type": "application/json",
        "Accept": "application/json, text/event-stream",
    }
    if session_id:
        headers["Mcp-Session-Id"] = session_id
    req = urllib.request.Request(URL, data=data, headers=headers, method="POST")
    with urllib.request.urlopen(req, timeout=120) as resp:
        new_session = resp.headers.get("Mcp-Session-Id")
        body = resp.read().decode("utf-8", "replace")
        ctype = resp.headers.get("Content-Type", "")
        return new_session, ctype, body


def parse_body(ctype, body):
    """Return a list of JSON-RPC message objects from JSON or SSE body."""
    if "text/event-stream" in ctype:
        messages = []
        for line in body.splitlines():
            if line.startswith("data:"):
                data = line[5:].strip()
                if data and data != "[DONE]":
                    try:
                        messages.append(json.loads(data))
                    except json.JSONDecodeError:
                        pass
        return messages
    try:
        return [json.loads(body)]
    except json.JSONDecodeError:
        return [{"raw": body}]


def main():
    method = sys.argv[1]
    if method == "tools/list":
        payload = {"jsonrpc": "2.0", "id": 1, "method": "tools/list"}
    elif method == "tools/call":
        payload = {"jsonrpc": "2.0", "id": 2, "method": "tools/call",
                   "params": json.loads(sys.argv[2])}
    else:
        print("unknown method", method, file=sys.stderr)
        sys.exit(2)

    # initialize
    init_payload = {
        "jsonrpc": "2.0", "id": 0, "method": "initialize",
        "params": {"protocolVersion": "2025-03-26", "capabilities": {},
                   "clientInfo": {"name": "dsh-re", "version": "1.0"}},
    }
    session_id, ctype, body = post(None, init_payload)
    # initialized notification
    post(session_id, {"jsonrpc": "2.0", "method": "notifications/initialized"})

    _, ctype, body = post(session_id, payload)
    msgs = parse_body(ctype, body)
    print(json.dumps(msgs, indent=2, ensure_ascii=False))


if __name__ == "__main__":
    main()
