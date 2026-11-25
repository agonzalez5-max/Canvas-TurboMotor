// label: PWCanvasView_ctor
// addr: 0x1029998ac
// vfunc_source: decompile
__int64 __fastcall sub_1029998AC(__int64 a1)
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
  *(_DWORD *)(a1 + 856) = 0;
  sub_1021BB728(a1, a2: 7);
  sub_1021BB730(a1, a2: 59);
  *(_DWORD *)(a1 + 648) = 0;
  *(_QWORD *)(a1 + 640) = 3;
  *(_QWORD *)(a1 + 784) = 0x100000001LL;
  return a1;
}
