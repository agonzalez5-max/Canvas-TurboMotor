// label: PWBrushFixedSpray_ctor
// addr: 0x1024aa914
// vfunc_source: decompile
__int64 __fastcall sub_1024AA914(__int64 a1, __int64 *x1_0, __int64 *a3, int a4)
{
  __int64 v5; // x8
  __int64 v6; // x8
  __int64 v8; // [xsp+0h] [xbp-40h] BYREF
  __int64 v9; // [xsp+8h] [xbp-38h] BYREF
  __int64 a2; // [xsp+10h] [xbp-30h] BYREF
  __int64 v11; // [xsp+18h] [xbp-28h] BYREF

  v5 = x1_0[1];
  a2 = *x1_0;
  v11 = v5;
  if ( v5 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v5 + 8), 1u, memory_order_relaxed);
  v6 = a3[1];
  v8 = *a3;
  v9 = v6;
  if ( v6 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v6 + 8), 1u, memory_order_relaxed);
  PWElement__ctor(this: (PWElement *)a1, &a2, a3: &v8, a4);
  sub_10001022C(a1: &v9);
  sub_10001022C(a1: &v11);
  *(_QWORD *)a1 = off_104A49278;
  *(_OWORD *)(a1 + 88) = 0u;
  *(_OWORD *)(a1 + 104) = 0u;
  *(_OWORD *)(a1 + 116) = 0u;
  return a1;
}
