// PW3DCameraInfo__ctor @ 0x10228bcf4
__int64 __fastcall PW3DCameraInfo__ctor(PW3DCameraInfo *this, void *a2, void *a3, int a4)
{
  __int64 v5; // x8
  __int64 v6; // x8
  __int64 v7; // x22
  __int64 v8; // x0
  __int64 i; // x24
  __int128 v10; // q0
  __int128 v11; // q1
  __int128 v13; // [xsp+0h] [xbp-70h] BYREF
  __int64 a3a; // [xsp+10h] [xbp-60h] BYREF
  __int64 v15; // [xsp+18h] [xbp-58h] BYREF
  __int64 a2a; // [xsp+20h] [xbp-50h] BYREF
  __int64 v17; // [xsp+28h] [xbp-48h] BYREF
  __int128 v18; // [xsp+30h] [xbp-40h] BYREF

  v5 = *((_QWORD *)a2 + 1);
  a2a = *(_QWORD *)a2;
  v17 = v5;
  if ( v5 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v5 + 8), 1u, memory_order_relaxed);
  v6 = *((_QWORD *)a3 + 1);
  a3a = *(_QWORD *)a3;
  v15 = v6;
  if ( v6 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v6 + 8), 1u, memory_order_relaxed);
  PWElement__ctor((PWElement *)this, a2: &a2a, a3: &a3a, a4);
  sub_10001022C(a1: &v15);
  sub_10001022C(a1: &v17);
  v7 = 0;
  *(_OWORD *)&this->f08[10] = 0u;
  *(_OWORD *)&this->f08[12] = 0u;
  this->vptr = off_104A3A9B8;
  *(_OWORD *)&this->f08[14] = 0u;
  *(_OWORD *)&this->f08[16] = 0u;
  *(_OWORD *)&this->f08[18] = 0u;
  *(_OWORD *)&this->f08[20] = 0u;
  *(_OWORD *)&this->f08[22] = 0u;
  do
  {
    v8 = sub_101CBB810(a1: &this->f08[v7 + 24]);
    v7 += 2;
  }
  while ( v7 != 12 );
  *(_OWORD *)&this->f08[36] = 0u;
  *(_OWORD *)&this->f08[38] = 0u;
  for ( i = 104; i != 200; i += 16 )
  {
    sub_103648380(a1: &v13, a2: v8);
    v10 = v13;
    v13 = 0u;
    v11 = *(_OWORD *)((char *)&this->vptr + i);
    *(_OWORD *)((char *)&this->vptr + i) = v10;
    v18 = v11;
    sub_10001022C(a1: (char *)&v18 + 8);
    sub_10001022C(a1: (char *)&v13 + 8);
  }
  sub_100023BE4(a1: &this->f08[10]);
  return (__int64)this;
}
