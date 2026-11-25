// PWModel__ctor @ 0x1021250c0
__int64 __fastcall PWModel__ctor(PWModel *this)
{
  void *v2; // x21
  __int128 v3; // q0
  __int128 v4; // q1
  void *v5; // x21
  __int128 v6; // q0
  __int128 v7; // q1
  __int128 v9; // [xsp+0h] [xbp-40h] BYREF
  __int128 v10; // [xsp+10h] [xbp-30h] BYREF

  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: &this->m_ctx,
    a2: 0);
  this->vptr = off_104A2F960;
  this->m_listHead = (__int64)&this->m_listHead;
  this->m_listTail = (__int64)&this->m_listHead;
  *(_OWORD *)this->f28 = 0u;
  *(_OWORD *)&this->f28[2] = 0u;
  *(_OWORD *)&this->f28[4] = 0u;
  this->f28[6] = 0;
  v2 = operator new(__sz: 0x68u);
  sub_102125A78(a1: v2, a2: this, a3: sub_102125230, a4: 0);
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: &v9,
    a2: v2);
  v3 = v9;
  v9 = 0u;
  v4 = *(_OWORD *)&this->f28[3];
  *(_OWORD *)&this->f28[3] = v3;
  v10 = v4;
  sub_10001022C(a1: (char *)&v10 + 8);
  sub_10001022C(a1: (char *)&v9 + 8);
  v5 = operator new(__sz: 0x90u);
  sub_102125C38(a1: v5, a2: this, a3: 48, a4: 1, a5: 56, a6: 1, a7: 64, a8: 1);
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: &v9,
    a2: v5);
  v6 = v9;
  v9 = 0u;
  v7 = *(_OWORD *)&this->f28[5];
  *(_OWORD *)&this->f28[5] = v6;
  v10 = v7;
  sub_10001022C(a1: (char *)&v10 + 8);
  sub_10001022C(a1: (char *)&v9 + 8);
  return (__int64)this;
}
