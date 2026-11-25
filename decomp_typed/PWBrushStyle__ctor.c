// PWBrushStyle__ctor @ 0x1024c0b64
__int64 __fastcall PWBrushStyle__ctor(PWBrushStyle *this, void *a2, void *a3)
{
  __int64 v4; // x8
  __int64 v5; // x8
  __int64 v12; // [xsp+0h] [xbp-40h] BYREF
  __int64 v13; // [xsp+8h] [xbp-38h] BYREF
  __int64 v14; // [xsp+10h] [xbp-30h] BYREF
  __int64 v15; // [xsp+18h] [xbp-28h] BYREF

  v4 = *((_QWORD *)a2 + 1);
  v14 = *(_QWORD *)a2;
  v15 = v4;
  if ( v4 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v4 + 8), 1u, memory_order_relaxed);
  v5 = *((_QWORD *)a3 + 1);
  v12 = *(_QWORD *)a3;
  v13 = v5;
  if ( v5 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v5 + 8), 1u, memory_order_relaxed);
  sub_103671574(a1: this, a2: &v14, a3: &v12);
  sub_10001022C(a1: &v13);
  sub_10001022C(a1: &v15);
  this->vptr = off_104A495F0;
  *(_OWORD *)&this->f08[10] = 0u;
  *(_OWORD *)&this->f08[12] = 0u;
  sub_1024AF400(a1: this->f88);
  sub_1024AF400(a1: &this->f88[11]);
  sub_1024AF400(a1: &this->f88[23]);
  sub_1024AF400(a1: &this->f88[37]);
  sub_1024AF400(a1: &this->f88[50]);
  *(_OWORD *)&this->f88[67] = 0u;
  this->f88[70] = 0;
  *(_OWORD *)&this->f88[71] = 0u;
  this->f88[73] = 0x3FF0000000000000LL;
  this->f88[78] = 0;
  *(_OWORD *)&this->f88[74] = 0u;
  *(_OWORD *)&this->f88[76] = 0u;
  sub_1024AF400(a1: &this->f88[80]);
  sub_1024AF400(a1: &this->f88[94]);
  sub_1024AF400(a1: &this->f88[106]);
  sub_1024AF400(a1: &this->f88[120]);
  sub_1024AF400(a1: &this->f88[132]);
  sub_1024AF400(a1: &this->f88[144]);
  sub_1024AF400(a1: &this->f88[156]);
  sub_1024AF400(a1: &this->f88[168]);
  sub_1024AF400(a1: &this->f88[181]);
  sub_1024AF400(a1: &this->f88[193]);
  *(_OWORD *)&this->f88[205] = 0u;
  this->f08[14] = 0;
  this->flags = 116224;
  this->f88[22] = 0x3FF0000000000000LL;
  __asm { FMOV V1.2D, #1.0 }
  *(_OWORD *)&this->f88[35] = _Q1;
  LODWORD(this->f88[48]) = 2;
  this->f88[34] = 2;
  this->f88[49] = 0x3FF0000000000000LL;
  this->f88[61] = 0;
  LODWORD(this->f88[62]) = 0;
  *(_OWORD *)&this->f88[63] = xmmword_1042F2DD0;
  LODWORD(this->f88[65]) = 0;
  this->f88[66] = 0x3FF0000000000000LL;
  this->f88[69] = (__int64)&_mh_execute_header;
  this->f88[79] = 0x3FF0000000000000LL;
  *(_OWORD *)&this->f88[91] = 0u;
  this->f88[93] = 0x3FF0000000000000LL;
  this->f88[105] = 0x3FF0000000000000LL;
  this->f88[117] = 0;
  LODWORD(this->f88[118]) = 0;
  this->f88[119] = 0;
  this->f88[131] = 0;
  this->f88[143] = 0;
  this->f88[155] = 0;
  this->f88[167] = 0;
  this->f88[179] = 1;
  this->f88[180] = 0x3FF0000000000000LL;
  this->f88[192] = 0x3FF0000000000000LL;
  this->f88[204] = 0x3FF0000000000000LL;
  LODWORD(this->f88[207]) = 0;
  this->f88[208] = 0x3FF0000000000000LL;
  LODWORD(this->f88[209]) = 0;
  *(_OWORD *)&this->f88[210] = 0u;
  *(_OWORD *)&this->f88[213] = xmmword_1042F2DD0;
  this->f88[212] = 0;
  return (__int64)this;
}
