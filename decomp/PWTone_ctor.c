// label: PWTone_ctor
// addr: 0x10274dc34
// vfunc_source: decompile
__int64 __fastcall sub_10274DC34(__int64 a1)
{
  __int64 v2; // x8
  __n128 v3; // q0
  __n128 v4; // q1
  __int64 v5; // x9
  __int64 v6; // x10
  __int64 v7; // x11
  __int64 v8; // x9

  *(_QWORD *)a1 = off_104A52578;
  *(_QWORD *)(a1 + 696) = 0;
  *(_QWORD *)(a1 + 712) = 0;
  *(_QWORD *)(a1 + 704) = 0;
  *(_OWORD *)(a1 + 8) = xmmword_104544D00;
  *(_QWORD *)(a1 + 24) = 0x404E000000000000LL;
  *(_QWORD *)(a1 + 68) = 0;
  *(_QWORD *)(a1 + 60) = 0;
  *(_QWORD *)(a1 + 100) = 0;
  *(_QWORD *)(a1 + 92) = 0;
  *(_OWORD *)(a1 + 76) = xmmword_1042E6160;
  *(_OWORD *)(a1 + 32) = xmmword_104544D10;
  *(_QWORD *)(a1 + 48) = 0;
  *(_DWORD *)(a1 + 56) = 255;
  *(_OWORD *)(a1 + 108) = xmmword_104544D20;
  *(_OWORD *)(a1 + 124) = xmmword_104544D30;
  *(_DWORD *)(a1 + 140) = 0;
  *(_DWORD *)(a1 + 384) = 2;
  *(_QWORD *)(a1 + 392) = 0x4014000000000000LL;
  *(_QWORD *)(a1 + 400) = 0x4059000000000000LL;
  *(_OWORD *)(a1 + 408) = xmmword_1042FB3C0;
  v2 = 424;
  v3.n128_u64[0] = 0x1010101010101010LL;
  v3.n128_u64[1] = 0x1010101010101010LL;
  v4 = (__n128)xmmword_104375940;
  do
  {
    *(__n128 *)(a1 + v2) = v4;
    v4 = (__n128)vaddq_s8((int8x16_t)v4, (int8x16_t)v3);
    v2 += 16;
  }
  while ( v2 != 680 );
  *(_DWORD *)(a1 + 680) = 1;
  *(_QWORD *)(a1 + 688) = 0x4082C00000000000LL;
  sub_10274E138(a1: a1 + 696, a2: 4, a3: v3, a4: v4);
  v5 = *(_QWORD *)(a1 + 696);
  if ( (int)(954437177 * ((unsigned __int64)(*(_QWORD *)(a1 + 704) - v5) >> 3)) >= 1 )
  {
    v6 = 0;
    v7 = 0;
    do
    {
      v8 = v5 + v6;
      *(_OWORD *)(v8 + 16) = 0u;
      *(_OWORD *)(v8 + 32) = 0u;
      *(_OWORD *)v8 = 0u;
      *(_QWORD *)(v8 + 56) = *(_QWORD *)(v8 + 48);
      ++v7;
      v5 = *(_QWORD *)(a1 + 696);
      v6 += 72;
    }
    while ( v7 < (int)(954437177 * ((unsigned __int64)(*(_QWORD *)(a1 + 704) - v5) >> 3)) );
  }
  *(_DWORD *)(a1 + 720) = 0;
  return a1;
}
