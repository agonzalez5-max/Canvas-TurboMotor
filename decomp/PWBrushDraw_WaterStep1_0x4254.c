// label: PWBrushDraw_WaterStep1_0x4254
// addr: 0x1024a4254
// vfunc_source: decompile
__int64 __fastcall sub_1024A4254(__int64 a1, __int64 a2, __int64 a3)
{
  __int128 v6; // q0
  __int128 v7; // q1
  __int128 v8; // q0
  __int128 v9; // q1
  __n128 v10; // q0
  __int64 v11; // x19
  __int128 v12; // q0
  __int128 v13; // q1
  _QWORD *v14; // x0
  unsigned int v15; // w21
  __int64 v16; // x1
  __int128 v18; // [xsp+0h] [xbp-70h] BYREF
  __int128 v19; // [xsp+10h] [xbp-60h] BYREF
  __int128 v20; // [xsp+20h] [xbp-50h] BYREF
  __int128 v21; // [xsp+30h] [xbp-40h] BYREF

  if ( (*(_DWORD *)(a1 + 192) | 2) != 3 || (_DWORD)a3 != 0 && *(_DWORD *)(a1 + 200) == 0 )
    return 1;
  v20 = 0u;
  v19 = 0u;
  if ( *(_DWORD *)(a1 + 352) == 2 )
  {
    sub_1024A7898(a1: *(_QWORD *)(a1 + 320));
    sub_1024A7898(a1: *(_QWORD *)(a1 + 336));
    sub_1024A5A14(a1: &v18, a2: *(_QWORD *)(a1 + 320), a3);
    v6 = v18;
    v18 = 0u;
    v7 = v20;
    v20 = v6;
    v21 = v7;
    sub_10001022C(a1: (char *)&v21 + 8);
    sub_10001022C(a1: (char *)&v18 + 8);
    sub_1024A5A14(a1: &v18, a2: *(_QWORD *)(a1 + 336), a3);
    v8 = v18;
    v9 = v19;
    v18 = 0u;
    v19 = v8;
    v21 = v9;
    sub_10001022C(a1: (char *)&v21 + 8);
    v10 = sub_10001022C(a1: (char *)&v18 + 8);
    sub_10248545C(a1: v20, a2: v19, a3: v10);
  }
  else
  {
    sub_1024A5A14(a1: &v18, a2: *(_QWORD *)(a1 + 320), a3);
    v12 = v18;
    v18 = 0u;
    v13 = v20;
    v20 = v12;
    v21 = v13;
    sub_10001022C(a1: (char *)&v21 + 8);
    sub_10001022C(a1: (char *)&v18 + 8);
  }
  v14 = *(_QWORD **)(a1 + 232);
  if ( v14 != nullptr )
  {
    sub_1024AC2DC(result: v14, a2: 0, a3: &v21);
    if ( (_QWORD)v21 != 0 )
      v15 = sub_10368B258();
    else
      v15 = 33;
    sub_10001022C(a1: (char *)&v21 + 8);
  }
  else
  {
    v15 = 33;
  }
  if ( *(_DWORD *)(a1 + 192) == 3 && (v15 & 0x10) != 0 )
    v16 = 33;
  else
    v16 = v15;
  v11 = sub_102485188(
          a1: v20,
          a2: v16,
          a3: (*(_DWORD *)(a1 + 192) == 3) & (unsigned __int8)((v15 & 0x10) != 0),
          a4: *(double *)(a2 + 64));
  if ( (_QWORD)v19 != 0 )
    sub_102485448(a1: v19, a2: v20);
  sub_10001022C(a1: (char *)&v19 + 8);
  sub_10001022C(a1: (char *)&v20 + 8);
  return v11;
}
