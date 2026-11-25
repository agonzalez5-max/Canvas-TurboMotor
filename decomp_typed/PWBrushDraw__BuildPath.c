// PWBrushDraw__BuildPath @ 0x1024a3dc0
__int64 __fastcall PWBrushDraw__BuildPath(PWBrushDraw *this)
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

  v2 = this->m_points[0];
  v3 = this->m_points[1];
  if ( v2 != v3 )
  {
    v4 = v3 - v2;
    if ( (int)(v4 >> 4) >= 1 )
    {
      v5 = ((v4 >> 4) & 0x7FFFFFFF) - 1;
      do
      {
        v6 = *(_QWORD *)&this->origin_x;
        v7.i64[0] = (int)v6;
        v7.i64[1] = SHIDWORD(v6);
        v10 = vsubq_f64(*(float64x2_t *)(this->m_points[0] + 16 * v5), vcvtq_f64_s64(v7));
        sub_10096517C(a1: &this->base_30, a2: &v10);
        v8 = v5-- + 1;
      }
      while ( v8 > 1 );
      v2 = this->m_points[0];
    }
    this->m_points[1] = v2;
  }
  sub_10250F3F0(a1: this->m_f304[0], a2: &this->base_30);
  result = sub_10250F464(a1: this->m_f304[0]);
  this->base_38 = this->base_30;
  return result;
}
