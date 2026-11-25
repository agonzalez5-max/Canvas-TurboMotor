// PWBrushDraw__ctor @ 0x1024a045c
__int64 __fastcall PWBrushDraw__ctor(PWBrushDraw *this)
{
  __int64 v2; // x0

  v2 = PWVectorDraw__ctor((PWVectorDraw *)this);
  *(_QWORD *)v2 = off_104A48C70;
  *(_OWORD *)(v2 + 72) = 0u;
  *(_OWORD *)(v2 + 88) = 0u;
  sub_102218D08(a1: v2 + 120);
  sub_102218D08(a1: &this->m_f78[1]);
  sub_102218D08(a1: &this->m_f78[2]);
  sub_102218D08(a1: &this->m_f78[3]);
  sub_102218D08(a1: &this->m_f78[4]);
  sub_102218D08(a1: &this->m_f78[5]);
  this->m_f448 = 0;
  this->m_f456 = 0;
  *(_OWORD *)this->m_f544 = 0u;
  this->m_size = 0.0;
  this->m_f70 = 0;
  *(_OWORD *)this->m_f90 = 0u;
  *(_OWORD *)this->m_fA0 = 0u;
  *(_OWORD *)this->m_fB0 = 0u;
  *(_OWORD *)&this->m_flag192 = 0u;
  this->m_flag208 = 0;
  this->m_f212 = 0;
  this->m_offscreenSetCtrl = nullptr;
  this->m_f248 = 0;
  this->m_offscreenSet = nullptr;
  this->m_flag256 = 0;
  *(_OWORD *)this->m_f288 = 0u;
  *(_OWORD *)this->m_f304 = 0u;
  *(_OWORD *)this->m_f320 = 0u;
  *(_OWORD *)this->m_f336 = 0u;
  this->m_f352 = 0;
  this->m_f360 = 0;
  this->m_f368 = 0;
  this->m_clipObj = nullptr;
  this->m_f608 = 0;
  *(_OWORD *)this->m_f576 = 0u;
  *(_OWORD *)this->m_points = 0u;
  this->m_scale_x = 1.0;
  this->m_scale_y = 1.0;
  this->m_dim_w = 1;
  this->m_dim_h = 1;
  sub_1024A0410(a1: (__int64)this->m_sub1);
  sub_1024A0410(a1: (__int64)this->m_sub2);
  this->m_f216 = 0;
  this->m_default224 = 33;
  this->m_flag616 = 0;
  return (__int64)this;
}
