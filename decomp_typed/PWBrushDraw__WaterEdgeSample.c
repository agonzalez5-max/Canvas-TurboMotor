// PWBrushDraw__WaterEdgeSample @ 0x1024a4470
__int64 __fastcall PWBrushDraw__WaterEdgeSample(PWBrushDraw *this, double *a2)
{
  __int64 v3; // x0
  double v4; // d2
  double v5; // d5
  double v6; // d1

  v3 = this->m_f288[0];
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
           a2: (unsigned int)(LODWORD(this->m_f248) + (int)(*a2 + v5))
         | ((unsigned __int64)(unsigned int)(HIDWORD(this->m_f248) + (int)(v4 + v6)) << 32));
}
