// label: PWElement_ctor
// addr: 0x103671574
// vfunc_source: decompile
__int64 __fastcall sub_103671574(__int64 a1, _QWORD *a2, _QWORD *a3, int a4)
{
  *(_QWORD *)a1 = off_104AB6428;
  *(_OWORD *)(a1 + 40) = 0u;
  *(_OWORD *)(a1 + 24) = 0u;
  *(_QWORD *)(a1 + 56) = a1 + 56;
  *(_QWORD *)(a1 + 64) = a1 + 56;
  *(_QWORD *)(a1 + 72) = 0;
  *(_QWORD *)(a1 + 24) = *a3;
  sub_10005A220(a1: a1 + 32, a2: a3 + 1);
  *(_DWORD *)(a1 + 8) = a4;
  *(_QWORD *)(a1 + 12) = 0xFFFFFFFFLL;
  *(_QWORD *)(a1 + 80) = 0;
  if ( *a2 != 0 )
  {
    *(_QWORD *)(a1 + 40) = *a2;
    sub_10005A220(a1: a1 + 48, a2: a2 + 1);
    if ( a4 == 0 )
      *(_DWORD *)(a1 + 8) = sub_103674668(a1: *a2);
  }
  return a1;
}
