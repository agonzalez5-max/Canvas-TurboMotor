// label: PWLayerComp_ctor
// addr: 0x102f5e23c
// vfunc_source: decompile
__int64 __fastcall sub_102F5E23C(__int64 a1, __int64 *x1_0, __int64 *x2_0, int a4)
{
  __int64 v5; // x8
  __int64 v6; // x8
  __int64 a3; // [xsp+8h] [xbp-48h] BYREF
  __int64 v9; // [xsp+10h] [xbp-40h] BYREF
  __int64 a2; // [xsp+18h] [xbp-38h] BYREF
  __int64 v11; // [xsp+20h] [xbp-30h] BYREF

  v5 = x1_0[1];
  a2 = *x1_0;
  v11 = v5;
  if ( v5 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v5 + 8), 1u, memory_order_relaxed);
  v6 = x2_0[1];
  a3 = *x2_0;
  v9 = v6;
  if ( v6 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v6 + 8), 1u, memory_order_relaxed);
  PWElement__ctor(this: (PWElement *)a1, &a2, &a3, a4);
  sub_10001022C(a1: &v9);
  sub_10001022C(a1: &v11);
  *(_QWORD *)a1 = off_104A803B0;
  *(_QWORD *)(a1 + 88) = 0;
  *(_QWORD *)(a1 + 96) = 0;
  *(_QWORD *)(a1 + 104) = 0;
  sub_10311C38C(a1: a1 + 112);
  *(_DWORD *)(a1 + 160) = 0;
  core::fmt::builders::DebugList::entry::hb7d0459d31dc76fe();
  *(_QWORD *)(a1 + 184) = 0;
  *(_QWORD *)(a1 + 192) = 0;
  *(_DWORD *)(a1 + 208) = 0;
  *(_QWORD *)(a1 + 200) = 0;
  return a1;
}
