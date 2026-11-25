// label: PWBrushTrackingCollect_ctor
// addr: 0x1028ee0d0
// vfunc_source: decompile
__int64 __fastcall sub_1028EE0D0(__int64 a1)
{
  _QWORD *v2; // x20
  _DWORD *v3; // x0
  __int128 v4; // q0
  __int128 v5; // q1
  __n128 v6; // q0
  __int128 v7; // q0
  __int128 v8; // q1
  __n128 v9; // q0
  __int64 v11; // [xsp+0h] [xbp-50h] BYREF
  __int64 v12; // [xsp+8h] [xbp-48h] BYREF
  __int128 v13; // [xsp+10h] [xbp-40h] BYREF
  __int128 v14; // [xsp+20h] [xbp-30h] BYREF

  *(_QWORD *)(a1 + 8) = 0;
  *(_QWORD *)(a1 + 16) = 0;
  *(_QWORD *)a1 = off_104A59EC8;
  *(_QWORD *)(a1 + 32) = 0;
  v2 = (_QWORD *)(a1 + 32);
  *(_QWORD *)(a1 + 40) = 0;
  v3 = operator new(__sz: 0xE8u);
  v3[14] = 0;
  *((_OWORD *)v3 + 4) = 0u;
  *((_OWORD *)v3 + 5) = 0u;
  *((_OWORD *)v3 + 6) = 0u;
  *((_OWORD *)v3 + 7) = 0u;
  *((_OWORD *)v3 + 8) = 0u;
  *((_OWORD *)v3 + 9) = 0u;
  *((_OWORD *)v3 + 10) = 0u;
  *((_OWORD *)v3 + 11) = 0u;
  *((_OWORD *)v3 + 12) = 0u;
  *((_OWORD *)v3 + 13) = 0u;
  *(_OWORD *)v3 = 0u;
  *((_OWORD *)v3 + 1) = 0u;
  *((_OWORD *)v3 + 2) = 0u;
  v3[12] = 3;
  v3[56] = 0;
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(a1: &v13);
  v4 = v13;
  v13 = 0u;
  v5 = *(_OWORD *)(a1 + 8);
  *(_OWORD *)(a1 + 8) = v4;
  v14 = v5;
  sub_10001022C(a1: (char *)&v14 + 8);
  v6 = sub_10001022C(a1: (char *)&v13 + 8);
  sub_10310EF9C(a1: a1 + 24, a2: 0, a3: 4, a4: v6);
  *(_DWORD *)(a1 + 24) = 0;
  v11 = 0;
  v12 = 0;
  sub_1024A9120(a1: &v13, a2: &v11);
  v7 = v13;
  v13 = 0u;
  v8 = *(_OWORD *)v2;
  *(_OWORD *)v2 = v7;
  v14 = v8;
  sub_10001022C(a1: (char *)&v14 + 8);
  sub_10001022C(a1: (char *)&v13 + 8);
  v9 = sub_10001022C(a1: &v12);
  sub_1024A96A0(a1: *v2, a2: v9);
  return a1;
}
