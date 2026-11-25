// label: PWGaussianBlurFilterPass_getsize
// addr: 0x102acfadc
// vfunc_source: decompile
__int64 __fastcall sub_102ACFADC(__int64 a1)
{
  __int64 result; // x0

  result = sub_10252C5DC(a1: a1 + 48);
  if ( (_DWORD)result != 0 )
    result = sub_10252B5F8(a1: a1 + 48);
  *(_QWORD *)(a1 + 8) = 0;
  *(_DWORD *)(a1 + 16) = 0;
  *(_QWORD *)(a1 + 32) = *(_QWORD *)(a1 + 24);
  return result;
}
