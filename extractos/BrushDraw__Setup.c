// BrushDraw__Setup @ 0x1024a07a0
__int64 __fastcall BrushDraw__Setup(BrushDraw *this)
{
  BrushDraw *v1; // x19
  void *v2; // x20
  void *v3; // x20
  void *v4; // x20
  BrushOffscreenSet **p_m_offscreenSet; // x19
  BrushOffscreenSet *m_offscreenSet; // t1
  BrushOffscreenSet *v7; // x20

  v1 = this;
  if ( this->m_f320[0] == 0 )
  {
    v2 = operator new(__sz: 0x2F8u);
    sub_1024A5950();
    sub_1024A417C(a1: v1->m_f320, a2: v2);
    v3 = operator new(__sz: 0x2F8u);
    sub_1024A5950();
    sub_1024A417C(a1: v1->m_f336, a2: v3);
    v4 = operator new(__sz: 0x78u);
    sub_10250F304();
    sub_1024A41C4(a1: v1->m_f304, a2: v4);
    sub_1024A5A88(a1: v1->m_f320[0]);
    this = (BrushDraw *)sub_1024A5A88(a1: v1->m_f336[0]);
  }
  m_offscreenSet = v1->m_offscreenSet;
  p_m_offscreenSet = &v1->m_offscreenSet;
  if ( m_offscreenSet == nullptr )
  {
    v7 = (BrushOffscreenSet *)operator new(__sz: 0x1D8u);
    BrushOffscreenSet__ctor(this: v7);
    return sub_1024A420C(a1: p_m_offscreenSet, a2: v7);
  }
  return (__int64)this;
}
