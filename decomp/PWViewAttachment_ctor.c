// label: PWViewAttachment_ctor
// addr: 0x1021d3014
// vfunc_source: decompile
double __fastcall sub_1021D3014(__int64 *a1)
{
  _QWORD *v2; // x20
  __int64 v3; // x8
  double result; // d0
  __int64 v5; // [xsp+0h] [xbp-30h] BYREF
  __int64 v6; // [xsp+8h] [xbp-28h] BYREF

  v2 = operator new(__sz: 0x38u);
  sub_10208D388(a1: v2);
  v2[5] = 0;
  v2[6] = 0;
  *v2 = off_104A35CD8;
  v3 = a1[1];
  v5 = *a1;
  v6 = v3;
  if ( v3 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v3 + 8), 1u, memory_order_relaxed);
  sub_1021D30BC(a1: v2, a2: &v5);
  *(_QWORD *)&result = sub_10001022C(a1: &v6).n128_u64[0];
  return result;
}
