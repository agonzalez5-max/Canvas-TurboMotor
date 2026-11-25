// label: PWAILIANetwork_v2
// addr: 0x102023bc4
// vfunc_source: decompile
__int64 __fastcall sub_102023BC4(__int64 a1)
{
  __int64 v2; // x8

  v2 = *(_QWORD *)(a1 + 8);
  *(_DWORD *)(v2 + 56) = 0;
  sub_10311C9FC(a1: v2 + 64);
  return (*(_QWORD *)(*(_QWORD *)(a1 + 8) + 16LL) - *(_QWORD *)(*(_QWORD *)(a1 + 8) + 8LL)) >> 2;
}
