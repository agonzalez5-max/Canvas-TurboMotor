import ida_typeinf

til = ida_typeinf.get_idati()
decl = open("/Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re/PWBrushDraw_clean.h").read()

tif = ida_typeinf.tinfo_t()
name = ida_typeinf.parse_decl(tif, til, decl, ida_typeinf.PT_TYP | ida_typeinf.PT_SIL)
print("parse_decl name =", name)

if tif.is_struct():
    udt = ida_typeinf.udt_type_data_t()
    if tif.get_udt_details(udt):
        print("size =", udt.size())
        m = udt[0]
        for i in range(udt.size()):
            try:
                m = udt[i]
            except Exception:
                break
            print("  off=0x%x size=%d name=%s" % (m.offset // 8, m.size // 8, m.name))
