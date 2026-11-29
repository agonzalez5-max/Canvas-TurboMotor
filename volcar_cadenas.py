import os

import entorno

BASE = os.path.dirname(os.path.abspath(__file__))

OUT = BASE + "/cadenas.txt"
cnt = 0
with open(OUT, "w", encoding="utf-8") as f:
    for s in entorno.util.Strings():
        ea = s.ea
        txt = None
        try:
            b = entorno.bytes.get_strlit_contents(ea, -1, s.strtype)
            if b is not None:
                txt = b.decode("utf-8", "replace")
        except Exception:
            try:
                txt = str(s)
            except Exception:
                pass
        if txt is None:
            continue
        txt = txt.replace("\n", "\\n").replace("\r", "\\r").replace("\t", "\\t")
        f.write("%#x\t%s\n" % (ea, txt))
        cnt += 1
print("strings_dumped=%d" % cnt)
