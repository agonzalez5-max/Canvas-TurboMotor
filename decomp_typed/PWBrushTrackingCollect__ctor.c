// PWBrushTrackingCollect__ctor @ 0x1028ee0d0
__int64 __fastcall PWBrushTrackingCollect__ctor(PWBrushTrackingCollect *this)
{
  void **p_f20; // x20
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

  this->f08 = nullptr;
  this->f10 = nullptr;
  this->vptr = off_104A59EC8;
  this->f20 = nullptr;
  p_f20 = &this->f20;
  this->f28 = nullptr;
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
  v5 = *(_OWORD *)&this->f08;
  *(_OWORD *)&this->f08 = v4;
  v14 = v5;
  sub_10001022C(a1: (char *)&v14 + 8);
  v6 = sub_10001022C(a1: (char *)&v13 + 8);
  sub_10310EF9C(a1: &this->f18, a2: 0, a3: 4, a4: v6);
  this->f18 = 0;
  v11 = 0;
  v12 = 0;
  sub_1024A9120(a1: &v13, a2: &v11);
  v7 = v13;
  v13 = 0u;
  v8 = *(_OWORD *)p_f20;
  *(_OWORD *)p_f20 = v7;
  v14 = v8;
  sub_10001022C(a1: (char *)&v14 + 8);
  sub_10001022C(a1: (char *)&v13 + 8);
  v9 = sub_10001022C(a1: &v12);
  sub_1024A96A0(a1: *p_f20, a2: v9);
  return (__int64)this;
}
