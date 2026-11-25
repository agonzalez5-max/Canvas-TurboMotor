// PW3DCOpenGLRenderingManager__ctor @ 0x102013e84
__int64 __fastcall PW3DCOpenGLRenderingManager__ctor(PW3DCOpenGLRenderingManager *this, void *a2)
{
  void *v4; // x21
  atomic_uint *v5; // x8

  this->vptr = off_104A26848;
  v4 = operator new(__sz: 8u);
  sub_1020121DC();
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: &this->m_bufferManager,
    a2: v4);
  v5 = *((atomic_uint **)a2 + 1);
  this->m_renderer = *(void **)a2;
  this->m_rendererCtrl = v5;
  if ( v5 != nullptr )
    atomic_fetch_add_explicit(v5 + 2, 1u, memory_order_relaxed);
  return (__int64)this;
}
