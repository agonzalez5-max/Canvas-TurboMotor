import os

import entorno

BASE = os.path.dirname(os.path.abspath(__file__))

til = entorno.tipo.get_idati()
decl = open(BASE + "/BrushDraw_clean.h").read()

tif = entorno.tipo.tinfo_t()
name = entorno.tipo.parse_decl(tif, til, decl, entorno.tipo.PT_TYP | entorno.tipo.PT_SIL)
print("parse_decl name =", name)

if tif.is_struct():
    udt = entorno.tipo.udt_type_data_t()
    if tif.get_udt_details(udt):
        print("size =", udt.size())
        m = udt[0]
        for i in range(udt.size()):
            try:
                m = udt[i]
            except Exception:
                break
            print("  off=0x%x size=%d name=%s" % (m.offset // 8, m.size // 8, m.name))
