// label: PWBrushHardnessEffect_ctor
// addr: 0x1024abad4
// vfunc_source: decompile
double __fastcall sub_1024ABAD4(__int64 a1, int a2)
{
  double result; // d0

  *(_QWORD *)a1 = off_104A49350;
  *(_QWORD *)(a1 + 8) = 0;
  *(_DWORD *)(a1 + 16) = 1 << a2;
  *(_DWORD *)(a1 + 20) = a2;
  *(_QWORD *)(a1 + 24) = 0xBFF0000000000000LL;
  *(_DWORD *)(a1 + 32) = 0;
  *(_OWORD *)(a1 + 40) = 0u;
  *(_OWORD *)(a1 + 56) = 0u;
  *(_DWORD *)(a1 + 72) = 0;
  *(_OWORD *)(a1 + 76) = xmmword_10453A360;
  *(_QWORD *)&result = 256;
  return result;
}
