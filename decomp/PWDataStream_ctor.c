// label: PWDataStream_ctor
// addr: 0x10310efdc
// vfunc_source: decompile
__int64 __fastcall sub_10310EFDC(__int64 a1)
{
  _QWORD *v2; // x0

  v2 = (_QWORD *)sub_10311C118(a1, a2: 0x10000, a3: 1, a4: 1);
  *v2 = off_104A88D08;
  sub_10310DCE0(a1: v2 + 3);
  *(_DWORD *)(a1 + 64) = 0;
  return a1;
}
