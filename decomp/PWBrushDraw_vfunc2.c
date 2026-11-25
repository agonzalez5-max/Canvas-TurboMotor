// label: PWBrushDraw_vfunc2
// addr: 0x1024a06b4
// vfunc_source: decompile
__int64 __fastcall sub_1024A06B4(__int64 a1, __int64 a2, __int64 a3)
{
  __int64 result; // x0
  __int64 v7; // x8
  __int64 v8; // x0
  __int64 v9; // x8
  __int64 v10; // [xsp+0h] [xbp-40h] BYREF
  _QWORD v11[2]; // [xsp+8h] [xbp-38h] BYREF
  __int64 v12; // [xsp+18h] [xbp-28h] BYREF

  *(_DWORD *)(a1 + 256) = *(_DWORD *)(a3 + 64);
  sub_1024A07A0();
  result = *(_QWORD *)(a1 + 232);
  if ( result != 0 )
  {
    v7 = *(_QWORD *)(a3 + 8);
    v11[1] = *(_QWORD *)a3;
    v12 = v7;
    if ( v7 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v7 + 8), 1u, memory_order_relaxed);
    sub_1024AC87C();
    sub_10001022C(a1: &v12);
    v8 = *(_QWORD *)(a1 + 232);
    v9 = *(_QWORD *)(a3 + 24);
    v10 = *(_QWORD *)(a3 + 16);
    v11[0] = v9;
    if ( v9 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v9 + 8), 1u, memory_order_relaxed);
    sub_1024AC8A4(a1: v8, a2: &v10, a3: *(_QWORD *)(a3 + 40));
    sub_10001022C(a1: v11);
    sub_1024A0874(a1, a2, a3: a3 + 48, a4: a3 + 32, a5: 1, a6: *(double *)(a3 + 72));
    return sub_1024AC928(a1: *(_QWORD *)(a1 + 232));
  }
  return result;
}
