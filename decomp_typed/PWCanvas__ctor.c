// PWCanvas__ctor @ 0x1024e6ec4
__int64 __fastcall PWCanvas__ctor(PWCanvas *this, void *a2, void *a3)
{
  __int64 v4; // x8
  __int64 v5; // x8
  __int64 v7; // [xsp+0h] [xbp-40h] BYREF
  __int64 v8; // [xsp+8h] [xbp-38h] BYREF
  __int64 v9; // [xsp+10h] [xbp-30h] BYREF
  __int64 v10; // [xsp+18h] [xbp-28h] BYREF

  v4 = *((_QWORD *)a2 + 1);
  v9 = *(_QWORD *)a2;
  v10 = v4;
  if ( v4 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v4 + 8), 1u, memory_order_relaxed);
  v5 = *((_QWORD *)a3 + 1);
  v7 = *(_QWORD *)a3;
  v8 = v5;
  if ( v5 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v5 + 8), 1u, memory_order_relaxed);
  sub_103671574(a1: this, a2: &v9, a3: &v7);
  sub_10001022C(a1: &v8);
  sub_10001022C(a1: &v10);
  this->vptr = off_104A49900;
  this->f08[13] = 0;
  this->f08[10] = 0;
  this->f08[11] = 0;
  this->f08[12] = (__int64)&this->f08[13];
  this->f08[17] = 0;
  this->f08[18] = 0;
  this->f08[16] = 0;
  this->f08[14] = 0;
  this->f08[15] = (__int64)&this->f08[16];
  *(_OWORD *)&this->f08[19] = 0u;
  *(_OWORD *)&this->f08[21] = 0u;
  *(_OWORD *)&this->f08[23] = 0u;
  *(_OWORD *)&this->f08[25] = 0u;
  this->f08[37] = 0;
  this->f08[38] = 0;
  this->f08[40] = 0;
  this->f08[41] = 0;
  this->f08[27] = 0;
  LODWORD(this->f08[28]) = 0;
  this->f08[29] = 0;
  LODWORD(this->f08[30]) = 0;
  *(__int64 *)((char *)&this->f08[43] + 4) = 0;
  *(__int64 *)((char *)&this->f08[42] + 4) = 0;
  *(__int64 *)((char *)&this->f08[44] + 4) = 0xFFFFFFFF00000000LL;
  this->f08[31] = 0x4052000000000000LL;
  LODWORD(this->f08[32]) = 1;
  this->f08[33] = (__int64)&_mh_execute_header;
  LODWORD(this->f08[34]) = 1;
  this->f08[35] = 0x404E000000000000LL;
  LODWORD(this->f08[36]) = 0;
  LODWORD(this->f08[39]) = 0;
  HIDWORD(this->f08[47]) = 0;
  *(__int64 *)((char *)&this->f08[45] + 4) = 0;
  *(__int64 *)((char *)&this->f08[46] + 4) = 0;
  return (__int64)this;
}
