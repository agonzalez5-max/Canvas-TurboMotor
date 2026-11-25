// label: PWUndoModel_ctor
// addr: 0x103399f98
// vfunc_source: decompile
__int64 __fastcall sub_103399F98(__int64 a1, int a2)
{
  __int64 v4; // x0

  v4 = sub_1021250C0(a1);
  *(_QWORD *)v4 = off_104AA9A50;
  *(_QWORD *)(v4 + 96) = 0;
  *(_QWORD *)(v4 + 104) = 0;
  *(_OWORD *)(v4 + 120) = 0u;
  *(_OWORD *)(v4 + 136) = 0u;
  *(_OWORD *)(v4 + 152) = 0u;
  sub_1021B03A0(a1: v4 + 168);
  sub_10218A0DC(a1: a1 + 208);
  *(_DWORD *)(a1 + 112) = a2;
  *(_QWORD *)(a1 + 200) = 200;
  return a1;
}
