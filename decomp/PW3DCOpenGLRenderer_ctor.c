// label: PW3DCOpenGLRenderer_ctor
// addr: 0x1020127e8
// vfunc_source: decompile
__int64 __fastcall sub_1020127E8(__int64 a1, _QWORD *a2)
{
  void *v4; // x21
  __int64 v5; // x8

  *(_QWORD *)a1 = off_104A26708;
  v4 = operator new(__sz: 0x348u);
  sub_102013134();
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: a1 + 8,
    a2: v4);
  v5 = a2[1];
  *(_QWORD *)(a1 + 24) = *a2;
  *(_QWORD *)(a1 + 32) = v5;
  if ( v5 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v5 + 8), 1u, memory_order_relaxed);
  *(_DWORD *)(a1 + 40) = 0;
  return a1;
}
