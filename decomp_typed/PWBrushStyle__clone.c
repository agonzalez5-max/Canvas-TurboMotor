// PWBrushStyle__clone @ 0x1024c0f88
__int64 __fastcall PWBrushStyle__clone(PWBrushStyle *this, void *a2)
{
  __int64 *v2; // x8
  __int64 *v4; // x19
  __int64 v5; // x22
  __n128 v6; // q0
  __int128 v7; // q0
  __int128 v8; // q1
  PWBrushStyle *v9; // x0
  PWBrushStyle *v10; // x21
  __int64 v11; // x8
  __n128 v12; // q0
  __int64 result; // x0
  void *vptr; // [xsp+0h] [xbp-80h] BYREF
  __int64 v15; // [xsp+8h] [xbp-78h] BYREF
  __int128 v16; // [xsp+10h] [xbp-70h] BYREF
  __int128 v17; // [xsp+20h] [xbp-60h] BYREF
  __int64 v18; // [xsp+30h] [xbp-50h] BYREF
  __int64 v19; // [xsp+38h] [xbp-48h] BYREF
  __int128 v20; // [xsp+40h] [xbp-40h] BYREF
  __int128 v21; // [xsp+50h] [xbp-30h] BYREF

  v4 = v2;
  v20 = 0u;
  if ( this->vptr != nullptr )
  {
    sub_103671690(a1: &v21);
    v5 = v21;
    sub_10001022C(a1: (char *)&v21 + 8);
    if ( v5 != 0 )
    {
      sub_103671690(a1: &v21);
      sub_1036746F4(a1: &v18, a2: v21);
      v6 = sub_10001022C(a1: (char *)&v21 + 8);
      sub_1036769F8(a1: &v17, a2: v18, a3: &unk_104D8F150, a4: v6);
      v7 = v17;
      v17 = 0u;
      v8 = v20;
      v20 = v7;
      v21 = v8;
      sub_10001022C(a1: (char *)&v21 + 8);
      sub_10001022C(a1: (char *)&v17 + 8);
      sub_10001022C(a1: &v19);
    }
  }
  v9 = (PWBrushStyle *)operator new(__sz: 0x740u);
  v10 = v9;
  v16 = v20;
  if ( *((_QWORD *)&v20 + 1) != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(*((_QWORD *)&v20 + 1) + 8LL), 1u, memory_order_relaxed);
  v11 = this->f08[0];
  vptr = this->vptr;
  v15 = v11;
  if ( v11 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v11 + 8), 1u, memory_order_relaxed);
  PWBrushStyle__ctor(this: v9, a2: &v16, a3: &vptr);
  sub_10001022C(a1: &v15);
  v12 = sub_10001022C(a1: (char *)&v16 + 8);
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: v4,
    a2: v10,
    a3: v12);
  v10->f08[10] = *v4;
  sub_10005A220(a1: &v10->f08[11], a2: v4 + 1);
  sub_10001022C(a1: (char *)&v20 + 8);
  return result;
}
