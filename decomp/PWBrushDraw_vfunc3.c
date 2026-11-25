// label: PWBrushDraw_vfunc3
// addr: 0x1024a2b24
// vfunc_source: decompile
__int64 __fastcall sub_1024A2B24(__int64 a1, __int64 a2, int a3, _DWORD *a4)
{
  __int64 v7; // x0
  __int64 v8; // x9
  __int128 v9; // q0
  __int128 v10; // q1
  __int64 v11; // d1
  __int128 v13; // [xsp+0h] [xbp-50h] BYREF
  __int128 v14; // [xsp+10h] [xbp-40h] BYREF
  __int128 v15; // [xsp+20h] [xbp-30h] BYREF

  *a4 = 0;
  v7 = *(_QWORD *)(a1 + 72);
  v8 = *(_QWORD *)(a1 + 80);
  *(_QWORD *)&v14 = v7;
  *((_QWORD *)&v14 + 1) = v8;
  if ( v8 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v8 + 8), 1u, memory_order_relaxed);
  if ( a3 != 0 )
  {
    sub_1024C1BE0(a1: &v13, a2: *(_QWORD *)(a1 + 72));
    v9 = v13;
    v10 = v14;
    v13 = 0u;
    v14 = v9;
    v15 = v10;
    sub_10001022C(a1: (char *)&v15 + 8);
    sub_10001022C(a1: (char *)&v13 + 8);
    v7 = v14;
  }
  if ( v7 != 0 )
  {
    sub_1024C465C(a1: v7, a2, a3: &v15, a4: &v13);
    v11 = v13;
    *(_QWORD *)(a2 + 56) = v15;
    *(_QWORD *)(a2 + 64) = v11;
    if ( (*(_BYTE *)(v14 + 129) & 2) != 0 )
      *a4 = 1;
  }
  return sub_10001022C(a1: (char *)&v14 + 8);
}
