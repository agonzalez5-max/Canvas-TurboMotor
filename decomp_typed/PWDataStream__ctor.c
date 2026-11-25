// PWDataStream__ctor @ 0x10310efdc
__int64 __fastcall PWDataStream__ctor(PWDataStream *this)
{
  _QWORD *v2; // x0

  v2 = (_QWORD *)sub_10311C118(a1: this, a2: 0x10000, a3: 1, a4: 1);
  *v2 = off_104A88D08;
  sub_10310DCE0(a1: v2 + 3);
  LODWORD(this->f08[7]) = 0;
  return (__int64)this;
}
