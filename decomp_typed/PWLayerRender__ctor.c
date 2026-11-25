// PWLayerRender__ctor @ 0x1025b145c
__int64 __fastcall PWLayerRender__ctor(PWLayerRender *this)
{
  _BYTE v3[9]; // [xsp+7h] [xbp-39h] BYREF

  this->vptr = off_104A4CB78;
  *(_OWORD *)&this->f08[1] = 0u;
  *(_OWORD *)&this->f08[3] = 0u;
  sub_102218D08(a1: &this->f08[5]);
  sub_102218D08(a1: (char *)&this->f08[5] + 4);
  sub_102218D08(a1: &this->f08[6]);
  sub_1025D162C(a1: &this->f08[7]);
  sub_1025D2444(a1: &this->f08[17]);
  *(_OWORD *)&this->f08[25] = 0u;
  this->f08[32] = 0;
  this->f08[31] = (__int64)&this->f08[32];
  this->f08[33] = 0;
  *(_OWORD *)&this->f08[23] = 0u;
  *(_OWORD *)((char *)&this->f08[26] + 1) = 0u;
  LODWORD(this->f08[0]) = 0;
  sub_10221AB44(a1: &this->f08[5], a2: 0, a3: 0, a4: 255);
  HIDWORD(this->f08[6]) = 128;
  *(_OWORD *)&this->f08[21] = xmmword_10453FD00;
  sub_1025722AC(a1: &this->f08[28], a2: v3);
  return (__int64)this;
}
