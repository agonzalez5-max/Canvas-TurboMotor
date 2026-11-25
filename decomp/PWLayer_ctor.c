// label: PWLayer_ctor
// addr: 0x102572030
// vfunc_source: decompile
__int64 __fastcall sub_102572030(__int64 a1, __int64 *x1_0, __int64 *x2_0, int a4)
{
  __int64 v5; // x8
  __int64 v6; // x8
  __int64 a3; // [xsp+8h] [xbp-58h] BYREF
  __int64 v9; // [xsp+10h] [xbp-50h] BYREF
  __int64 a2; // [xsp+18h] [xbp-48h] BYREF
  __int64 v11; // [xsp+20h] [xbp-40h] BYREF
  _BYTE v12[8]; // [xsp+28h] [xbp-38h] BYREF

  v5 = x1_0[1];
  a2 = *x1_0;
  v11 = v5;
  if ( v5 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v5 + 8), 1u, memory_order_relaxed);
  v6 = x2_0[1];
  a3 = *x2_0;
  v9 = v6;
  if ( v6 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v6 + 8), 1u, memory_order_relaxed);
  PWElement__ctor(this: (PWElement *)a1, &a2, &a3, a4);
  sub_10001022C(a1: &v9);
  sub_10001022C(a1: &v11);
  *(_QWORD *)a1 = off_104A4C3F0;
  *(_QWORD *)(a1 + 120) = 0;
  *(_QWORD *)(a1 + 112) = a1 + 120;
  *(_QWORD *)(a1 + 88) = 0;
  *(_QWORD *)(a1 + 96) = 0;
  *(_QWORD *)(a1 + 128) = 0;
  *(_QWORD *)(a1 + 144) = 0;
  *(_QWORD *)(a1 + 136) = a1 + 144;
  *(_QWORD *)(a1 + 152) = 0;
  *(_OWORD *)(a1 + 160) = 0u;
  *(_OWORD *)(a1 + 176) = 0u;
  *(_OWORD *)(a1 + 192) = 0u;
  *(_OWORD *)(a1 + 208) = 0u;
  *(_OWORD *)(a1 + 224) = 0u;
  *(_OWORD *)(a1 + 240) = 0u;
  *(_OWORD *)(a1 + 256) = 0u;
  *(_OWORD *)(a1 + 272) = 0u;
  *(_OWORD *)(a1 + 288) = 0u;
  *(_QWORD *)(a1 + 304) = 0;
  *(_QWORD *)(a1 + 312) = a1 + 312;
  *(_QWORD *)(a1 + 320) = a1 + 312;
  *(_QWORD *)(a1 + 328) = 0;
  sub_10311C38C(a1: a1 + 336);
  sub_102218D08(a1: a1 + 460);
  sub_102218D08(a1: a1 + 464);
  sub_102218D08(a1: a1 + 468);
  *(_QWORD *)(a1 + 528) = 0;
  *(_OWORD *)(a1 + 496) = 0u;
  *(_OWORD *)(a1 + 512) = 0u;
  *(_OWORD *)(a1 + 480) = 0u;
  core::fmt::builders::DebugList::entry::hb7d0459d31dc76fe();
  *(_BYTE *)(a1 + 552) = 0;
  *(_DWORD *)(a1 + 556) = 0;
  *(_BYTE *)(a1 + 576) = 0;
  *(_DWORD *)(a1 + 104) = 0;
  *(_QWORD *)(a1 + 384) = 0;
  *(_QWORD *)(a1 + 392) = 0;
  *(_DWORD *)(a1 + 400) = 1;
  *(_OWORD *)(a1 + 432) = 0u;
  *(_OWORD *)(a1 + 404) = 0u;
  *(_OWORD *)(a1 + 420) = 0u;
  *(_QWORD *)(a1 + 448) = 256;
  *(_DWORD *)(a1 + 456) = 0;
  *(_QWORD *)(a1 + 472) = 0;
  sub_1025722AC(a1: a1 + 576, a2: v12);
  *(_BYTE *)(a1 + 552) = 0;
  *(_QWORD *)(a1 + 560) = 0;
  *(_DWORD *)(a1 + 568) = 0;
  return a1;
}
