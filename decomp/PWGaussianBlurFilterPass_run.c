// label: PWGaussianBlurFilterPass_run
// addr: 0x102acf490
// vfunc_source: decompile
double __fastcall sub_102ACF490(__int64 a1, __int64 a2)
{
  unsigned int v4; // w21
  __int64 v5; // x1
  _QWORD *v6; // x21
  _QWORD *v7; // x20
  __int64 v8; // x1
  unsigned __int64 v9; // x0
  __int64 v10; // x8
  double result; // d0
  _QWORD v12[2]; // [xsp+0h] [xbp-A0h] BYREF
  _QWORD v13[2]; // [xsp+10h] [xbp-90h] BYREF
  __int64 v14; // [xsp+20h] [xbp-80h] BYREF
  _QWORD v15[2]; // [xsp+28h] [xbp-78h] BYREF
  __int64 v16; // [xsp+38h] [xbp-68h] BYREF
  _QWORD v17[2]; // [xsp+40h] [xbp-60h] BYREF
  _QWORD v18[2]; // [xsp+50h] [xbp-50h] BYREF
  _QWORD v19[2]; // [xsp+60h] [xbp-40h] BYREF
  __int64 v20; // [xsp+70h] [xbp-30h] BYREF
  __int64 v21; // [xsp+78h] [xbp-28h] BYREF

  *(_QWORD *)(a1 + 8) = 0;
  *(_QWORD *)(a1 + 2352) = *(_QWORD *)(a1 + 2344);
  sub_102C790CC(a1: &v20, a2);
  if ( v20 != 0 && (unsigned int)sub_103687970() == 1 )
  {
    v4 = sub_102C7917C(a1: a2);
    v19[0] = 0;
    v19[1] = v4 | (unsigned __int64)(sub_102C7918C(a1: a2) << 32);
    if ( (unsigned int)sub_102C79114(a1: a2) != 0 )
    {
      v18[0] = sub_102C7912C(a1: a2);
      v18[1] = v5;
      sub_10221B560(a1: v18, a2: v19);
      v17[0] = v20;
      v17[1] = v21;
      if ( v21 != 0 )
        atomic_fetch_add_explicit((atomic_uint *volatile)(v21 + 8), 1u, memory_order_relaxed);
      v6 = v17;
      v16 = sub_102C79158(a1: a2);
      sub_102C790F0(a1: v15, a2);
      v14 = sub_102C79144(a1: a2);
      v7 = v15;
      sub_102ACF6A8(a1, a2: v17, a3: &v16, a4: v15, a5: &v14, a6: v18, a7: *(double *)(a1 + 2352));
    }
    else
    {
      v18[0] = sub_10368A964(a1: v20);
      v18[1] = v8;
      v9 = sub_102C79158(a1: a2);
      sub_10221B278(a1: v18, a2: v9, a3: HIDWORD(v9));
      sub_10221B560(a1: v18, a2: v19);
      v13[0] = v20;
      v13[1] = v21;
      if ( v21 != 0 )
        atomic_fetch_add_explicit((atomic_uint *volatile)(v21 + 8), 1u, memory_order_relaxed);
      v6 = v13;
      v16 = sub_102C79158(a1: a2);
      v12[0] = 0;
      v12[1] = 0;
      v14 = 0;
      v7 = v12;
      sub_102ACF6A8(a1, a2: v13, a3: &v16, a4: v12, a5: &v14, a6: v18, a7: *(double *)(a1 + 2352));
    }
    sub_10001022C(a1: v7 + 1);
    sub_10001022C(a1: v6 + 1);
    v10 = (*(_QWORD *)(a1 + 32) - *(_QWORD *)(a1 + 24)) >> 4;
    *(_DWORD *)(a1 + 12) = 0;
    *(_DWORD *)(a1 + 16) = 0;
    *(_DWORD *)(a1 + 8) = v10;
  }
  *(_QWORD *)&result = sub_10001022C(a1: &v21).n128_u64[0];
  return result;
}
