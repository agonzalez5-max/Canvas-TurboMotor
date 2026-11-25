// PWCanvasItemBase__ctor @ 0x102f23a54
__int64 __fastcall PWCanvasItemBase__ctor(PWCanvasItemBase *this, void *a2, void *a3, __int64 a4, __int64 a5, int a6)
{
  __int64 v9; // x8
  __int64 v10; // x8
  __int64 v12; // [xsp+0h] [xbp-50h] BYREF
  __int64 v13; // [xsp+8h] [xbp-48h] BYREF
  __int64 v14; // [xsp+10h] [xbp-40h] BYREF
  __int64 v15; // [xsp+18h] [xbp-38h] BYREF

  v9 = *((_QWORD *)a2 + 1);
  v14 = *(_QWORD *)a2;
  v15 = v9;
  if ( v9 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v9 + 8), 1u, memory_order_relaxed);
  v10 = *((_QWORD *)a3 + 1);
  v12 = *(_QWORD *)a3;
  v13 = v10;
  if ( v10 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v10 + 8), 1u, memory_order_relaxed);
  sub_103671574(a1: this, a2: &v14, a3: &v12);
  sub_10001022C(a1: &v13);
  sub_10001022C(a1: &v15);
  this->vptr = off_104A7EED0;
  sub_10311C4A8(a1: &this->f08[10], a2: a5);
  sub_10311C38C(a1: &this->f08[16]);
  this->f08[22] = 0;
  this->f08[23] = 0;
  sub_102F28D38(a1: &this->f08[24]);
  LODWORD(this->f08[38]) = 0;
  HIDWORD(this->f08[41]) = 0;
  sub_102F2F01C(a1: &this->f08[42]);
  LODWORD(this->f08[52]) = a6 == 1;
  this->f08[56] = 0;
  this->f08[57] = 0;
  this->f08[53] = 0;
  this->f08[54] = 0;
  LODWORD(this->f08[55]) = 0;
  sub_10311C38C(a1: &this->f08[58]);
  sub_10311C38C(a1: &this->f08[64]);
  *(__int64 *)((char *)&this->f08[39] + 4) = 0;
  *(__int64 *)((char *)&this->f08[38] + 4) = 0;
  *(__int64 *)((char *)&this->f08[40] + 4) = 0;
  return (__int64)this;
}
