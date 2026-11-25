// PWView__ctor @ 0x1021bb384
__int64 __fastcall PWView__ctor(PWView *this)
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
    a1: this->f08,
    a2: 0);
  this->vptr = off_104A35690;
  *(_OWORD *)&this->f08[2] = 0u;
  *(_OWORD *)&this->f08[4] = 0u;
  this->f08[6] = (__int64)&this->f08[6];
  this->f08[7] = (__int64)&this->f08[6];
  this->f08[8] = 0;
  sub_1021D4F1C(a1: &this->f08[10]);
  this->f08[31] = 0;
  this->f08[32] = 0;
  this->f08[35] = 0;
  this->f08[36] = 0;
  this->f08[34] = (__int64)&this->f08[35];
  sub_10311C38C(a1: &this->f08[38]);
  this->f08[45] = 0;
  this->f08[46] = 0;
  this->f08[44] = (__int64)&this->f08[45];
  sub_10311C38C(a1: &this->f08[48]);
  *(_OWORD *)&this->f08[56] = 0u;
  *(_OWORD *)&this->f08[58] = 0u;
  *(_OWORD *)&this->f08[61] = 0u;
  this->f08[60] = (__int64)&this->f08[61];
  *(_OWORD *)&this->f08[64] = 0u;
  this->f08[63] = (__int64)&this->f08[64];
  *(_OWORD *)&this->f08[68] = 0u;
  this->f08[9] = 0;
  sub_1021D4F1C(a1: &v11);
  sub_1031161EC(a1: &this->f08[10], a2: &v11);
  sub_1031161EC(a1: &this->f08[12], a2: &v12);
  sub_1031161EC(a1: &this->f08[14], a2: &v13);
  sub_1031161EC(a1: &this->f08[16], a2: &v14);
  sub_1031161EC(a1: &this->f08[18], a2: &v15);
  v2 = sub_1031161EC(a1: &this->f08[20], a2: v16);
  *(_OWORD *)&this->f08[22] = v16[1];
  this->f08[24] = 0;
  this->f08[25] = (__int64)&_mh_execute_header;
  LODWORD(this->f08[26]) = 1;
  this->f08[33] = 1;
  LODWORD(this->f08[37]) = 0;
  LODWORD(this->f08[47]) = 0;
  *(_OWORD *)&this->f08[54] = xmmword_1042ED1C0;
  *(__int64 *)((char *)&this->f08[26] + 4) = 0;
  *(_OWORD *)((char *)&this->f08[27] + 4) = 0u;
  *(__int64 *)((char *)&this->f08[29] + 2) = 0;
  *(_OWORD *)&this->f08[66] = 0u;
  *(_OWORD *)&this->f08[70] = 0u;
  *(_OWORD *)&this->f08[72] = 0u;
  *(_OWORD *)&this->f08[74] = 0u;
  sub_1021BB6D4(a1: &v11, a2: v2);
  sub_1021D4FE4(a1: &this->f08[10], a2: &v11);
  *(__int64 *)((char *)&this->f08[26] + 4) = 3;
  HIDWORD(this->f08[28]) = 0;
  HIDWORD(this->f08[29]) = 1;
  v3 = operator new(__sz: 0x68u);
  sub_1021C85F8(a1: v3, a2: this, a3: sub_1021BB748, a4: 0);
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: &v10,
    a2: v3);
  v4 = v10;
  v10 = 0u;
  v5 = *(_OWORD *)&this->f08[58];
  *(_OWORD *)&this->f08[58] = v4;
  v11 = v5;
  sub_10001022C(a1: (char *)&v11 + 8);
  sub_10001022C(a1: (char *)&v10 + 8);
  v6 = operator new(__sz: 0x90u);
  sub_1021C87B8(a1: v6, a2: this, a3: 648, a4: 1, a5: 656, a6: 1, a7: 664, a8: 1);
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: &v10,
    a2: v6);
  v7 = v10;
  v10 = 0u;
  v8 = *(_OWORD *)&this->f08[56];
  *(_OWORD *)&this->f08[56] = v7;
  v11 = v8;
  sub_10001022C(a1: (char *)&v11 + 8);
  sub_10001022C(a1: (char *)&v10 + 8);
  return (__int64)this;
}
