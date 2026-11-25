// label: PWBrushDraw_WaterStep2_0x4470
// addr: 0x1024a4470
// vfunc_source: decompile
__int64 __fastcall sub_1024A4470(__int64 a1, double *a2)
{
  __int64 v3; // x0
  double v4; // d2
  double v5; // d5
  double v6; // d1

  v3 = *(_QWORD *)(a1 + 288);
  if ( v3 == 0 )
    return 1;
  v4 = a2[1];
  if ( *a2 >= 0.0 )
    v5 = 0.50000001;
  else
    v5 = -0.50000001;
  if ( v4 >= 0.0 )
    v6 = 0.50000001;
  else
    v6 = -0.50000001;
  return sub_10253D5A8(
           a1: v3,
           a2: (unsigned int)(*(_DWORD *)(a1 + 248) + (int)(*a2 + v5))
         | ((unsigned __int64)(unsigned int)(*(_DWORD *)(a1 + 252) + (int)(v4 + v6)) << 32));
}
