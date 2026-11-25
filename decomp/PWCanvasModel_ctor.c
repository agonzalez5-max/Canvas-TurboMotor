// label: PWCanvasModel_ctor
// addr: 0x10290fb78
// vfunc_source: decompile
__int64 __fastcall sub_10290FB78(__int64 a1, __int64 a2, _QWORD *a3, __int64 a4)
{
  _QWORD *v6; // x0
  __int128 v7; // q1
  _BYTE v9[48]; // [xsp+8h] [xbp-C8h] BYREF
  __int128 v10; // [xsp+38h] [xbp-98h]
  _DWORD v11[8]; // [xsp+48h] [xbp-88h]
  __int128 v12; // [xsp+68h] [xbp-68h] BYREF
  __int64 v13; // [xsp+78h] [xbp-58h]
  __int128 v14; // [xsp+80h] [xbp-50h] BYREF
  __int64 v15; // [xsp+90h] [xbp-40h]
  __int128 *v16; // [xsp+98h] [xbp-38h] BYREF

  v6 = (_QWORD *)sub_103399F98(a1, a2: a4);
  *v6 = off_104A5ABC0;
  v6[34] = 0;
  v6[35] = 0;
  sub_1028FC6F4(a1: v6 + 36);
  *(_QWORD *)(a1 + 480) = 0;
  *(_OWORD *)(a1 + 448) = 0u;
  *(_OWORD *)(a1 + 464) = 0u;
  *(_OWORD *)(a1 + 432) = 0u;
  sub_10218A0DC(a1: a1 + 488);
  *(_OWORD *)(a1 + 600) = 0u;
  *(_OWORD *)(a1 + 616) = 0u;
  *(_OWORD *)(a1 + 568) = 0u;
  *(_OWORD *)(a1 + 584) = 0u;
  *(_OWORD *)(a1 + 552) = 0u;
  sub_10218A0DC(a1: a1 + 632);
  *(_QWORD *)(a1 + 712) = 0;
  *(_OWORD *)(a1 + 696) = 0u;
  *(_OWORD *)(a1 + 784) = 0u;
  *(_OWORD *)(a1 + 800) = 0u;
  *(_OWORD *)(a1 + 728) = 0u;
  *(_OWORD *)(a1 + 744) = 0u;
  sub_102218D08(a1: a1 + 816);
  sub_102218D08(a1: a1 + 820);
  sub_102218D08(a1: a1 + 824);
  *(_OWORD *)(a1 + 944) = 0u;
  *(_OWORD *)(a1 + 960) = 0u;
  *(_OWORD *)(a1 + 912) = 0u;
  *(_OWORD *)(a1 + 928) = 0u;
  *(_OWORD *)(a1 + 880) = 0u;
  *(_OWORD *)(a1 + 896) = 0u;
  *(_OWORD *)(a1 + 848) = 0u;
  *(_OWORD *)(a1 + 864) = 0u;
  *(_OWORD *)(a1 + 832) = 0u;
  *(_OWORD *)(a1 + 1040) = 0u;
  *(_OWORD *)(a1 + 1056) = 0u;
  *(_QWORD *)(a1 + 1072) = 0;
  *(_OWORD *)(a1 + 1128) = 0u;
  *(_OWORD *)(a1 + 1168) = 0u;
  *(_OWORD *)(a1 + 992) = 0u;
  *(_OWORD *)(a1 + 1008) = 0u;
  *(_OWORD *)(a1 + 1104) = 0u;
  *(_OWORD *)(a1 + 1088) = 0u;
  sub_100023BE4(a1: a1 + 272);
  *(_QWORD *)(a1 + 728) = *a3;
  sub_10005A220(a1: a1 + 736, a2: a3 + 1);
  sub_1028FC6F4(a1: v9);
  sub_10311C958(a1: a1 + 288, a2: v9);
  v7 = *(_OWORD *)v11;
  *(_OWORD *)(a1 + 336) = v10;
  *(_OWORD *)(a1 + 352) = v7;
  *(_OWORD *)(a1 + 364) = *(_OWORD *)&v11[3];
  sub_1029639E4(a1: a1 + 384);
  *(_OWORD *)(a1 + 384) = v12;
  *(_QWORD *)(a1 + 400) = v13;
  v13 = 0;
  v12 = 0u;
  sub_1029639E4(a1: a1 + 408);
  *(_OWORD *)(a1 + 408) = v14;
  *(_QWORD *)(a1 + 424) = v15;
  v15 = 0;
  v14 = 0u;
  v16 = &v14;
  sub_100B4B810(a1: &v16);
  v16 = &v12;
  sub_100B4B810(a1: &v16);
  indexstoredb_llvm::yaml::Input::SequenceHNode::~SequenceHNode(this: (indexstoredb_llvm::yaml::Input::SequenceHNode *)v9);
  *(_QWORD *)(a1 + 720) = &_mh_execute_header;
  *(_OWORD *)(a1 + 760) = xmmword_10430B190;
  *(_DWORD *)(a1 + 776) = 0;
  *(_DWORD *)(a1 + 1120) = 0;
  *(_QWORD *)(a1 + 976) = 0;
  *(_DWORD *)(a1 + 984) = 0;
  *(_OWORD *)(a1 + 1024) = 0u;
  *(_QWORD *)(a1 + 1144) = 0;
  *(_QWORD *)(a1 + 1160) = 0;
  *(_QWORD *)(a1 + 1152) = 0;
  return a1;
}
