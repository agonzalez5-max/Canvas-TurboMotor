// PWCanvasView__ctor @ 0x1029998ac
__int64 __fastcall PWCanvasView__ctor(PWCanvasView *this)
{
  __int64 v2; // x0

  v2 = sub_1021BB384();
  *(_QWORD *)v2 = off_104A5C418;
  *(_QWORD *)(v2 + 616) = 0;
  *(_QWORD *)(v2 + 632) = 0;
  *(_QWORD *)(v2 + 624) = 0;
  *(_DWORD *)(v2 + 732) = 0;
  *(_BYTE *)(v2 + 736) = 0;
  *(_OWORD *)(v2 + 664) = 0u;
  *(_OWORD *)(v2 + 680) = 0u;
  *(_OWORD *)(v2 + 696) = 0u;
  *(_OWORD *)(v2 + 712) = 0u;
  *(_BYTE *)(v2 + 728) = 0;
  *(_OWORD *)(v2 + 744) = 0u;
  *(_OWORD *)(v2 + 760) = 0u;
  *(_QWORD *)(v2 + 776) = 0;
  sub_10218A0DC(a1: v2 + 792);
  LODWORD(this->f08[106]) = 0;
  sub_1021BB728(a1: this, a2: 7);
  sub_1021BB730(a1: this, a2: 59);
  LODWORD(this->f08[80]) = 0;
  this->f08[79] = 3;
  this->f08[97] = 0x100000001LL;
  return (__int64)this;
}
