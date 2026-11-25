// PWBrushDraw__MeasureDistance @ 0x1024a3628
double __fastcall PWBrushDraw__MeasureDistance(PWBrushDraw *this, void *a2, int a3, double a4, double a5)
{
  float64x2_t v8; // q0
  float64_t v9; // d1
  __int64 v10; // d1
  int64x2_t v11; // off
  double v12; // d0
  double v13; // d1
  bool v14; // cc
  double result; // d0
  float64x2_t v16; // [xsp+0h] [xbp-60h]
  double v17; // [xsp+10h] [xbp-50h]
  double v18; // [xsp+20h] [xbp-40h]
  float64x2_t v19; // [xsp+30h] [xbp-30h] BYREF

  v8.f64[0] = sub_1024C4D64(a1: this->m_brushStyle, a2, a3: 1, a4: this->m_size, a5: a4, a6: a5);
  v17 = v9;
  v18 = v8.f64[0];
  v8.f64[1] = v9;
  v16 = v8;
  v10 = *(_QWORD *)&this->origin_x;
  v11.i64[0] = (int)v10;
  v11.i64[1] = SHIDWORD(v10);
  v19 = vsubq_f64(vaddq_f64(*(float64x2_t *)a2, v8), vcvtq_f64_s64(v11));
  sub_10096517C(a1: &this->base_30, a2: &v19);
  if ( a3 != 0 )
  {
    v19 = vsubq_f64(*(float64x2_t *)a2, v16);
    sub_10096517C(a1: this->m_points, a2: &v19);
  }
  v12 = v17 * v17 + v18 * v18;
  v13 = sqrt(v12);
  v14 = v12 <= 0.00000001;
  result = 0.0;
  if ( !v14 )
    return v13;
  return result;
}
