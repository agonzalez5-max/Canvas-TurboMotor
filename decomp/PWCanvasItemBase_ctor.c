// label: PWCanvasItemBase_ctor
// addr: 0x102f23a54
// vfunc_source: decompile
__int64 __fastcall sub_102F23A54(__int64 a1, __int64 *a2, __int64 *a3, __int64 a4, __int64 a5, int a6)
{
  __int64 v9; // x8
  __int64 v10; // x8
  __int64 v12; // [xsp+0h] [xbp-50h] BYREF
  __int64 v13; // [xsp+8h] [xbp-48h] BYREF
  __int64 v14; // [xsp+10h] [xbp-40h] BYREF
  __int64 v15; // [xsp+18h] [xbp-38h] BYREF

  v9 = a2[1];
  v14 = *a2;
  v15 = v9;
  if ( v9 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v9 + 8), 1u, memory_order_relaxed);
  v10 = a3[1];
  v12 = *a3;
  v13 = v10;
  if ( v10 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v10 + 8), 1u, memory_order_relaxed);
  sub_103671574(a1, a2: &v14, a3: &v12);
  sub_10001022C(a1: &v13);
  sub_10001022C(a1: &v15);
  *(_QWORD *)a1 = off_104A7EED0;
  sub_10311C4A8(a1: a1 + 88, a2: a5);
  sub_10311C38C(a1: a1 + 136);
  *(_QWORD *)(a1 + 184) = 0;
  *(_QWORD *)(a1 + 192) = 0;
  sub_102F28D38(a1: a1 + 200);
  *(_DWORD *)(a1 + 312) = 0;
  *(_DWORD *)(a1 + 340) = 0;
  sub_102F2F01C(a1: a1 + 344);
  *(_DWORD *)(a1 + 424) = a6 == 1;
  *(_QWORD *)(a1 + 456) = 0;
  *(_QWORD *)(a1 + 464) = 0;
  *(_QWORD *)(a1 + 432) = 0;
  *(_QWORD *)(a1 + 440) = 0;
  *(_DWORD *)(a1 + 448) = 0;
  sub_10311C38C(a1: a1 + 472);
  sub_10311C38C(a1: a1 + 520);
  *(_QWORD *)(a1 + 324) = 0;
  *(_QWORD *)(a1 + 316) = 0;
  *(_QWORD *)(a1 + 332) = 0;
  return a1;
}
