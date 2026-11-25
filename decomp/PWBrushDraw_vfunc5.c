// label: PWBrushDraw_vfunc5
// addr: 0x1024a2cd0
// vfunc_source: decompile
__int64 __fastcall sub_1024A2CD0(_QWORD *a1, __int64 a2, __int64 a3, __int64 a4, __int64 a5, __int64 a6)
{
  __int64 v12; // x8
  __int64 v13; // x9
  __int128 v14; // q0
  __int128 v15; // q1
  __int128 v17; // [xsp+0h] [xbp-70h] BYREF
  __int128 v18; // [xsp+10h] [xbp-60h] BYREF
  __int128 v19; // [xsp+20h] [xbp-50h] BYREF

  v12 = a1[9];
  v13 = a1[10];
  *(_QWORD *)&v18 = v12;
  *((_QWORD *)&v18 + 1) = v13;
  if ( v13 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v13 + 8), 1u, memory_order_relaxed);
  if ( (_DWORD)a3 != 0 )
  {
    sub_1024C1BE0(a1: &v17, a2: a1[9]);
    v14 = v17;
    v15 = v18;
    v17 = 0u;
    v18 = v14;
    v19 = v15;
    sub_10001022C(a1: (char *)&v19 + 8);
    sub_10001022C(a1: (char *)&v17 + 8);
    v12 = v18;
  }
  if ( v12 != 0 )
  {
    if ( (*(_BYTE *)(v12 + 128) & 0x20) != 0 )
      sub_1024A2DE4(a1, a2, a3, a4, a5: a6);
    else
      sub_1024A31A4(a1, a2, a3, a4, a5, a6);
    if ( a1[72] != 0 )
      sub_1024A02A8();
  }
  return sub_10001022C(a1: (char *)&v18 + 8);
}
