// PWBrushDraw__ClipTest @ 0x1024a3884
__int64 __fastcall PWBrushDraw__ClipTest(PWBrushDraw *this, double a2, double a3, double a4, double a5)
{
  PWBrushDraw *v5; // x19
  double v6; // d6
  __int64 v7; // x8
  double v8; // d0
  unsigned __int64 v9; // x10
  double v10; // d0
  __int64 v11; // x8
  double v12; // d0
  int v13; // w1
  int v14; // x1^4
  int origin_x; // w8
  int origin_y; // w9
  __int128 v18; // [xsp+0h] [xbp-30h] BYREF
  unsigned __int64 v19; // [xsp+10h] [xbp-20h] BYREF
  unsigned __int64 v20; // [xsp+18h] [xbp-18h] BYREF

  if ( this->m_clipObj != nullptr )
  {
    v5 = this;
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
    v19 = v11 | ((unsigned __int64)(unsigned int)(int)(a5 + v12) << 32);
    v20 = v9;
    this = (PWBrushDraw *)sub_10221B0E0(a1: &v20, a2: &v19);
    if ( SLODWORD(v5->base_10) > (int)this
      && SLODWORD(v5->base_08) < v13
      && SHIDWORD(v5->base_10) > SHIDWORD(this)
      && SHIDWORD(v5->base_08) < v14 )
    {
      v18 = *(_OWORD *)&v5->base_08;
      sub_10221B278(a1: &v18, a2: (unsigned int)-v5->origin_x, a3: (unsigned int)-v5->origin_y);
      origin_x = v5->origin_x;
      origin_y = v5->origin_y;
      LODWORD(v20) = v20 - origin_x;
      HIDWORD(v20) -= origin_y;
      LODWORD(v19) = v19 - origin_x;
      HIDWORD(v19) -= origin_y;
      return sub_1036A0DC4(a1: v5->m_clipObj);
    }
  }
  return (__int64)this;
}
