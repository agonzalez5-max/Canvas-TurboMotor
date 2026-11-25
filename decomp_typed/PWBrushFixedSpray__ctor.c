// PWBrushFixedSpray__ctor @ 0x1024aa914
__int64 __fastcall PWBrushFixedSpray__ctor(PWBrushFixedSpray *this, void *a2, void *a3, int a4)
{
  __int64 v5; // x8
  __int64 v6; // x8
  __int64 v8; // [xsp+0h] [xbp-40h] BYREF
  __int64 v9; // [xsp+8h] [xbp-38h] BYREF
  __int64 a2a; // [xsp+10h] [xbp-30h] BYREF
  __int64 v11; // [xsp+18h] [xbp-28h] BYREF

  v5 = *((_QWORD *)a2 + 1);
  a2a = *(_QWORD *)a2;
  v11 = v5;
  if ( v5 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v5 + 8), 1u, memory_order_relaxed);
  v6 = *((_QWORD *)a3 + 1);
  v8 = *(_QWORD *)a3;
  v9 = v6;
  if ( v6 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v6 + 8), 1u, memory_order_relaxed);
  PWElement__ctor((PWElement *)this, a2: &a2a, a3: &v8, a4);
  sub_10001022C(a1: &v9);
  sub_10001022C(a1: &v11);
  this->vptr = off_104A49278;
  *(_OWORD *)&this->f08[10] = 0u;
  *(_OWORD *)&this->f08[12] = 0u;
  *(_OWORD *)((char *)&this->f08[13] + 4) = 0u;
  return (__int64)this;
}
