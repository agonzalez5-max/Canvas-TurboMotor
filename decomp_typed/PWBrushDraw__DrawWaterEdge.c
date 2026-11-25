// PWBrushDraw__DrawWaterEdge @ 0x1024a2de4
void __fastcall PWBrushDraw__DrawWaterEdge(PWBrushDraw *this, __int64 a2, __int64 a3, int a4, __int64 a5)
{
  PWBrushStyle *m_brushStyle; // x0
  atomic_uint *m_brushStyleCtrl; // x8
  __int64 *m_sub2; // x26
  __int128 v12; // q0
  __int128 v13; // q1
  __int64 *p_m_f70; // x8
  double v15; // d8
  __int64 v16; // x8
  __int64 v17; // x9
  __int64 v18; // x12
  bool v19; // zf
  float64_t v20; // x8
  float64_t v21; // x9
  float64x2_t v22; // q0
  __int64 v23; // x2
  double m_scale_x; // d0
  __int64 v25; // d2
  int64x2_t v26; // off
  __int64 v27; // d1
  __int64 v28; // d0
  __int64 v29; // d1
  int v30; // w8
  char v31; // w8
  char v32; // w23
  int v33; // w24
  _BYTE v35[4]; // [xsp+34h] [xbp-18Ch] BYREF
  _BYTE v36[4]; // [xsp+38h] [xbp-188h] BYREF
  int v37; // [xsp+3Ch] [xbp-184h] BYREF
  __int64 v38; // [xsp+40h] [xbp-180h] BYREF
  __int64 v39; // [xsp+48h] [xbp-178h] BYREF
  __int64 v40; // [xsp+50h] [xbp-170h] BYREF
  int v41; // [xsp+5Ch] [xbp-164h] BYREF
  float64_t v42; // [xsp+60h] [xbp-160h] BYREF
  double v43; // [xsp+68h] [xbp-158h] BYREF
  double v44[6]; // [xsp+70h] [xbp-150h] BYREF
  float64x2_t v45; // [xsp+A0h] [xbp-120h] BYREF
  int v46; // [xsp+B4h] [xbp-10Ch]
  __int64 *v47; // [xsp+C0h] [xbp-100h]
  _QWORD v48[10]; // [xsp+D0h] [xbp-F0h] BYREF
  double v49; // [xsp+120h] [xbp-A0h]
  __int128 v50; // [xsp+130h] [xbp-90h] BYREF
  float64x2_t v51; // [xsp+140h] [xbp-80h] BYREF

  m_brushStyle = this->m_brushStyle;
  m_brushStyleCtrl = (atomic_uint *)this->m_brushStyleCtrl;
  *(_QWORD *)&v50 = m_brushStyle;
  *((_QWORD *)&v50 + 1) = m_brushStyleCtrl;
  if ( m_brushStyleCtrl != nullptr )
    atomic_fetch_add_explicit(m_brushStyleCtrl + 2, 1u, memory_order_relaxed);
  if ( (_DWORD)a3 != 0 )
  {
    sub_1024C1BE0(a1: v48, a2: this->m_brushStyle);
    m_sub2 = this->m_sub2;
    v12 = *(_OWORD *)v48;
    v48[0] = 0;
    v48[1] = 0;
    v13 = v50;
    v50 = v12;
    *(_OWORD *)v44 = v13;
    sub_10001022C(a1: &v44[1]);
    sub_10001022C(a1: &v48[1]);
    p_m_f70 = &this->m_f70;
    m_brushStyle = (PWBrushStyle *)v50;
  }
  else
  {
    m_sub2 = this->m_sub1;
    p_m_f70 = (__int64 *)&this->m_size;
  }
  v15 = *(double *)p_m_f70;
  sub_1024C56CC(
    a1: m_brushStyle,
    a2,
    a3: (unsigned int)this->m_flag256,
    a4: v48,
    a5,
    a6: *(double *)&this->m_f90[1],
    a7: *(double *)this->m_fA0,
    a8: *(double *)this->m_fB0,
    a9: *(double *)&this->m_fB0[1]);
  v45 = 0u;
  v47 = m_sub2;
  v16 = m_sub2[9];
  v42 = 0.0;
  v43 = *(double *)&v16;
  if ( v16 != 0 )
  {
    v17 = *(unsigned int *)(v16 + 8);
    do
    {
      if ( (_DWORD)v17 == 0 )
      {
        v43 = 0.0;
        goto LABEL_14;
      }
      v18 = v17;
      atomic_compare_exchange_strong_explicit(
        (atomic_uint *volatile)(v16 + 8),
        (unsigned int *)&v18,
        v17 + 1,
        memory_order_relaxed,
        memory_order_relaxed);
      v19 = (_DWORD)v18 == (_DWORD)v17;
      v17 = v18;
    }
    while ( !v19 );
    v20 = *((double *)m_sub2 + 8);
    v42 = v20;
    v21 = v43;
    if ( v43 != 0.0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(*(_QWORD *)&v43 + 8LL), 1u, memory_order_relaxed);
  }
  else
  {
LABEL_14:
    v20 = 0.0;
    v21 = 0.0;
  }
  v22 = v45;
  v45.f64[0] = v20;
  v45.f64[1] = v21;
  v51 = v22;
  sub_10001022C(a1: &v51.f64[1]);
  v23 = *((unsigned int *)m_sub2 + 22);
  if ( a4 != 0 && (_DWORD)v23 == 1 )
    m_sub2[3] = *(_QWORD *)(a2 + 72);
  v41 = *((_DWORD *)m_sub2 + 23);
  v40 = 0;
  sub_1024C40F4(
    a1: v50,
    a2,
    a3: v23,
    a4: (unsigned int)this->m_flag256,
    a5: (unsigned int)this->m_flag616,
    a6: v44,
    a7: m_sub2 + 10,
    a8: (char *)m_sub2 + 84,
    a9: v15,
    a10: a5,
    a11: &v42,
    a12: &v41,
    a13: &v40);
  m_scale_x = this->m_scale_x;
  v25 = *(_QWORD *)&this->origin_x;
  v26.i64[0] = (int)v25;
  v26.i64[1] = SHIDWORD(v25);
  v51 = vmulq_n_f64(vsubq_f64(*(float64x2_t *)a2, vcvtq_f64_s64(v26)), m_scale_x);
  v44[0] = m_scale_x * v44[0];
  v49 = m_scale_x * v49;
  if ( v46 == 0 )
  {
    v31 = 1;
    do
    {
      v32 = v31;
      sub_102218D08(a1: (char *)&v38 + 4);
      sub_102218D08(a1: &v39);
      sub_102218D08(a1: (char *)&v39 + 4);
      sub_102218D08(a1: v36);
      sub_102218D08(a1: &v37);
      sub_102218D08(a1: &v38);
      sub_102218D08(a1: v35);
      v33 = sub_1024A4254(a1: this, a2: v48, a3);
      sub_1024A4520(a1: this, a2: v48, a3, a4: (char *)&v38 + 4, a5: v36, a6: v35);
      if ( a4 != 0 && *((_DWORD *)m_sub2 + 22) != 0 && (unsigned int)sub_1024A4470(a1: this, a2, a3: v44, a4: 0.0) != 0 )
        sub_1024A4B70(
          a1: this,
          a2: v44,
          a3: v48,
          a4: &v51,
          a5: (char *)&v38 + 4,
          a6: v36,
          a7: v35,
          a8: a3,
          a9: v33 == 0);
      if ( v33 != 0 )
        break;
      if ( *((int *)m_sub2 + 22) < 2 )
        break;
      v31 = 0;
    }
    while ( (v32 & 1) != 0 );
  }
  *((float64_t *)m_sub2 + 8) = v42;
  sub_10005A220(a1: m_sub2 + 9, a2: &v43);
  *(float64x2_t *)m_sub2 = v51;
  v27 = m_sub2[4];
  m_sub2[2] = *(_QWORD *)&v44[0];
  m_sub2[3] = v27;
  v28 = 0;
  if ( *((_DWORD *)m_sub2 + 23) == 0 )
    v28 = m_sub2[6];
  v29 = v40;
  m_sub2[5] = v28;
  m_sub2[6] = v29;
  v30 = v41;
  ++*((_DWORD *)m_sub2 + 22);
  *((_DWORD *)m_sub2 + 23) = v30;
  sub_10001022C(a1: &v43);
  sub_10001022C(a1: &v45.f64[1]);
  sub_10001022C(a1: (char *)&v50 + 8);
}
