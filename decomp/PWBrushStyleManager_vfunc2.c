// label: PWBrushStyleManager_vfunc2
// addr: 0x1024cbbac
// vfunc_source: decompile
__int64 __usercall sub_1024CBBAC@<X0>(__int64 a1@<X0>, _QWORD *a2@<X8>)
{
  __int64 v2; // x10
  __int64 v3; // x11
  __int64 v4; // x14
  bool v5; // zf
  __int64 v6; // x11
  __int64 v8; // [xsp+8h] [xbp-8h] BYREF

  v2 = *(_QWORD *)(a1 + 96);
  v8 = v2;
  if ( v2 != 0 )
  {
    v3 = *(unsigned int *)(v2 + 8);
    while ( (_DWORD)v3 != 0 )
    {
      v4 = v3;
      atomic_compare_exchange_strong_explicit(
        (atomic_uint *volatile)(v2 + 8),
        (unsigned int *)&v4,
        v3 + 1,
        memory_order_relaxed,
        memory_order_relaxed);
      v5 = (_DWORD)v4 == (_DWORD)v3;
      v3 = v4;
      if ( v5 )
      {
        v6 = *(_QWORD *)(a1 + 88);
        goto LABEL_9;
      }
    }
    v2 = 0;
  }
  v6 = 0;
LABEL_9:
  *a2 = v6;
  a2[1] = v2;
  v8 = 0;
  return sub_10001022C(a1: &v8);
}
