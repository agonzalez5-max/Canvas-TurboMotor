// label: PW3DCOpenGLRenderingManager_v2
// addr: 0x102013fc8
// vfunc_source: decompile
__int64 __usercall sub_102013FC8@<X0>(__int64 result@<X0>, _QWORD *a2@<X8>)
{
  __int64 v2; // x9

  v2 = *(_QWORD *)(result + 16);
  *a2 = *(_QWORD *)(result + 8);
  a2[1] = v2;
  if ( v2 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v2 + 8), 1u, memory_order_relaxed);
  return result;
}
