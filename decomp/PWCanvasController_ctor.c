// label: PWCanvasController_ctor
// addr: 0x1028f31f8
// vfunc_source: decompile
__int64 __fastcall sub_1028F31F8(__int64 a1)
{
  _QWORD *v2; // x0
  __int128 v3; // q0

  v2 = (_QWORD *)sub_1033A68AC();
  v2[33] = 0;
  v2[34] = 0;
  *v2 = off_104A5A320;
  sub_10218A0DC(a1: v2 + 37);
  sub_1029038F8(a1: a1 + 360);
  sub_102B1F940(a1: a1 + 544);
  *(_OWORD *)(a1 + 576) = 0u;
  *(_OWORD *)(a1 + 592) = 0u;
  *(_OWORD *)(a1 + 280) = xmmword_104317BB0;
  *(_QWORD *)&v3 = 0x100000001LL;
  *((_QWORD *)&v3 + 1) = 0x100000001LL;
  *(_OWORD *)(a1 + 608) = v3;
  *(_QWORD *)(a1 + 624) = 0;
  *(_DWORD *)(a1 + 632) = 0;
  return a1;
}
