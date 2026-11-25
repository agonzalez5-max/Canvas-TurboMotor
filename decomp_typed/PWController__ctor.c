// PWController__ctor @ 0x1020b5f8c
__int64 __fastcall PWController__ctor(PWController *this)
{
  void *v2; // x20
  __int128 v3; // q0
  __int128 v4; // q1
  void *v5; // x20
  __int128 v6; // q0
  __int128 v7; // q1
  __int128 v9; // [xsp+0h] [xbp-40h] BYREF
  __int128 v10; // [xsp+10h] [xbp-30h] BYREF

  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: this->f08,
    a2: 0);
  this->vptr = off_104A2A398;
  *(_OWORD *)&this->f08[2] = 0u;
  *(_OWORD *)&this->f08[4] = 0u;
  *(_OWORD *)&this->f08[6] = 0u;
  *(_OWORD *)&this->f08[8] = 0u;
  *(_OWORD *)&this->f08[10] = 0u;
  v2 = operator new(__sz: 0x68u);
  sub_1020B69D8(a1: v2, a2: this, a3: sub_1020B6100, a4: 0);
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: &v9,
    a2: v2);
  v3 = v9;
  v9 = 0u;
  v4 = *(_OWORD *)&this->f08[8];
  *(_OWORD *)&this->f08[8] = v3;
  v10 = v4;
  sub_10001022C(a1: (char *)&v10 + 8);
  sub_10001022C(a1: (char *)&v9 + 8);
  v5 = operator new(__sz: 0x90u);
  sub_1020B6B98(a1: v5, a2: this, a3: 64, a4: 1, a5: 72, a6: 1, a7: 80, a8: 1);
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: &v9,
    a2: v5);
  v6 = v9;
  v9 = 0u;
  v7 = *(_OWORD *)&this->f08[10];
  *(_OWORD *)&this->f08[10] = v6;
  v10 = v7;
  sub_10001022C(a1: (char *)&v10 + 8);
  sub_10001022C(a1: (char *)&v9 + 8);
  return (__int64)this;
}
