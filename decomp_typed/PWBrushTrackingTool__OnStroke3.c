// PWBrushTrackingTool__OnStroke3 @ 0x1028ef1d8
void __fastcall PWBrushTrackingTool__OnStroke3(PWBrushTrackingTool *this, void *a2, void *a3)
{
  __int64 v6; // x8
  __int64 v7; // x8
  __int64 v8; // x8
  __int64 v9; // x8
  __int64 v10; // x8
  __int64 v11; // x8
  __int128 v12; // q1
  __int128 v13; // q1
  __int128 v14; // q1
  int v15; // w8
  __int64 v16; // x8
  __int64 v17; // x0
  double v18; // d8
  __int64 v19; // x0
  __n128 v20; // q0
  _BYTE v21[16]; // [xsp+8h] [xbp-158h] BYREF
  __int64 v22; // [xsp+18h] [xbp-148h] BYREF
  __int64 v23; // [xsp+20h] [xbp-140h] BYREF
  __int64 a2a; // [xsp+28h] [xbp-138h] BYREF
  _QWORD a2_8[2]; // [xsp+30h] [xbp-130h] BYREF
  _QWORD v26[2]; // [xsp+40h] [xbp-120h] BYREF
  _QWORD v27[2]; // [xsp+50h] [xbp-110h] BYREF
  _QWORD v28[2]; // [xsp+60h] [xbp-100h] BYREF
  _QWORD v29[2]; // [xsp+70h] [xbp-F0h] BYREF
  __int64 v30; // [xsp+80h] [xbp-E0h] BYREF
  __int128 v31; // [xsp+88h] [xbp-D8h]
  __int128 v32; // [xsp+98h] [xbp-C8h]
  __int128 v33; // [xsp+A8h] [xbp-B8h]
  __int128 v34; // [xsp+B8h] [xbp-A8h]
  __int128 v35; // [xsp+C8h] [xbp-98h]
  __int128 v36; // [xsp+D8h] [xbp-88h]
  __int128 v37; // [xsp+E8h] [xbp-78h]
  __int64 v38; // [xsp+F8h] [xbp-68h]
  __int64 (__fastcall **v39)(); // [xsp+100h] [xbp-60h] BYREF
  _QWORD v40[3]; // [xsp+108h] [xbp-58h] BYREF

  v6 = *((_QWORD *)a2 + 1);
  a2a = *(_QWORD *)a2;
  a2_8[0] = v6;
  if ( v6 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v6 + 8), 1u, memory_order_relaxed);
  v7 = *((_QWORD *)a2 + 3);
  a2_8[1] = *((_QWORD *)a2 + 2);
  v26[0] = v7;
  if ( v7 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v7 + 8), 1u, memory_order_relaxed);
  v8 = *((_QWORD *)a2 + 5);
  v26[1] = *((_QWORD *)a2 + 4);
  v27[0] = v8;
  if ( v8 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v8 + 8), 1u, memory_order_relaxed);
  v9 = *((_QWORD *)a2 + 7);
  v27[1] = *((_QWORD *)a2 + 6);
  v28[0] = v9;
  if ( v9 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v9 + 8), 1u, memory_order_relaxed);
  v10 = *((_QWORD *)a2 + 9);
  v28[1] = *((_QWORD *)a2 + 8);
  v29[0] = v10;
  if ( v10 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v10 + 8), 1u, memory_order_relaxed);
  v11 = *((_QWORD *)a2 + 11);
  v29[1] = *((_QWORD *)a2 + 10);
  v30 = v11;
  if ( v11 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v11 + 8), 1u, memory_order_relaxed);
  v12 = *((_OWORD *)a2 + 11);
  v35 = *((_OWORD *)a2 + 10);
  v36 = v12;
  v37 = *((_OWORD *)a2 + 12);
  v38 = *((_QWORD *)a2 + 26);
  v13 = *((_OWORD *)a2 + 7);
  v31 = *((_OWORD *)a2 + 6);
  v32 = v13;
  v14 = *((_OWORD *)a2 + 9);
  v15 = *((_DWORD *)a2 + 46);
  v33 = *((_OWORD *)a2 + 8);
  v34 = v14;
  if ( (v15 & 0xFFFFFFFE) == 2 || v15 == 4 && this->m_state438 != 0 )
  {
    sub_1028EE390(a1: &this->m_tracking);
    if ( this->m_state434 != 0 )
    {
      v16 = *((_QWORD *)a2 + 1);
      v22 = *(_QWORD *)a2;
      v23 = v16;
      if ( v16 != 0 )
        atomic_fetch_add_explicit((atomic_uint *volatile)(v16 + 8), 1u, memory_order_relaxed);
      sub_1028EF4C8(a1: this, a2: &v22);
      sub_10001022C(a1: &v23);
    }
  }
  if ( this->m_state434 == 0 )
  {
    sub_1028EE2E4(a1: &v39, a2: &this->m_tracking);
    *(_QWORD *)&v35 = sub_1024A9958(a1: v39, a2: *(double *)&v35);
    sub_10001022C(a1: v40);
  }
  v17 = sub_10214DC18(a1: &unk_104CB31A8);
  sub_1021B0540(a1: &this->m_dispatcher, a2: v17);
  PWBrushTool__OnEvent3((PWBrushTool *)this, a2: &a2a, a3);
  if ( this->m_state434 != 0 )
  {
    LODWORD(v39) = 0;
    sub_10131AA14(a1: *(_QWORD *)a2, a2: 9501, a3: &v39);
    if ( (_DWORD)v39 != 0 )
      v18 = 3.0;
    else
      v18 = 0.5;
  }
  else
  {
    v18 = 3.0;
  }
  sub_103120E98(a1: v21);
  sub_103120EE8(a1: v21, a2: v18);
  v19 = sub_10214DC18(a1: &unk_104CB31A8);
  v40[1] = 0;
  v40[2] = this;
  v39 = &boost::function_n<unsigned int,Planeswalker::PWEvent &>::assign_to<boost::_bi::bind_t<boost::_bi::unspecified,boost::_mfi::mf<unsigned int (Planeswalker::PWBrushTrackingTool::*)(Planeswalker::PWEvent &),unsigned int,Planeswalker::PWBrushTrackingTool,Planeswalker::PWEvent &>,boost::_bi::list<boost::_bi::value<Planeswalker::PWBrushTrackingTool*>,boost::arg<1>>>>(boost::_bi::bind_t<boost::_bi::unspecified,boost::_mfi::mf<unsigned int (Planeswalker::PWBrushTrackingTool::*)(Planeswalker::PWEvent &),unsigned int,Planeswalker::PWBrushTrackingTool,Planeswalker::PWEvent &>,boost::_bi::list<boost::_bi::value<Planeswalker::PWBrushTrackingTool*>,boost::arg<1>>>)::stored_vtable;
  v40[0] = sub_1028EF608;
  sub_1021B043C(a1: &this->m_dispatcher, a2: v19, a3: v21, a4: &v39);
  v20.n128_f64[0] = sub_100016E30(a1: &v39);
  nullsub_3405(a1: v21, a2: v20);
  sub_10001022C(a1: &v30);
  sub_10001022C(a1: v29);
  sub_10001022C(a1: v28);
  sub_10001022C(a1: v27);
  sub_10001022C(a1: v26);
  sub_10001022C(a1: a2_8);
}
