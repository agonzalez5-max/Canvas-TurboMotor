import ida_name
import ida_bytes
import idautils

OUT_DIR = "/Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re"
names_path = OUT_DIR + "/nombres.tsv"
strings_path = OUT_DIR + "/cadenas.txt"

# --- dump namelist ---
n = ida_name.get_nlist_size()
with open(names_path, "w") as f:
    for i in range(n):
        ea = ida_name.get_nlist_ea(i)
        nm = ida_name.get_nlist_name(i)
        if not nm:
            continue
        if nm.startswith("_ZTV"):
            k = "vtable"
        elif nm.startswith("_ZTI"):
            k = "rtti"
        elif nm.startswith("_ZTS"):
            k = "typeinfo_name"
        elif nm.startswith("_ZGV"):
            k = "guard"
        elif nm.startswith("_ZN") or nm.startswith("_Z"):
            k = "mangled"
        elif nm.startswith("__Z"):
            k = "mangled"
        else:
            k = "other"
        f.write("%#x\t%s\t%s\n" % (ea, k, nm))

# --- dump strings ---
cnt = 0
with open(strings_path, "w") as f:
    for s in idautils.Strings():
        ea = s.ea
        txt = None
        try:
            b = ida_bytes.get_strlit_contents(ea, -1, s.strtype)
            if b is not None:
                txt = b.decode("utf-8", "replace").replace("\n", "\\n").replace("\r", "\\r").replace("\t", "\\t")
        except Exception:
            try:
                txt = str(s)
            except Exception:
                pass
        if txt is None:
            continue
        f.write("%#x\t%s\n" % (ea, txt))
        cnt += 1

print("namelist_size=%d" % n)
print("strings_dumped=%d" % cnt)
