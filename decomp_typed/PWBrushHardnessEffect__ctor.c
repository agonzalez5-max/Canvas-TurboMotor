// PWBrushHardnessEffect__ctor @ 0x1024abad4
double __fastcall PWBrushHardnessEffect__ctor(PWBrushHardnessEffect *this, int a2)
{
  double result; // d0

  this->vptr = off_104A49350;
  this->f08 = 0;
  this->m_bitmask = 1 << a2;
  this->m_index = a2;
  this->m_value = -1.0;
  this->m_f20 = 0;
  *(_OWORD *)this->f28 = 0u;
  *(_OWORD *)&this->f28[2] = 0u;
  LODWORD(this->f28[4]) = 0;
  *(_OWORD *)((char *)&this->f28[4] + 4) = xmmword_10453A360;
  *(_QWORD *)&result = 256;
  return result;
}
