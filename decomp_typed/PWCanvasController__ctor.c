// PWCanvasController__ctor @ 0x1028f31f8
__int64 __fastcall PWCanvasController__ctor(PWCanvasController *this)
{
  _QWORD *v2; // x0
  __int128 v3; // q0

  v2 = (_QWORD *)sub_1033A68AC();
  v2[33] = 0;
  v2[34] = 0;
  *v2 = off_104A5A320;
  sub_10218A0DC(a1: v2 + 37);
  sub_1029038F8(a1: &this->f08[44]);
  sub_102B1F940(a1: &this->f08[67]);
  *(_OWORD *)&this->f08[71] = 0u;
  *(_OWORD *)&this->f08[73] = 0u;
  *(_OWORD *)&this->f08[34] = xmmword_104317BB0;
  *(_QWORD *)&v3 = 0x100000001LL;
  *((_QWORD *)&v3 + 1) = 0x100000001LL;
  *(_OWORD *)&this->f08[75] = v3;
  this->f08[77] = 0;
  LODWORD(this->f08[78]) = 0;
  return (__int64)this;
}
