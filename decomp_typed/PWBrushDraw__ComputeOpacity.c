// PWBrushDraw__ComputeOpacity @ 0x1024a2c08
__int64 __fastcall PWBrushDraw__ComputeOpacity(PWBrushDraw *this, __int64 a2, double *a3)
{
  double v6; // d8
  double v7; // d9
  double v8; // d0
  __int64 result; // x0
  __int64 v10; // [xsp+0h] [xbp-40h] BYREF
  __int64 v11; // [xsp+8h] [xbp-38h] BYREF

  sub_1024C1BE0(a1: &v10, a2: this->m_brushStyle);
  if ( v10 != 0 )
  {
    v6 = sub_1024C2654(a1: v10);
    v7 = sub_1024C4720(a1: this->m_brushStyle, a2, a3: this->m_size);
    v8 = sub_1024C4720(a1: v10, a2, a3: v6);
    if ( v7 > 0.00000001 )
      *a3 = v8 / v7 * *a3;
  }
  sub_10001022C(a1: &v11);
  return result;
}
