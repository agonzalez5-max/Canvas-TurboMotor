// PWBrushParameterEffector__ctor @ 0x1024af3cc
double __fastcall PWBrushParameterEffector__ctor(PWBrushParameterEffector *this)
{
  this->vptr = off_104A493B0;
  this->m_type = 0;
  *(_OWORD *)this->f28 = 0u;
  *(_OWORD *)&this->f28[2] = 0u;
  *(_OWORD *)&this->f28[4] = 0u;
  *(_OWORD *)&this->m_pad = xmmword_104356170;
  HIDWORD(this->m_curve[1]) = 0;
  this->m_f1C = 0;
  return 0.0;
}
