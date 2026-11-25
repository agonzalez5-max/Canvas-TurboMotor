// PWBrushDraw__WaterEdgeRender @ 0x1024a4b70
__int64 __fastcall PWBrushDraw__WaterEdgeRender(
        PWBrushDraw *this,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7,
        unsigned int a8,
        unsigned int a9)
{
  PWBrushDraw *v10; // x20
  __int64 v11; // x2
  __int64 v12; // x3
  __int64 v13; // x4
  __int64 v14; // x5
  __int64 v15; // x6
  unsigned int v16; // w7

  if ( *(double *)a2 > 0.00000001 && *(double *)(a2 + 8) > 0.00000001 && *(double *)(a2 + 16) > 0.00000001 )
  {
    v10 = this;
    if ( this->m_f352 == 2 )
    {
      return sub_1024A4DD8(this, a2, a3, a4, a5, a6, a7, a8, a9);
    }
    else
    {
      this = (PWBrushDraw *)this->m_f320[0];
      if ( this != nullptr )
      {
        sub_1024A7548(a1: this, a2, a3, a4, a5: 0, a6: a5, a7: a6, a8: a7, a9: __PAIR64__(a9, a8), a10: 0);
        return sub_1024A7A34(
                 this: (PWBrushDraw *)v10->m_f320[0],
                 a2: *(unsigned int *)(a2 + 88),
                 a3: v11,
                 a4: v12,
                 a5: v13,
                 a6: v14,
                 a7: v15,
                 a8: v16,
                 a9);
      }
    }
  }
  return (__int64)this;
}
