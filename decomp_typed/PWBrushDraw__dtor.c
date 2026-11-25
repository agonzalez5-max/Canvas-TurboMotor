// PWBrushDraw__dtor @ 0x1024a05d8
__int64 __fastcall PWBrushDraw__dtor(PWBrushDraw *this)
{
  void **p_m_brushStyleCtrl; // x20
  __int64 *m_points; // [xsp+8h] [xbp-18h] BYREF

  this->vptr = off_104A48C70;
  p_m_brushStyleCtrl = &this->m_brushStyleCtrl;
  m_points = this->m_points;
  sub_10057EC6C(a1: &m_points);
  sub_10001022C(a1: &this->m_f576[1]);
  sub_100015A60(a1: &this->m_f544[1]);
  sub_100015A60(a1: &this->m_f456);
  std::__thread_struct::~__thread_struct(this: (std::__thread_struct *)&this->m_f368);
  std::__thread_struct::~__thread_struct(this: (std::__thread_struct *)&this->m_f360);
  sub_10001022C(a1: &this->m_f336[1]);
  sub_10001022C(a1: &this->m_f320[1]);
  sub_10001022C(a1: &this->m_f304[1]);
  sub_10001022C(a1: &this->m_f288[1]);
  sub_10001022C(a1: &this->m_offscreenSetCtrl);
  sub_10001022C(a1: &this->m_f88Ctrl);
  sub_10001022C(a1: p_m_brushStyleCtrl);
  return PWVectorDraw__dtor((PWVectorDraw *)this);
}
