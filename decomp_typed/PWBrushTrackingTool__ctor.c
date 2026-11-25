// PWBrushTrackingTool__ctor @ 0x1028eec00
__int64 __fastcall PWBrushTrackingTool__ctor(PWBrushTrackingTool *this)
{
  __int64 v2; // x0

  v2 = PWBrushTool__ctor((PWBrushTool *)this, a2: 0);
  *(_QWORD *)v2 = off_104A59F58;
  *(_OWORD *)(v2 + 840) = 0u;
  *(_OWORD *)(v2 + 856) = 0u;
  sub_1020CD770(a1: v2 + 872);
  sub_1021B03A0(a1: &this->m_dispatcher);
  j_PWBrushTrackingCollect__ctor(this: (PWBrushTrackingCollect *)&this->m_tracking);
  *(_OWORD *)&this->f3F8[5] = 0u;
  qword_104CB31C8 = (__int64)this;
  HIDWORD(this->f08[4]) = 0;
  LODWORD(this->f08[5]) = 0;
  *(__int64 *)((char *)&this->f08[10] + 4) = 0x3E800000010LL;
  this->m_state430 = 0;
  this->m_state438 = 0;
  return (__int64)this;
}
