// PWLayer__ctor @ 0x102572030
__int64 __fastcall PWLayer__ctor(PWLayer *this, void *a2, void *a3, int a4)
{
  __int64 v5; // x8
  __int64 v6; // x8
  __int64 a3a; // [xsp+8h] [xbp-58h] BYREF
  __int64 v9; // [xsp+10h] [xbp-50h] BYREF
  __int64 a2a; // [xsp+18h] [xbp-48h] BYREF
  __int64 v11; // [xsp+20h] [xbp-40h] BYREF
  _BYTE v12[8]; // [xsp+28h] [xbp-38h] BYREF

  v5 = *((_QWORD *)a2 + 1);
  a2a = *(_QWORD *)a2;
  v11 = v5;
  if ( v5 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v5 + 8), 1u, memory_order_relaxed);
  v6 = *((_QWORD *)a3 + 1);
  a3a = *(_QWORD *)a3;
  v9 = v6;
  if ( v6 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v6 + 8), 1u, memory_order_relaxed);
  PWElement__ctor((PWElement *)this, a2: &a2a, a3: &a3a, a4);
  sub_10001022C(a1: &v9);
  sub_10001022C(a1: &v11);
  this->vptr = off_104A4C3F0;
  this->f08[14] = 0;
  this->f08[13] = (__int64)&this->f08[14];
  this->f08[10] = 0;
  this->f08[11] = 0;
  this->f08[15] = 0;
  this->f08[17] = 0;
  this->f08[16] = (__int64)&this->f08[17];
  this->f08[18] = 0;
  *(_OWORD *)&this->f08[19] = 0u;
  *(_OWORD *)&this->f08[21] = 0u;
  *(_OWORD *)&this->f08[23] = 0u;
  *(_OWORD *)&this->f08[25] = 0u;
  *(_OWORD *)&this->f08[27] = 0u;
  *(_OWORD *)&this->f08[29] = 0u;
  *(_OWORD *)&this->f08[31] = 0u;
  *(_OWORD *)&this->f08[33] = 0u;
  *(_OWORD *)&this->f08[35] = 0u;
  this->f08[37] = 0;
  this->f08[38] = (__int64)&this->f08[38];
  this->f08[39] = (__int64)&this->f08[38];
  this->f08[40] = 0;
  sub_10311C38C(a1: &this->f08[41]);
  sub_102218D08(a1: (char *)&this->f08[56] + 4);
  sub_102218D08(a1: &this->f08[57]);
  sub_102218D08(a1: (char *)&this->f08[57] + 4);
  this->f08[65] = 0;
  *(_OWORD *)&this->f08[61] = 0u;
  *(_OWORD *)&this->f08[63] = 0u;
  *(_OWORD *)&this->f08[59] = 0u;
  core::fmt::builders::DebugList::entry::hb7d0459d31dc76fe();
  LOBYTE(this->f08[68]) = 0;
  HIDWORD(this->f08[68]) = 0;
  LOBYTE(this->f08[71]) = 0;
  LODWORD(this->f08[12]) = 0;
  this->f08[47] = 0;
  this->f08[48] = 0;
  LODWORD(this->f08[49]) = 1;
  *(_OWORD *)&this->f08[53] = 0u;
  *(_OWORD *)((char *)&this->f08[49] + 4) = 0u;
  *(_OWORD *)((char *)&this->f08[51] + 4) = 0u;
  this->f08[55] = 256;
  LODWORD(this->f08[56]) = 0;
  this->f08[58] = 0;
  sub_1025722AC(a1: &this->f08[71], a2: v12);
  LOBYTE(this->f08[68]) = 0;
  this->f08[69] = 0;
  LODWORD(this->f08[70]) = 0;
  return (__int64)this;
}
