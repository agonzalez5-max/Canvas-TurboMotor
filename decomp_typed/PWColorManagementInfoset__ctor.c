// PWColorManagementInfoset__ctor @ 0x1020a7920
__int64 __fastcall PWColorManagementInfoset__ctor(PWColorManagementInfoset *this)
{
  PWColorManagementInfoset *v2; // x20

  this->vptr = off_104A29DF0;
  v2 = this + 2;
  sub_10311C38C(a1: &this->f10);
  sub_10311C38C(a1: v2);
  this->f08 = 0x100000002LL;
  return (__int64)this;
}
