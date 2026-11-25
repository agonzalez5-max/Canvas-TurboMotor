// label: PWBrushStyle_ctor_cand_0xb64
// addr: 0x1024c0b64
// vfunc_source: decompile
__int64 __fastcall sub_1024C0B64(__int64 a1, __int64 *a2, __int64 *a3)
{
  __int64 v4; // x8
  __int64 v5; // x8
  __int64 v12; // [xsp+0h] [xbp-40h] BYREF
  __int64 v13; // [xsp+8h] [xbp-38h] BYREF
  __int64 v14; // [xsp+10h] [xbp-30h] BYREF
  __int64 v15; // [xsp+18h] [xbp-28h] BYREF

  v4 = a2[1];
  v14 = *a2;
  v15 = v4;
  if ( v4 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v4 + 8), 1u, memory_order_relaxed);
  v5 = a3[1];
  v12 = *a3;
  v13 = v5;
  if ( v5 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v5 + 8), 1u, memory_order_relaxed);
  sub_103671574(a1, a2: &v14, a3: &v12);
  sub_10001022C(a1: &v13);
  sub_10001022C(a1: &v15);
  *(_QWORD *)a1 = off_104A495F0;
  *(_OWORD *)(a1 + 88) = 0u;
  *(_OWORD *)(a1 + 104) = 0u;
  sub_1024AF400(a1: a1 + 136);
  sub_1024AF400(a1: a1 + 224);
  sub_1024AF400(a1: a1 + 320);
  sub_1024AF400(a1: a1 + 432);
  sub_1024AF400(a1: a1 + 536);
  *(_OWORD *)(a1 + 672) = 0u;
  *(_QWORD *)(a1 + 696) = 0;
  *(_OWORD *)(a1 + 704) = 0u;
  *(_QWORD *)(a1 + 720) = 0x3FF0000000000000LL;
  *(_QWORD *)(a1 + 760) = 0;
  *(_OWORD *)(a1 + 728) = 0u;
  *(_OWORD *)(a1 + 744) = 0u;
  sub_1024AF400(a1: a1 + 776);
  sub_1024AF400(a1: a1 + 888);
  sub_1024AF400(a1: a1 + 984);
  sub_1024AF400(a1: a1 + 1096);
  sub_1024AF400(a1: a1 + 1192);
  sub_1024AF400(a1: a1 + 1288);
  sub_1024AF400(a1: a1 + 1384);
  sub_1024AF400(a1: a1 + 1480);
  sub_1024AF400(a1: a1 + 1584);
  sub_1024AF400(a1: a1 + 1680);
  *(_OWORD *)(a1 + 1776) = 0u;
  *(_QWORD *)(a1 + 120) = 0;
  *(_DWORD *)(a1 + 128) = 116224;
  *(_QWORD *)(a1 + 312) = 0x3FF0000000000000LL;
  __asm { FMOV V1.2D, #1.0 }
  *(_OWORD *)(a1 + 416) = _Q1;
  *(_DWORD *)(a1 + 520) = 2;
  *(_QWORD *)(a1 + 408) = 2;
  *(_QWORD *)(a1 + 528) = 0x3FF0000000000000LL;
  *(_QWORD *)(a1 + 624) = 0;
  *(_DWORD *)(a1 + 632) = 0;
  *(_OWORD *)(a1 + 640) = xmmword_1042F2DD0;
  *(_DWORD *)(a1 + 656) = 0;
  *(_QWORD *)(a1 + 664) = 0x3FF0000000000000LL;
  *(_QWORD *)(a1 + 688) = &_mh_execute_header;
  *(_QWORD *)(a1 + 768) = 0x3FF0000000000000LL;
  *(_OWORD *)(a1 + 864) = 0u;
  *(_QWORD *)(a1 + 880) = 0x3FF0000000000000LL;
  *(_QWORD *)(a1 + 976) = 0x3FF0000000000000LL;
  *(_QWORD *)(a1 + 1072) = 0;
  *(_DWORD *)(a1 + 1080) = 0;
  *(_QWORD *)(a1 + 1088) = 0;
  *(_QWORD *)(a1 + 1184) = 0;
  *(_QWORD *)(a1 + 1280) = 0;
  *(_QWORD *)(a1 + 1376) = 0;
  *(_QWORD *)(a1 + 1472) = 0;
  *(_QWORD *)(a1 + 1568) = 1;
  *(_QWORD *)(a1 + 1576) = 0x3FF0000000000000LL;
  *(_QWORD *)(a1 + 1672) = 0x3FF0000000000000LL;
  *(_QWORD *)(a1 + 1768) = 0x3FF0000000000000LL;
  *(_DWORD *)(a1 + 1792) = 0;
  *(_QWORD *)(a1 + 1800) = 0x3FF0000000000000LL;
  *(_DWORD *)(a1 + 1808) = 0;
  *(_OWORD *)(a1 + 1816) = 0u;
  *(_OWORD *)(a1 + 1840) = xmmword_1042F2DD0;
  *(_QWORD *)(a1 + 1832) = 0;
  return a1;
}
