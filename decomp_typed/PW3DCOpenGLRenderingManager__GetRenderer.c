// PW3DCOpenGLRenderingManager__GetRenderer @ 0x102013fc8
__int64 __fastcall PW3DCOpenGLRenderingManager__GetRenderer(PW3DCOpenGLRenderingManager *this, void *a2)
{
  void **v2; // x8
  atomic_uint *m_bufferManagerCtrl; // x9

  m_bufferManagerCtrl = (atomic_uint *)this->m_bufferManagerCtrl;
  *v2 = this->m_bufferManager;
  v2[1] = m_bufferManagerCtrl;
  if ( m_bufferManagerCtrl != nullptr )
    atomic_fetch_add_explicit(m_bufferManagerCtrl + 2, 1u, memory_order_relaxed);
  return (__int64)this;
}
