import ida_bytes
import ida_segment
import idautils
import struct

TI_CLASS = 0x104d98828  # __class_type_info vptr (no base)
TI_SI = 0x104d98840      # __si_class_type_info vptr (single)
TI_VMI = 0x104d98848     # __vmi_class_type_info vptr (multiple)

OUT_DIR = "/Users/ryanthecreator/Documents/deepseek-harness/default-workspace/clip-studio-re"

# precompute executable ranges once
exec_ranges = []
for seg_ea in idautils.Segments():
    s = ida_segment.getseg(seg_ea)
    if s and (s.perm & ida_segment.SEGPERM_EXEC):
        exec_ranges.append((s.start_ea, s.end_ea))


def is_code_ptr(v):
    return any(a <= v < b for a, b in exec_ranges)


def read_qwords(ea, n):
    raw = ida_bytes.get_bytes(ea, n * 8)
    if raw is None:
        return []
    return struct.unpack("<%dQ" % n, raw)


def read_cstr(ea):
    raw = ida_bytes.get_bytes(ea, 128)
    if raw is None:
        return ""
    out = bytearray()
    for b in raw:
        if b == 0:
            break
        if b < 0x20 or b > 0x7E:
            break
        out.append(b)
    return out.decode("ascii", "replace")


def rtti_name(rtti):
    np = read_qwords(rtti + 8, 1)[0]
    return read_cstr(np) if np else ""


def walk_bases(rtti, depth=0, acc=None):
    if acc is None:
        acc = []
    if depth > 6 or rtti == 0:
        return acc
    q = read_qwords(rtti, 3)
    if not q:
        return acc
    vptr = q[0]
    if vptr == TI_SI:
        b = q[2]
        if b:
            acc.append(rtti_name(b))
            walk_bases(b, depth + 1, acc)
    elif vptr == TI_VMI:
        d = ida_bytes.get_dword(rtti + 20)
        base_count = d if d else 0
        for i in range(min(base_count, 64)):
            bb = read_qwords(rtti + 24 + i * 12, 1)
            if bb:
                acc.append(rtti_name(bb[0]))
                walk_bases(bb[0], depth + 1, acc)
    return acc


def vfuncs(vt):
    q = read_qwords(vt, 512)
    out = []
    for i in range(2, len(q)):  # skip offset-to-top, rtti ptr
        v = q[i]
        if not is_code_ptr(v):
            break
        out.append(v)
    return out


with open(OUT_DIR + "/funciones_virtuales.tsv") as f:
    lines = [ln.rstrip("\n") for ln in f if ln.strip()]

stats = {"si": 0, "vmi": 0, "class": 0, "other": 0}
with open(OUT_DIR + "/tipos.tsv", "w", encoding="utf-8") as out:
    for ln in lines:
        cls, vt_str = ln.split("\t")
        vt = int(vt_str, 16)
        q = read_qwords(vt, 2)
        rtti_ptr = q[1] if len(q) > 1 else 0
        vptr = read_qwords(rtti_ptr, 1)[0] if rtti_ptr else 0
        if vptr == TI_SI:
            stats["si"] += 1
        elif vptr == TI_VMI:
            stats["vmi"] += 1
        elif vptr == TI_CLASS:
            stats["class"] += 1
        else:
            stats["other"] += 1
        mangled = rtti_name(rtti_ptr) if rtti_ptr else ""
        bases = walk_bases(rtti_ptr) if rtti_ptr else []
        vf = vfuncs(vt)
        out.write("%s\t%s\t%s\t%d\t%s\t%s\n" % (
            cls, vt_str, "%#x" % rtti_ptr if rtti_ptr else "0",
            len(vf), ",".join(bases), ",".join("%#x" % a for a in vf)))
        out.flush()

print("processed=%d" % len(lines))
print("rtti_kind_stats=%s" % stats)
