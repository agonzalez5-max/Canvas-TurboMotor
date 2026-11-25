// label: PWCompositeGray_ctor
// addr: 0x10365b17c
// vfunc_source: decompile
double __fastcall sub_10365B17C(__int64 a1)
{
  double result; // d0

  *(_QWORD *)a1 = &off_104AB5750;
  *(_OWORD *)(a1 + 8) = 0u;
  *(_OWORD *)(a1 + 24) = 0u;
  *(_OWORD *)(a1 + 36) = 0u;
  *(_OWORD *)(a1 + 52) = xmmword_1045901B0;
  *(_OWORD *)(a1 + 68) = xmmword_104590130;
  *(_QWORD *)(a1 + 96) = 0;
  *(_QWORD *)(a1 + 104) = 0;
  *(_QWORD *)(a1 + 88) = 0;
  *(_DWORD *)(a1 + 112) = 0;
  *(_QWORD *)&result = 0x2100000021LL;
  return result;
}
