// PWCanvasNode__ctor @ 0x102f34328
__int64 __fastcall PWCanvasNode__ctor(PWCanvasNode *this, void *a2, void *a3)
{
  __int64 v4; // x8
  __int64 v5; // x8
  __int64 v7; // [xsp+8h] [xbp-48h] BYREF
  __int64 v8; // [xsp+10h] [xbp-40h] BYREF
  __int64 v9; // [xsp+18h] [xbp-38h] BYREF
  __int64 v10; // [xsp+20h] [xbp-30h] BYREF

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
  this->vptr = off_104A7F930;
  this->f08[10] = 0;
  this->f08[11] = 0;
  *(_OWORD *)&this->f08[13] = 0u;
  *(_OWORD *)&this->f08[15] = 0u;
  *(_OWORD *)&this->f08[17] = 0u;
  this->f08[19] = 0;
  sub_10311C38C(a1: &this->f08[20]);
  sub_10311C38C(a1: &this->f08[26]);
  HIDWORD(this->f08[32]) = 0;
  LODWORD(this->f08[12]) = 0;
  LOBYTE(this->f08[33]) = 0;
  LOBYTE(this->f08[32]) = 0;
  HIDWORD(this->f08[35]) = 0;
  *(__int64 *)((char *)&this->f08[34] + 4) = 0;
  *(__int64 *)((char *)&this->f08[33] + 4) = 0;
  return (__int64)this;
}
