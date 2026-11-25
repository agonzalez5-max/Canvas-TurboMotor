// PW3DCOpenGLRenderer__ctor @ 0x1020127e8
__int64 __fastcall PW3DCOpenGLRenderer__ctor(PW3DCOpenGLRenderer *this, void *a2)
{
  void *v4; // x21
  atomic_uint *v5; // x8

  this->vptr = off_104A26708;
  v4 = operator new(__sz: 0x348u);
  sub_102013134();
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: &this->m_glCtx,
    a2: v4);
  v5 = *((atomic_uint **)a2 + 1);
  this->m_renderer = *(void **)a2;
  this->m_rendererCtrl = v5;
  if ( v5 != nullptr )
    atomic_fetch_add_explicit(v5 + 2, 1u, memory_order_relaxed);
  this->m_drawCount = 0;
  return (__int64)this;
}
