// label: PWToneRenderer_ctor
// addr: 0x10275639c
// vfunc_source: decompile
__int64 __fastcall sub_10275639C(__int64 a1)
{
  __int64 i; // x21

  *(_QWORD *)a1 = off_104A525D8;
  sub_10274DDC8(a1: a1 + 8);
  for ( i = 0; i != 5264; i += 752 )
    sub_10275F28C(a1: a1 + i + 736);
  *(_OWORD *)(a1 + 6016) = 0u;
  *(_OWORD *)(a1 + 6000) = 0u;
  return a1;
}
