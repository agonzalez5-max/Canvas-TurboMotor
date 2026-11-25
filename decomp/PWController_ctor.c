// label: PWController_ctor
// addr: 0x1020b5f8c
// vfunc_source: decompile
__int64 __fastcall sub_1020B5F8C(__int64 a1)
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
    a1: a1 + 8,
    a2: 0);
  *(_QWORD *)a1 = off_104A2A398;
  *(_OWORD *)(a1 + 24) = 0u;
  *(_OWORD *)(a1 + 40) = 0u;
  *(_OWORD *)(a1 + 56) = 0u;
  *(_OWORD *)(a1 + 72) = 0u;
  *(_OWORD *)(a1 + 88) = 0u;
  v2 = operator new(__sz: 0x68u);
  sub_1020B69D8(a1: v2, a2: a1, a3: sub_1020B6100, a4: 0);
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: &v9,
    a2: v2);
  v3 = v9;
  v9 = 0u;
  v4 = *(_OWORD *)(a1 + 72);
  *(_OWORD *)(a1 + 72) = v3;
  v10 = v4;
  sub_10001022C(a1: (char *)&v10 + 8);
  sub_10001022C(a1: (char *)&v9 + 8);
  v5 = operator new(__sz: 0x90u);
  sub_1020B6B98(a1: v5, a2: a1, a3: 64, a4: 1, a5: 72, a6: 1, a7: 80, a8: 1);
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: &v9,
    a2: v5);
  v6 = v9;
  v9 = 0u;
  v7 = *(_OWORD *)(a1 + 88);
  *(_OWORD *)(a1 + 88) = v6;
  v10 = v7;
  sub_10001022C(a1: (char *)&v10 + 8);
  sub_10001022C(a1: (char *)&v9 + 8);
  return a1;
}
