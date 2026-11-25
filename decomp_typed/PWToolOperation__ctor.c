// PWToolOperation__ctor @ 0x102e33f9c
double __fastcall PWToolOperation__ctor(PWToolOperation *this)
{
  this->f18 = 0;
  this->f10 = 0;
  this->vptr = off_104A778C8;
  this->f08 = (__int64)&this->f10;
  *(_OWORD *)this->f20 = xmmword_104566840;
  this->f30 = 1;
  *(_OWORD *)&this->f34 = 0u;
  *(_OWORD *)((char *)&this->f38[1] + 4) = 0u;
  *(_OWORD *)&this->f38[3] = 0u;
  LODWORD(this->f38[5]) = 1000;
  return 0.0;
}
