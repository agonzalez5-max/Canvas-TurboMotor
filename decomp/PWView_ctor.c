// label: PWView_ctor
// addr: 0x1021bb384
// vfunc_source: decompile
__int64 __fastcall sub_1021BB384(__int64 a1)
{
  __int64 v2; // x0
  void *v3; // x21
  __int128 v4; // q0
  __int128 v5; // q1
  void *v6; // x21
  __int128 v7; // q0
  __int128 v8; // q1
  __int128 v10; // [xsp+0h] [xbp-C0h] BYREF
  __int128 v11; // [xsp+10h] [xbp-B0h] BYREF
  __int64 v12; // [xsp+20h] [xbp-A0h] BYREF
  __int64 v13; // [xsp+30h] [xbp-90h] BYREF
  __int64 v14; // [xsp+40h] [xbp-80h] BYREF
  __int64 v15; // [xsp+50h] [xbp-70h] BYREF
  _OWORD v16[2]; // [xsp+60h] [xbp-60h] BYREF

  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: a1 + 8,
    a2: 0);
  *(_QWORD *)a1 = off_104A35690;
  *(_OWORD *)(a1 + 24) = 0u;
  *(_OWORD *)(a1 + 40) = 0u;
  *(_QWORD *)(a1 + 56) = a1 + 56;
  *(_QWORD *)(a1 + 64) = a1 + 56;
  *(_QWORD *)(a1 + 72) = 0;
  sub_1021D4F1C(a1: a1 + 88);
  *(_QWORD *)(a1 + 256) = 0;
  *(_QWORD *)(a1 + 264) = 0;
  *(_QWORD *)(a1 + 288) = 0;
  *(_QWORD *)(a1 + 296) = 0;
  *(_QWORD *)(a1 + 280) = a1 + 288;
  sub_10311C38C(a1: a1 + 312);
  *(_QWORD *)(a1 + 368) = 0;
  *(_QWORD *)(a1 + 376) = 0;
  *(_QWORD *)(a1 + 360) = a1 + 368;
  sub_10311C38C(a1: a1 + 392);
  *(_OWORD *)(a1 + 456) = 0u;
  *(_OWORD *)(a1 + 472) = 0u;
  *(_OWORD *)(a1 + 496) = 0u;
  *(_QWORD *)(a1 + 488) = a1 + 496;
  *(_OWORD *)(a1 + 520) = 0u;
  *(_QWORD *)(a1 + 512) = a1 + 520;
  *(_OWORD *)(a1 + 552) = 0u;
  *(_QWORD *)(a1 + 80) = 0;
  sub_1021D4F1C(a1: &v11);
  sub_1031161EC(a1: a1 + 88, a2: &v11);
  sub_1031161EC(a1: a1 + 104, a2: &v12);
  sub_1031161EC(a1: a1 + 120, a2: &v13);
  sub_1031161EC(a1: a1 + 136, a2: &v14);
  sub_1031161EC(a1: a1 + 152, a2: &v15);
  v2 = sub_1031161EC(a1: a1 + 168, a2: v16);
  *(_OWORD *)(a1 + 184) = v16[1];
  *(_QWORD *)(a1 + 200) = 0;
  *(_QWORD *)(a1 + 208) = &_mh_execute_header;
  *(_DWORD *)(a1 + 216) = 1;
  *(_QWORD *)(a1 + 272) = 1;
  *(_DWORD *)(a1 + 304) = 0;
  *(_DWORD *)(a1 + 384) = 0;
  *(_OWORD *)(a1 + 440) = xmmword_1042ED1C0;
  *(_QWORD *)(a1 + 220) = 0;
  *(_OWORD *)(a1 + 228) = 0u;
  *(_QWORD *)(a1 + 242) = 0;
  *(_OWORD *)(a1 + 536) = 0u;
  *(_OWORD *)(a1 + 568) = 0u;
  *(_OWORD *)(a1 + 584) = 0u;
  *(_OWORD *)(a1 + 600) = 0u;
  sub_1021BB6D4(a1: &v11, a2: v2);
  sub_1021D4FE4(a1: a1 + 88, a2: &v11);
  *(_QWORD *)(a1 + 220) = 3;
  *(_DWORD *)(a1 + 236) = 0;
  *(_DWORD *)(a1 + 244) = 1;
  v3 = operator new(__sz: 0x68u);
  sub_1021C85F8(a1: v3, a2: a1, a3: sub_1021BB748, a4: 0);
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: &v10,
    a2: v3);
  v4 = v10;
  v10 = 0u;
  v5 = *(_OWORD *)(a1 + 472);
  *(_OWORD *)(a1 + 472) = v4;
  v11 = v5;
  sub_10001022C(a1: (char *)&v11 + 8);
  sub_10001022C(a1: (char *)&v10 + 8);
  v6 = operator new(__sz: 0x90u);
  sub_1021C87B8(a1: v6, a2: a1, a3: 648, a4: 1, a5: 656, a6: 1, a7: 664, a8: 1);
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: &v10,
    a2: v6);
  v7 = v10;
  v10 = 0u;
  v8 = *(_OWORD *)(a1 + 456);
  *(_OWORD *)(a1 + 456) = v7;
  v11 = v8;
  sub_10001022C(a1: (char *)&v11 + 8);
  sub_10001022C(a1: (char *)&v10 + 8);
  return a1;
}
