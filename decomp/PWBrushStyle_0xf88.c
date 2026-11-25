// label: PWBrushStyle_0xf88
// addr: 0x1024c0f88
// vfunc_source: decompile
double __usercall sub_1024C0F88@<D0>(__int64 *a1@<X0>, _QWORD *a2@<X8>)
{
  __int64 v4; // x22
  __n128 v5; // q0
  __int128 v6; // q0
  __int128 v7; // q1
  _QWORD *v8; // x0
  _QWORD *v9; // x21
  __int64 v10; // x8
  __n128 v11; // q0
  double result; // d0
  __int64 v13; // [xsp+0h] [xbp-80h] BYREF
  __int64 v14; // [xsp+8h] [xbp-78h] BYREF
  __int128 v15; // [xsp+10h] [xbp-70h] BYREF
  __int128 v16; // [xsp+20h] [xbp-60h] BYREF
  __int64 v17; // [xsp+30h] [xbp-50h] BYREF
  __int64 v18; // [xsp+38h] [xbp-48h] BYREF
  __int128 v19; // [xsp+40h] [xbp-40h] BYREF
  __int128 v20; // [xsp+50h] [xbp-30h] BYREF

  v19 = 0u;
  if ( *a1 != 0 )
  {
    sub_103671690(a1: &v20);
    v4 = v20;
    sub_10001022C(a1: (char *)&v20 + 8);
    if ( v4 != 0 )
    {
      sub_103671690(a1: &v20);
      sub_1036746F4(a1: &v17, a2: v20);
      v5 = sub_10001022C(a1: (char *)&v20 + 8);
      sub_1036769F8(a1: &v16, a2: v17, a3: &unk_104D8F150, a4: v5);
      v6 = v16;
      v16 = 0u;
      v7 = v19;
      v19 = v6;
      v20 = v7;
      sub_10001022C(a1: (char *)&v20 + 8);
      sub_10001022C(a1: (char *)&v16 + 8);
      sub_10001022C(a1: &v18);
    }
  }
  v8 = operator new(__sz: 0x740u);
  v9 = v8;
  v15 = v19;
  if ( *((_QWORD *)&v19 + 1) != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(*((_QWORD *)&v19 + 1) + 8LL), 1u, memory_order_relaxed);
  v10 = a1[1];
  v13 = *a1;
  v14 = v10;
  if ( v10 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v10 + 8), 1u, memory_order_relaxed);
  sub_1024C0B64(a1: (__int64)v8, a2: (__int64 *)&v15, a3: &v13);
  sub_10001022C(a1: &v14);
  v11 = sub_10001022C(a1: (char *)&v15 + 8);
  boost::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>::shared_ptr<boost::error_info<applesauce::exceptions::tag_backtrace,applesauce::backtrace::snapshot_N<64>>>(
    a1: a2,
    a2: v9,
    a3: v11);
  v9[11] = *a2;
  sub_10005A220(a1: v9 + 12, a2: a2 + 1);
  *(_QWORD *)&result = sub_10001022C(a1: (char *)&v19 + 8).n128_u64[0];
  return result;
}
