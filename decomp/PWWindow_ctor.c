// label: PWWindow_ctor
// addr: 0x1021de134
// vfunc_source: decompile
__int64 __fastcall sub_1021DE134(__int64 a1, int a2, int a3, int a4, int a5)
{
  _QWORD *v10; // x0
  __int64 v11; // x0
  void *v12; // x22
  __int128 v13; // q0
  __int128 v14; // q1
  void *v15; // x22
  __int128 v16; // q0
  __int128 v17; // q1
  void *v18; // x22
  __int128 v19; // q0
  __int128 v20; // q1
  _QWORD v22[4]; // [xsp+0h] [xbp-D0h] BYREF
  _QWORD v23[2]; // [xsp+20h] [xbp-B0h] BYREF
  __int128 v24; // [xsp+30h] [xbp-A0h] BYREF
  _BYTE v25[16]; // [xsp+40h] [xbp-90h] BYREF
  _BYTE v26[16]; // [xsp+50h] [xbp-80h] BYREF
  _BYTE v27[16]; // [xsp+60h] [xbp-70h] BYREF
  _BYTE v28[16]; // [xsp+70h] [xbp-60h] BYREF
  _BYTE v29[16]; // [xsp+80h] [xbp-50h] BYREF
  __int128 v30; // [xsp+90h] [xbp-40h]

  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: a1 + 8,
    a2: 0);
  *(_QWORD *)a1 = off_104A36078;
  *(_DWORD *)(a1 + 40) = a2;
  *(_DWORD *)(a1 + 44) = a3;
  *(_DWORD *)(a1 + 48) = a4;
  *(_DWORD *)(a1 + 52) = a5;
  *(_QWORD *)(a1 + 56) = 0;
  *(_QWORD *)(a1 + 64) = 0;
  sub_10311C38C(a1: a1 + 80);
  sub_10311C38C(a1: a1 + 128);
  sub_1021D4F1C(a1: a1 + 176);
  sub_102218D08(a1: a1 + 324);
  sub_102179100(a1: a1 + 328);
  sub_102179100(a1: a1 + 360);
  sub_1021D4F1C(a1: a1 + 392);
  sub_10311615C(a1: a1 + 552);
  *(_QWORD *)(a1 + 568) = a1 + 568;
  *(_QWORD *)(a1 + 576) = a1 + 568;
  *(_QWORD *)(a1 + 584) = 0;
  v10 = sub_103689F4C(a1: (_QWORD *)(a1 + 592));
  *(_OWORD *)(a1 + 752) = 0u;
  *(_OWORD *)(a1 + 800) = 0u;
  *(_QWORD *)(a1 + 824) = 0;
  *(_OWORD *)(a1 + 608) = 0u;
  *(_OWORD *)(a1 + 624) = 0u;
  *(_OWORD *)(a1 + 640) = 0u;
  *(_OWORD *)(a1 + 656) = 0u;
  *(_OWORD *)(a1 + 672) = 0u;
  *(_OWORD *)(a1 + 688) = 0u;
  *(_OWORD *)(a1 + 704) = 0u;
  *(_OWORD *)(a1 + 720) = 0u;
  *(_OWORD *)(a1 + 856) = 0u;
  *(_OWORD *)(a1 + 872) = 0u;
  *(_OWORD *)(a1 + 888) = 0u;
  *(_OWORD *)(a1 + 904) = 0u;
  *(_OWORD *)(a1 + 920) = 0u;
  *(_QWORD *)(a1 + 952) = a1 + 952;
  *(_QWORD *)(a1 + 960) = a1 + 952;
  *(_QWORD *)(a1 + 968) = 0;
  *(_OWORD *)(a1 + 1000) = 0u;
  *(_DWORD *)(a1 + 72) = 0;
  *(_QWORD *)(a1 + 24) = 0;
  *(_QWORD *)(a1 + 32) = 0;
  v23[0] = 0;
  v23[1] = 0;
  sub_1021DE668(a1: v22, a2: v10);
  sub_1021D4FE0(a1: &v24, a2: v23, a3: v22);
  sub_1031161EC(a1: a1 + 176, a2: &v24);
  sub_1031161EC(a1: a1 + 192, a2: v25);
  sub_1031161EC(a1: a1 + 208, a2: v26);
  sub_1031161EC(a1: a1 + 224, a2: v27);
  sub_1031161EC(a1: a1 + 240, a2: v28);
  sub_1031161EC(a1: a1 + 256, a2: v29);
  *(_OWORD *)(a1 + 272) = v30;
  *(_QWORD *)(a1 + 300) = 0;
  *(_QWORD *)(a1 + 292) = 0;
  *(_DWORD *)(a1 + 316) = 0;
  *(_QWORD *)(a1 + 308) = 0;
  *(_DWORD *)(a1 + 288) = 1;
  *(_QWORD *)(a1 + 784) = 0;
  sub_102179100(a1: &v24);
  sub_1031161EC(a1: a1 + 328, a2: &v24);
  sub_1031161EC(a1: a1 + 344, a2: v25);
  sub_102179100(a1: &v24);
  sub_1031161EC(a1: a1 + 360, a2: &v24);
  v11 = sub_1031161EC(a1: a1 + 376, a2: v25);
  v23[0] = 0;
  v23[1] = 0;
  sub_1021DE668(a1: v22, a2: v11);
  sub_1021D4FE0(a1: &v24, a2: v23, a3: v22);
  sub_1031161EC(a1: a1 + 392, a2: &v24);
  sub_1031161EC(a1: a1 + 408, a2: v25);
  sub_1031161EC(a1: a1 + 424, a2: v26);
  sub_1031161EC(a1: a1 + 440, a2: v27);
  sub_1031161EC(a1: a1 + 456, a2: v28);
  sub_1031161EC(a1: a1 + 472, a2: v29);
  *(_OWORD *)(a1 + 488) = v30;
  *(_DWORD *)(a1 + 320) = 0;
  *(_OWORD *)(a1 + 504) = 0u;
  *(_OWORD *)(a1 + 520) = 0u;
  *(_QWORD *)(a1 + 536) = 7;
  *(_DWORD *)(a1 + 544) = 0;
  sub_103116178(a1: &v24, a2: 0);
  sub_1031161EC(a1: a1 + 552, a2: &v24);
  *(_QWORD *)(a1 + 792) = 0;
  *(_DWORD *)(a1 + 816) = 0;
  *(_OWORD *)(a1 + 768) = 0u;
  sub_102218DB4(a1: a1 + 324, a2: 255);
  v12 = operator new(__sz: 0x68u);
  sub_1021FA7A8(a1: v12, a2: a1, a3: sub_1021DE69C, a4: 0);
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: v22,
    a2: v12);
  v13 = *(_OWORD *)v22;
  *(_OWORD *)v22 = 0u;
  v14 = *(_OWORD *)(a1 + 856);
  *(_OWORD *)(a1 + 856) = v13;
  v24 = v14;
  sub_10001022C(a1: (char *)&v24 + 8);
  sub_10001022C(a1: &v22[1]);
  v15 = operator new(__sz: 0x90u);
  sub_1021FA968(a1: v15, a2: a1, a3: 40, a4: 1, a5: 48, a6: 1, a7: 56, a8: 1);
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: v22,
    a2: v15);
  v16 = *(_OWORD *)v22;
  *(_OWORD *)v22 = 0u;
  v17 = *(_OWORD *)(a1 + 872);
  *(_OWORD *)(a1 + 872) = v16;
  v24 = v17;
  sub_10001022C(a1: (char *)&v24 + 8);
  sub_10001022C(a1: &v22[1]);
  *(_QWORD *)(a1 + 936) = 0;
  *(_DWORD *)(a1 + 944) = 0;
  *(_DWORD *)(a1 + 976) = sub_10310D770();
  *(_DWORD *)(a1 + 948) = 0;
  *(_OWORD *)(a1 + 736) = 0u;
  v18 = operator new(__sz: 0x50u);
  sub_1020B1FD4(a1: v18, a2: 1, a3: 1, a4: 0);
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: v22,
    a2: v18);
  v19 = *(_OWORD *)v22;
  *(_OWORD *)v22 = 0u;
  v20 = *(_OWORD *)(a1 + 920);
  *(_OWORD *)(a1 + 920) = v19;
  v24 = v20;
  sub_10001022C(a1: (char *)&v24 + 8);
  sub_10001022C(a1: &v22[1]);
  *(_DWORD *)(a1 + 1016) = 0;
  *(_OWORD *)(a1 + 980) = 0u;
  return a1;
}
