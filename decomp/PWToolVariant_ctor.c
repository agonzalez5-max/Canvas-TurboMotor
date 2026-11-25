// label: PWToolVariant_ctor
// addr: 0x102e45e94
// vfunc_source: decompile
double __fastcall sub_102E45E94(__int64 a1, _QWORD *a2, int a3, double a4, __n128 a5)
{
  __int64 v5; // x8

  *(_QWORD *)(a1 + 24) = 0;
  *(_QWORD *)(a1 + 32) = 0;
  *(_QWORD *)(a1 + 16) = 0;
  *(_QWORD *)a1 = off_104A78290;
  *(_QWORD *)(a1 + 8) = a1 + 16;
  *(_QWORD *)(a1 + 40) = 0;
  *(_QWORD *)(a1 + 48) = 0;
  v5 = a2[1];
  *(_QWORD *)(a1 + 56) = *a2;
  *(_QWORD *)(a1 + 64) = v5;
  if ( v5 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v5 + 12), 1u, memory_order_relaxed);
  a5.n128_u64[0] = 0;
  *(_OWORD *)(a1 + 80) = 0u;
  *(__n128 *)(a1 + 96) = a5;
  *(_DWORD *)(a1 + 72) = a3;
  return 0.0;
}
