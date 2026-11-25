// PWCompositeGray__ctor @ 0x10365b17c
double __fastcall PWCompositeGray__ctor(PWCompositeGray *this)
{
  double result; // d0

  this->vptr = &off_104AB5750;
  *(_OWORD *)this->f08 = 0u;
  *(_OWORD *)&this->f08[2] = 0u;
  *(_OWORD *)((char *)&this->f08[3] + 4) = 0u;
  *(_OWORD *)((char *)&this->f08[5] + 4) = xmmword_1045901B0;
  *(_OWORD *)((char *)&this->f08[7] + 4) = xmmword_104590130;
  this->f08[11] = 0;
  this->f08[12] = 0;
  this->f08[10] = 0;
  LODWORD(this->f08[13]) = 0;
  *(_QWORD *)&result = 0x2100000021LL;
  return result;
}
