// label: PWBrushDraw_vfunc12
// addr: 0x1024a3dc0
// vfunc_source: decompile
__int64 __fastcall sub_1024A3DC0(_QWORD *a1)
{
  __int64 v2; // x8
  __int64 v3; // x9
  unsigned __int64 v4; // x9
  __int64 v5; // x20
  __int64 v6; // d1
  int64x2_t v7; // off
  unsigned __int64 v8; // x8
  __int64 result; // x0
  float64x2_t v10; // [xsp+0h] [xbp-20h] BYREF

  v2 = a1[74];
  v3 = a1[75];
  if ( v2 != v3 )
  {
    v4 = v3 - v2;
    if ( (int)(v4 >> 4) >= 1 )
    {
      v5 = ((v4 >> 4) & 0x7FFFFFFF) - 1;
      do
      {
        v6 = a1[3];
        v7.i64[0] = (int)v6;
        v7.i64[1] = SHIDWORD(v6);
        v10 = vsubq_f64(*(float64x2_t *)(a1[74] + 16 * v5), vcvtq_f64_s64(v7));
        sub_10096517C(a1: a1 + 6, a2: &v10);
        v8 = v5-- + 1;
      }
      while ( v8 > 1 );
      v2 = a1[74];
    }
    a1[75] = v2;
  }
  sub_10250F3F0(a1: a1[38], a2: a1 + 6);
  result = sub_10250F464(a1: a1[38]);
  a1[7] = a1[6];
  return result;
}
