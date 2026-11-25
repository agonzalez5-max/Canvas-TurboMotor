// label: PWBrushDraw_vfunc10
// addr: 0x1024a3884
// vfunc_source: decompile
__int64 __fastcall sub_1024A3884(__int64 result, double a2, double a3, double a4, double a5)
{
  __int64 v5; // x19
  double v6; // d6
  __int64 v7; // x8
  double v8; // d0
  unsigned __int64 v9; // x10
  double v10; // d0
  __int64 v11; // x8
  double v12; // d0
  int v13; // w1
  int v14; // x1^4
  int v15; // w8
  int v16; // w9
  __int128 v17; // [xsp+0h] [xbp-30h] BYREF
  unsigned __int64 v18; // [xsp+10h] [xbp-20h] BYREF
  unsigned __int64 v19; // [xsp+18h] [xbp-18h] BYREF

  if ( *(_QWORD *)(result + 376) != 0 )
  {
    v5 = result;
    if ( a2 >= 0.0 )
      v6 = 0.00000001;
    else
      v6 = -0.99999999;
    v7 = (unsigned int)(int)(a2 + v6);
    if ( a3 >= 0.0 )
      v8 = 0.00000001;
    else
      v8 = -0.99999999;
    v9 = v7 | ((unsigned __int64)(unsigned int)(int)(a3 + v8) << 32);
    if ( a4 >= 0.0 )
      v10 = 0.00000001;
    else
      v10 = -0.99999999;
    v11 = (unsigned int)(int)(a4 + v10);
    if ( a5 >= 0.0 )
      v12 = 0.00000001;
    else
      v12 = -0.99999999;
    v18 = v11 | ((unsigned __int64)(unsigned int)(int)(a5 + v12) << 32);
    v19 = v9;
    result = sub_10221B0E0(a1: &v19, a2: &v18);
    if ( *(_DWORD *)(v5 + 16) > (int)result
      && *(_DWORD *)(v5 + 8) < v13
      && *(_DWORD *)(v5 + 20) > SHIDWORD(result)
      && *(_DWORD *)(v5 + 12) < v14 )
    {
      v17 = *(_OWORD *)(v5 + 8);
      sub_10221B278(a1: &v17, a2: (unsigned int)-*(_DWORD *)(v5 + 24), a3: (unsigned int)-*(_DWORD *)(v5 + 28));
      v15 = *(_DWORD *)(v5 + 24);
      v16 = *(_DWORD *)(v5 + 28);
      LODWORD(v19) = v19 - v15;
      HIDWORD(v19) -= v16;
      LODWORD(v18) = v18 - v15;
      HIDWORD(v18) -= v16;
      return sub_1036A0DC4(a1: *(_QWORD *)(v5 + 376));
    }
  }
  return result;
}
