// label: PWCanvasNode_ctor
// addr: 0x102f34328
// vfunc_source: decompile
__int64 __fastcall sub_102F34328(__int64 a1, __int64 *a2, __int64 *a3)
{
  __int64 v4; // x8
  __int64 v5; // x8
  __int64 v7; // [xsp+8h] [xbp-48h] BYREF
  __int64 v8; // [xsp+10h] [xbp-40h] BYREF
  __int64 v9; // [xsp+18h] [xbp-38h] BYREF
  __int64 v10; // [xsp+20h] [xbp-30h] BYREF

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
  *(_QWORD *)a1 = off_104A7F930;
  *(_QWORD *)(a1 + 88) = 0;
  *(_QWORD *)(a1 + 96) = 0;
  *(_OWORD *)(a1 + 112) = 0u;
  *(_OWORD *)(a1 + 128) = 0u;
  *(_OWORD *)(a1 + 144) = 0u;
  *(_QWORD *)(a1 + 160) = 0;
  sub_10311C38C(a1: a1 + 168);
  sub_10311C38C(a1: a1 + 216);
  *(_DWORD *)(a1 + 268) = 0;
  *(_DWORD *)(a1 + 104) = 0;
  *(_BYTE *)(a1 + 272) = 0;
  *(_BYTE *)(a1 + 264) = 0;
  *(_DWORD *)(a1 + 292) = 0;
  *(_QWORD *)(a1 + 284) = 0;
  *(_QWORD *)(a1 + 276) = 0;
  return a1;
}
