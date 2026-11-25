// label: PW3DCameraInfo_ctor
// addr: 0x10228bcf4
// vfunc_source: decompile
__int64 __fastcall sub_10228BCF4(__int64 a1, __int64 *x1_0, __int64 *x2_0, int a4)
{
  __int64 v5; // x8
  __int64 v6; // x8
  __int64 v7; // x22
  __int64 v8; // x0
  __int64 i; // x24
  __int128 v10; // q0
  __int128 v11; // q1
  __int128 v13; // [xsp+0h] [xbp-70h] BYREF
  __int64 a3; // [xsp+10h] [xbp-60h] BYREF
  __int64 v15; // [xsp+18h] [xbp-58h] BYREF
  __int64 a2; // [xsp+20h] [xbp-50h] BYREF
  __int64 v17; // [xsp+28h] [xbp-48h] BYREF
  __int128 v18; // [xsp+30h] [xbp-40h] BYREF

  v5 = x1_0[1];
  a2 = *x1_0;
  v17 = v5;
  if ( v5 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v5 + 8), 1u, memory_order_relaxed);
  v6 = x2_0[1];
  a3 = *x2_0;
  v15 = v6;
  if ( v6 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v6 + 8), 1u, memory_order_relaxed);
  PWElement__ctor(this: (PWElement *)a1, &a2, &a3, a4);
  sub_10001022C(a1: &v15);
  sub_10001022C(a1: &v17);
  v7 = 0;
  *(_OWORD *)(a1 + 88) = 0u;
  *(_OWORD *)(a1 + 104) = 0u;
  *(_QWORD *)a1 = off_104A3A9B8;
  *(_OWORD *)(a1 + 120) = 0u;
  *(_OWORD *)(a1 + 136) = 0u;
  *(_OWORD *)(a1 + 152) = 0u;
  *(_OWORD *)(a1 + 168) = 0u;
  *(_OWORD *)(a1 + 184) = 0u;
  do
  {
    v8 = sub_101CBB810(a1: a1 + v7 + 200);
    v7 += 16;
  }
  while ( v7 != 96 );
  *(_OWORD *)(a1 + 296) = 0u;
  *(_OWORD *)(a1 + 312) = 0u;
  for ( i = 104; i != 200; i += 16 )
  {
    sub_103648380(a1: &v13, a2: v8);
    v10 = v13;
    v13 = 0u;
    v11 = *(_OWORD *)(a1 + i);
    *(_OWORD *)(a1 + i) = v10;
    v18 = v11;
    sub_10001022C(a1: (char *)&v18 + 8);
    sub_10001022C(a1: (char *)&v13 + 8);
  }
  sub_100023BE4(a1: a1 + 88);
  return a1;
}
