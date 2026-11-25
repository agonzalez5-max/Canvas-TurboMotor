// label: PWBrushDraw_vfunc13
// addr: 0x1024a3e68
// vfunc_source: decompile
__int64 __fastcall sub_1024A3E68(__int64 a1, _OWORD *a2, __int64 *a3, _DWORD *a4)
{
  __int64 v8; // x0
  __int64 v9; // x8
  __int64 v10; // x0
  __int64 v11; // x8
  __int64 v12; // x1
  __int64 v13; // x20
  __int128 v15; // [xsp+0h] [xbp-90h] BYREF
  _QWORD v16[2]; // [xsp+10h] [xbp-80h] BYREF
  __int64 v17; // [xsp+20h] [xbp-70h] BYREF
  __int64 v18; // [xsp+28h] [xbp-68h] BYREF
  __int128 v19; // [xsp+30h] [xbp-60h] BYREF
  __int64 v20; // [xsp+40h] [xbp-50h] BYREF
  __int64 v21; // [xsp+48h] [xbp-48h] BYREF
  __int64 v22; // [xsp+50h] [xbp-40h] BYREF
  __int64 v23; // [xsp+58h] [xbp-38h] BYREF

  if ( a2 == nullptr )
    return 0;
  *(_DWORD *)(a1 + 256) = *((_DWORD *)a3 + 16);
  sub_1024A07A0(a1);
  v8 = *(_QWORD *)(a1 + 232);
  if ( v8 == 0 )
    return 0;
  v9 = a3[1];
  v22 = *a3;
  v23 = v9;
  if ( v9 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v9 + 8), 1u, memory_order_relaxed);
  sub_1024AC87C(a1: v8, a2: &v22);
  sub_10001022C(a1: &v23);
  v10 = *(_QWORD *)(a1 + 232);
  v11 = a3[3];
  v20 = a3[2];
  v21 = v11;
  if ( v11 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v11 + 8), 1u, memory_order_relaxed);
  sub_1024AC8A4(a1: v10, a2: &v20, a3: a3[5]);
  sub_10001022C(a1: &v21);
  *(_QWORD *)(a1 + 24) = a3[4];
  v19 = *((_OWORD *)a3 + 3);
  sub_1024AC2DC(a1: &v17, a2: *(_QWORD *)(a1 + 232), a3: 0);
  if ( v17 != 0
    && (v16[0] = sub_10368A964(a1: v17), v16[1] = v12, (unsigned int)sub_10221B560(a1: &v19, a2: v16) != 0)
    && (sub_1024AC90C(a1: *(_QWORD *)(a1 + 232), a2: &v19),
        *(_OWORD *)(a1 + 8) = v19,
        sub_10221B278(a1: a1 + 8, a2: *(unsigned int *)(a1 + 24), a3: *(unsigned int *)(a1 + 28)),
        v15 = a2[5],
        (unsigned int)sub_10221B560(a1: a1 + 8, a2: &v15) != 0)
    && (sub_1024A13D4(a1, a2, a3: a3[4], a4: 0, a5: 0, a6: 0, a7: 1, a8: 0), *(_QWORD *)(a1 + 72) != 0) )
  {
    if ( *(_DWORD *)(a1 + 192) != 0
      || *(_DWORD *)(a1 + 208) != 0
      || (*(unsigned int (__fastcall **)(_OWORD *, __int64))(*(_QWORD *)a2 + 224LL))(a1: a2, a2: a1) == 0 )
    {
      v13 = 0;
      *a4 = 0;
    }
    else
    {
      v13 = 1;
    }
  }
  else
  {
    v13 = 0;
  }
  sub_10001022C(a1: &v18);
  return v13;
}
