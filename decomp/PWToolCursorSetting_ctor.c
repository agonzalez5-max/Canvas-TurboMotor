// label: PWToolCursorSetting_ctor
// addr: 0x102e10798
// vfunc_source: decompile
double __fastcall sub_102E10798(__int64 a1)
{
  double result; // d0

  *(_QWORD *)a1 = &off_104A76FF8;
  *(_OWORD *)(a1 + 8) = xmmword_104317BC0;
  *(_OWORD *)(a1 + 24) = xmmword_104565DA0;
  *(_OWORD *)(a1 + 40) = xmmword_104565DB0;
  *(_DWORD *)(a1 + 56) = 0;
  *(_QWORD *)&result = 0x100000002LL;
  return result;
}
