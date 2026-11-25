// PWBrushBlur__ctor @ 0x10247c14c
__int64 __fastcall PWBrushBlur__ctor(PWBrushBlur *this)
{
  this->vptr = off_104A48708;
  *(_OWORD *)this->f08 = 0u;
  *(_OWORD *)&this->f08[2] = 0u;
  *(_OWORD *)&this->f08[4] = 0u;
  *(_OWORD *)&this->f08[6] = 0u;
  *(_OWORD *)&this->f08[8] = 0u;
  *(_OWORD *)&this->f08[10] = 0u;
  *(_OWORD *)&this->f08[12] = 0u;
  *(_OWORD *)&this->f08[14] = 0u;
  *(_OWORD *)&this->f08[16] = 0u;
  *(_OWORD *)&this->f08[18] = 0u;
  this->f08[20] = 0;
  LODWORD(this->f08[21]) = 1;
  *(__int64 *)((char *)&this->f08[21] + 4) = 0;
  *(__int64 *)((char *)&this->f08[23] + 4) = 0;
  *(__int64 *)((char *)&this->f08[22] + 4) = 0;
  HIDWORD(this->f08[24]) = 0;
  sub_10247C218(a1: &this->f08[22], a2: 7);
  return (__int64)this;
}
