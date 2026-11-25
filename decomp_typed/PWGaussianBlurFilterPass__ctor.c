// PWGaussianBlurFilterPass__ctor @ 0x102acf40c
__int64 __fastcall PWGaussianBlurFilterPass__ctor(PWGaussianBlurFilterPass *this)
{
  this->vptr = off_104A63470;
  this->f08[0] = 0;
  LODWORD(this->f08[1]) = 0;
  this->f08[2] = 0;
  this->f08[3] = 0;
  this->f08[4] = 0;
  sub_10252AC1C(a1: &this->f08[5]);
  *((_DWORD *)this + 590) = 0;
  *(_OWORD *)&this->f08[292] = 0u;
  return (__int64)this;
}
