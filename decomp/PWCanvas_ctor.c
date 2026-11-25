// label: PWCanvas_ctor
// addr: 0x1024e6ec4
// vfunc_source: decompile
__int64 __fastcall sub_1024E6EC4(__int64 a1, __int64 *a2, __int64 *a3)
{
  __int64 v4; // x8
  __int64 v5; // x8
  __int64 v7; // [xsp+0h] [xbp-40h] BYREF
  __int64 v8; // [xsp+8h] [xbp-38h] BYREF
  __int64 v9; // [xsp+10h] [xbp-30h] BYREF
  __int64 v10; // [xsp+18h] [xbp-28h] BYREF

  v4 = a2[1];
  v9 = *a2;
  v10 = v4;
  if ( v4 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v4 + 8), 1u, memory_order_relaxed);
  v5 = a3[1];
  v7 = *a3;
  v8 = v5;
  if ( v5 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v5 + 8), 1u, memory_order_relaxed);
  sub_103671574(a1, a2: &v9, a3: &v7);
  sub_10001022C(a1: &v8);
  sub_10001022C(a1: &v10);
  *(_QWORD *)a1 = off_104A49900;
  *(_QWORD *)(a1 + 112) = 0;
  *(_QWORD *)(a1 + 88) = 0;
  *(_QWORD *)(a1 + 96) = 0;
  *(_QWORD *)(a1 + 104) = a1 + 112;
  *(_QWORD *)(a1 + 144) = 0;
  *(_QWORD *)(a1 + 152) = 0;
  *(_QWORD *)(a1 + 136) = 0;
  *(_QWORD *)(a1 + 120) = 0;
  *(_QWORD *)(a1 + 128) = a1 + 136;
  *(_OWORD *)(a1 + 160) = 0u;
  *(_OWORD *)(a1 + 176) = 0u;
  *(_OWORD *)(a1 + 192) = 0u;
  *(_OWORD *)(a1 + 208) = 0u;
  *(_QWORD *)(a1 + 304) = 0;
  *(_QWORD *)(a1 + 312) = 0;
  *(_QWORD *)(a1 + 328) = 0;
  *(_QWORD *)(a1 + 336) = 0;
  *(_QWORD *)(a1 + 224) = 0;
  *(_DWORD *)(a1 + 232) = 0;
  *(_QWORD *)(a1 + 240) = 0;
  *(_DWORD *)(a1 + 248) = 0;
  *(_QWORD *)(a1 + 356) = 0;
  *(_QWORD *)(a1 + 348) = 0;
  *(_QWORD *)(a1 + 364) = 0xFFFFFFFF00000000LL;
  *(_QWORD *)(a1 + 256) = 0x4052000000000000LL;
  *(_DWORD *)(a1 + 264) = 1;
  *(_QWORD *)(a1 + 272) = &_mh_execute_header;
  *(_DWORD *)(a1 + 280) = 1;
  *(_QWORD *)(a1 + 288) = 0x404E000000000000LL;
  *(_DWORD *)(a1 + 296) = 0;
  *(_DWORD *)(a1 + 320) = 0;
  *(_DWORD *)(a1 + 388) = 0;
  *(_QWORD *)(a1 + 372) = 0;
  *(_QWORD *)(a1 + 380) = 0;
  return a1;
}
