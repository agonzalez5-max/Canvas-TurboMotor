// label: PW3DCOpenGLRenderingManager_ctor
// addr: 0x102013e84
// vfunc_source: decompile
_QWORD *__fastcall sub_102013E84(_QWORD *a1, _QWORD *a2)
{
  void *v4; // x21
  __int64 v5; // x8

  *a1 = off_104A26848;
  v4 = operator new(__sz: 8u);
  sub_1020121DC();
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: a1 + 1,
    a2: v4);
  v5 = a2[1];
  a1[3] = *a2;
  a1[4] = v5;
  if ( v5 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v5 + 8), 1u, memory_order_relaxed);
  return a1;
}
