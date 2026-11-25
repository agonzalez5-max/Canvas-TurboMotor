// label: PWBrushDraw_WaterStep4_0x4b70
// addr: 0x1024a4b70
// vfunc_source: decompile
__int64 __fastcall sub_1024A4B70(
        __int64 result,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7,
        unsigned int a8,
        unsigned int a9)
{
  __int64 v10; // x20

  if ( *(double *)a2 > 0.00000001 && *(double *)(a2 + 8) > 0.00000001 && *(double *)(a2 + 16) > 0.00000001 )
  {
    v10 = result;
    if ( *(_DWORD *)(result + 352) == 2 )
    {
      return sub_1024A4DD8(a1: result, a2, a3, a4, a5, a6, a7);
    }
    else
    {
      result = *(_QWORD *)(result + 320);
      if ( result != 0 )
      {
        sub_1024A7548(a1: result, a2, a3, a4, a5: 0, a6: a5, a7: a6, a8: a7, a9: __PAIR64__(a9, a8), a10: 0);
        return sub_1024A7A34(a1: *(_QWORD *)(v10 + 320), a2: *(unsigned int *)(a2 + 88));
      }
    }
  }
  return result;
}
