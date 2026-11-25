// PWLayerComp__ctor @ 0x102f5e23c
__int64 __fastcall PWLayerComp__ctor(PWLayerComp *this, void *a2, void *a3, int a4)
{
  __int64 v5; // x8
  __int64 v6; // x8
  __int64 a3a; // [xsp+8h] [xbp-48h] BYREF
  __int64 v9; // [xsp+10h] [xbp-40h] BYREF
  __int64 a2a; // [xsp+18h] [xbp-38h] BYREF
  __int64 v11; // [xsp+20h] [xbp-30h] BYREF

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
  this->vptr = off_104A803B0;
  this->f08[10] = 0;
  this->f08[11] = 0;
  this->f08[12] = 0;
  sub_10311C38C(a1: &this->f08[13]);
  LODWORD(this->f08[19]) = 0;
  core::fmt::builders::DebugList::entry::hb7d0459d31dc76fe();
  this->f08[22] = 0;
  this->f08[23] = 0;
  LODWORD(this->f08[25]) = 0;
  this->f08[24] = 0;
  return (__int64)this;
}
