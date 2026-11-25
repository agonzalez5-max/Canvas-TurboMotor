// PWColorSet__ctor @ 0x1031cfd70
__int64 __fastcall PWColorSet__ctor(PWColorSet *this)
{
  this->vptr = off_104A91680;
  sub_10311C38C(a1: this->f08);
  LOBYTE(this->f08[6]) = 0;
  HIDWORD(this->f08[6]) = 0;
  sub_10311C38C(a1: &this->f08[7]);
  this->f08[13] = 0;
  this->f08[14] = 0;
  this->f08[15] = 0;
  return (__int64)this;
}
