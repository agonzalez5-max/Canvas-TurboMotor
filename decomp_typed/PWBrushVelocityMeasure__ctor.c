// PWBrushVelocityMeasure__ctor @ 0x1028f1fd8
__int64 __fastcall PWBrushVelocityMeasure__ctor(PWBrushVelocityMeasure *this)
{
  this->vptr = off_104A5A2F0;
  this->f08 = 0;
  this->m_maxVelocity = 1.0;
  *(_OWORD *)this->f18 = 0u;
  *(_OWORD *)&this->f18[2] = 0u;
  *(_OWORD *)&this->f18[4] = 0u;
  *(_OWORD *)&this->f18[6] = 0u;
  *(_OWORD *)((char *)&this->f18[7] + 4) = 0u;
  *(_OWORD *)&this->f18[10] = 0u;
  *(_OWORD *)&this->f18[12] = 0u;
  this->f88 = 0;
  return (__int64)this;
}
