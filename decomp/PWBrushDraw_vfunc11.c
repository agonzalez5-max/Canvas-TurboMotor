// label: PWBrushDraw_vfunc11
// addr: 0x1024a39a4
// vfunc_source: decompile
__int64 __fastcall sub_1024A39A4(__int64 result, _OWORD *a2, __int64 *a3)
{
  __int64 v5; // x19
  __int64 v6; // x1
  __int64 v7; // x0
  __int64 v8; // x8
  __int64 v9; // x0
  __int64 v10; // x8
  __int64 v11; // x21
  __int64 v12; // [xsp+0h] [xbp-80h] BYREF
  __int64 v13; // [xsp+8h] [xbp-78h] BYREF
  __int64 v14; // [xsp+10h] [xbp-70h] BYREF
  __int64 v15; // [xsp+18h] [xbp-68h] BYREF
  __int64 v16; // [xsp+20h] [xbp-60h] BYREF
  __int64 v17; // [xsp+28h] [xbp-58h] BYREF
  __int128 v18; // [xsp+30h] [xbp-50h] BYREF
  _QWORD v19[2]; // [xsp+40h] [xbp-40h] BYREF
  __int128 v20; // [xsp+50h] [xbp-30h] BYREF

  if ( a2 != nullptr )
  {
    v5 = result;
    *(_DWORD *)(result + 256) = *((_DWORD *)a3 + 16);
    *(_QWORD *)(result + 24) = a3[4];
    *(_DWORD *)(result + 212) = 0;
    v20 = *((_OWORD *)a3 + 3);
    v19[0] = sub_10368A964(a1: *a3);
    v19[1] = v6;
    result = sub_10221B560(a1: &v20, a2: v19);
    if ( (_DWORD)result != 0 )
    {
      *(_OWORD *)(v5 + 8) = v20;
      sub_10221B278(a1: v5 + 8, a2: *(unsigned int *)(v5 + 24), a3: *(unsigned int *)(v5 + 28));
      v18 = a2[5];
      result = sub_10221B560(a1: v5 + 8, a2: &v18);
      if ( (_DWORD)result != 0 )
      {
        sub_1024A07A0(a1: v5);
        result = *(_QWORD *)(v5 + 232);
        if ( result != 0 )
        {
          sub_1024AC90C(a1: result, a2: &v20);
          v7 = *(_QWORD *)(v5 + 232);
          v8 = a3[1];
          v16 = *a3;
          v17 = v8;
          if ( v8 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v8 + 8), 1u, memory_order_relaxed);
          sub_1024AC87C(a1: v7, a2: &v16);
          sub_10001022C(a1: &v17);
          v9 = *(_QWORD *)(v5 + 232);
          v10 = a3[3];
          v14 = a3[2];
          v15 = v10;
          if ( v10 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v10 + 8), 1u, memory_order_relaxed);
          sub_1024AC8A4(a1: v9, a2: &v14, a3: a3[5]);
          sub_10001022C(a1: &v15);
          result = sub_1024A3BF0(a1: v5, a2, a3: a3[4]);
          if ( *(_QWORD *)(v5 + 88) != 0 )
          {
            sub_1024ACA3C(a1: *(_QWORD *)(v5 + 232), a2: 0, a3: 0, a4: 0, a5: 0, a6: 0, a7: 0);
            sub_1024A1A74(a1: v5, a2: 1, a3: 0);
            v11 = *(_QWORD *)(v5 + 304);
            if ( v11 != 0 )
            {
              sub_1024AC43C(a1: &v12, a2: *(_QWORD *)(v5 + 232), a3: 0);
              sub_10250F3B8(a1: v11, a2: &v12, a3: v20, a4: *((_QWORD *)&v20 + 1));
              sub_10001022C(a1: &v13);
            }
            (*(void (__fastcall **)(_OWORD *, __int64))(*(_QWORD *)a2 + 232LL))(a1: a2, a2: v5);
            sub_1024A1B5C(a1: v5, a2: *(unsigned int *)(v5 + 616));
            sub_1024A1EBC(a1: v5, a2: &v20);
            sub_1024A2004(a1: v5, a2: v20, a3: *((_QWORD *)&v20 + 1), a4: 1);
            return sub_1024AC928(a1: *(_QWORD *)(v5 + 232));
          }
        }
      }
    }
  }
  return result;
}
