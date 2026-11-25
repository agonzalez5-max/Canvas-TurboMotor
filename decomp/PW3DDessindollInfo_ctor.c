// label: PW3DDessindollInfo_ctor
// addr: 0x1022ae5d8
// vfunc_source: decompile
__int64 __fastcall sub_1022AE5D8(__int64 a1, __int64 *x1_0, __int64 *a3, int a4)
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
  *(_QWORD *)a1 = off_104A3B378;
  *(_QWORD *)(a1 + 88) = 0;
  *(_QWORD *)(a1 + 96) = 0;
  sub_101CBB810(a1: a1 + 104);
  *(_QWORD *)(a1 + 120) = 0;
  sub_102F2F01C(a1: a1 + 128);
  *(_DWORD *)(a1 + 208) = 0;
  *(_QWORD *)(a1 + 216) = 0;
  *(_QWORD *)(a1 + 224) = 0;
  return a1;
}
