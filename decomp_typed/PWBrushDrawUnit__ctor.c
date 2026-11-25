// PWBrushDrawUnit__ctor @ 0x1024a57dc
__int64 __fastcall PWBrushDrawUnit__ctor(PWBrushDrawUnit *this)
{
  this->vptr = off_104A48ED0;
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
  *(_OWORD *)&this->f08[20] = 0u;
  *(_OWORD *)&this->f08[22] = 0u;
  sub_1024A7F1C(a1: &this->f08[24]);
  sub_1024A8078(a1: &this->f08[32]);
  this->f08[54] = 0;
  this->f08[55] = 0;
  sub_102218D08(a1: &this->f08[88]);
  sub_102218D08(a1: (char *)&this->f08[88] + 4);
  sub_102218D08(a1: &this->f08[89]);
  sub_102218D08(a1: (char *)&this->f08[89] + 4);
  sub_102218D08(a1: &this->f08[90]);
  sub_102218D08(a1: (char *)&this->f08[90] + 4);
  sub_102218D08(a1: &this->f08[91]);
  this->f08[46] = 0;
  LODWORD(this->f08[47]) = 0;
  *(_OWORD *)&this->f08[86] = 0u;
  *(_OWORD *)&this->f08[79] = 0u;
  *(_OWORD *)&this->f08[81] = 0u;
  *(_OWORD *)&this->f08[83] = 0u;
  LODWORD(this->f08[85]) = 0;
  HIDWORD(this->f08[91]) = 1;
  *(_OWORD *)&this->f08[92] = 0u;
  return (__int64)this;
}
