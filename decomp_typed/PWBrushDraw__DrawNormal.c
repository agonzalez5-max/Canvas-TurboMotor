// PWBrushDraw__DrawNormal @ 0x1024a31a4
void __fastcall PWBrushDraw__DrawNormal(PWBrushDraw *this, void *a2, __int64 a3, int a4, int a5, __int64 a6)
{
  PWBrushStyle *m_brushStyle; // x0
  atomic_uint *m_brushStyleCtrl; // x8
  __int128 v13; // q0
  __int128 v14; // q1
  __int64 *p_m_f70; // x8
  double v16; // d8
  int v17; // w0
  _BOOL8 v18; // x26
  _BOOL4 v19; // w21
  double v20; // d0
  __int64 v21; // d2
  int64x2_t v22; // off
  __int64 v23; // x27
  __int64 v24; // x0
  float64_t v25; // d1
  double m_scale_x; // d0
  __int64 v27; // d2
  int64x2_t v28; // off
  char v29; // w8
  int v30; // [xsp+10h] [xbp-270h]
  int v31; // [xsp+14h] [xbp-26Ch]
  char v32; // [xsp+18h] [xbp-268h]
  double v34[8]; // [xsp+20h] [xbp-260h] BYREF
  _DWORD v35[8]; // [xsp+60h] [xbp-220h]
  float64x2_t v36; // [xsp+80h] [xbp-200h] BYREF
  _QWORD v37[12]; // [xsp+90h] [xbp-1F0h] BYREF
  _BYTE v38[4]; // [xsp+F0h] [xbp-190h] BYREF
  int v39; // [xsp+F4h] [xbp-18Ch]
  double v40; // [xsp+F8h] [xbp-188h]
  __int64 v41; // [xsp+110h] [xbp-170h]
  __int64 v42; // [xsp+118h] [xbp-168h] BYREF
  double v43[8]; // [xsp+120h] [xbp-160h] BYREF
  _QWORD v44[5]; // [xsp+160h] [xbp-120h]
  _BYTE v45[4]; // [xsp+18Ch] [xbp-F4h] BYREF
  _BYTE v46[4]; // [xsp+190h] [xbp-F0h] BYREF
  int v47; // [xsp+194h] [xbp-ECh] BYREF
  __int64 v48; // [xsp+198h] [xbp-E8h] BYREF
  __int64 v49; // [xsp+1A0h] [xbp-E0h] BYREF
  double v50[11]; // [xsp+1A8h] [xbp-D8h] BYREF
  __int128 v51; // [xsp+200h] [xbp-80h] BYREF

  m_brushStyle = this->m_brushStyle;
  m_brushStyleCtrl = (atomic_uint *)this->m_brushStyleCtrl;
  *(_QWORD *)&v51 = m_brushStyle;
  *((_QWORD *)&v51 + 1) = m_brushStyleCtrl;
  if ( m_brushStyleCtrl != nullptr )
    atomic_fetch_add_explicit(m_brushStyleCtrl + 2, 1u, memory_order_relaxed);
  if ( (_DWORD)a3 != 0 )
  {
    sub_1024C1BE0(a1: v34, a2: this->m_brushStyle);
    v13 = *(_OWORD *)v34;
    *(_OWORD *)v34 = 0u;
    v14 = v51;
    v51 = v13;
    *(_OWORD *)v43 = v14;
    sub_10001022C(a1: &v43[1]);
    sub_10001022C(a1: &v34[1]);
    p_m_f70 = &this->m_f70;
    m_brushStyle = (PWBrushStyle *)v51;
  }
  else
  {
    p_m_f70 = (__int64 *)&this->m_size;
  }
  v16 = *(double *)p_m_f70;
  sub_1024C56CC(
    a1: m_brushStyle,
    a2,
    a3: (unsigned int)this->m_flag256,
    a4: v50,
    a5: a6,
    a6: *(double *)&this->m_f90[1],
    a7: *(double *)this->m_fA0,
    a8: *(double *)this->m_fB0,
    a9: *(double *)&this->m_fB0[1]);
  v50[10] = this->m_scale_y * v50[10];
  v32 = 1;
  v30 = a5;
  do
  {
    sub_102218D08(a1: (char *)&v48 + 4);
    sub_102218D08(a1: &v49);
    sub_102218D08(a1: (char *)&v49 + 4);
    sub_102218D08(a1: v46);
    sub_102218D08(a1: &v47);
    sub_102218D08(a1: &v48);
    sub_102218D08(a1: v45);
    v17 = sub_1024A4254(a1: this, a2: v50, a3);
    v31 = v17;
    v18 = v17 != 0 && a5 != 0;
    v19 = v17 == 0;
    v43[6] = 0.0;
    v43[7] = 0.0;
    v44[2] = 0;
    sub_1024C3A90(
      a1: v51,
      a2,
      a3: (unsigned int)this->m_flag256,
      a4: v18,
      a5: (unsigned int)this->m_flag616,
      a6: v43,
      a7: a6,
      a8: v16);
    if ( (*(_BYTE *)(v51 + 1572) & 1) != 0 )
    {
      v41 = 0;
      v42 = 0;
      sub_1024C5A24(a1: v16, a2: v43[4]);
      if ( (unsigned int)sub_1024A4470(a1: this, a2, a3: v43, a4: v40) != 0 && v39 >= 1 )
      {
        v23 = 0;
        do
        {
          qmemcpy(v37, v50, 88);
          sub_1024C5D8C(
            a1: v51,
            a2: v37,
            a3: a6,
            a4: *(double *)&this->m_f90[1],
            a5: *(double *)this->m_fA0,
            a6: *(double *)this->m_fB0,
            a7: *(double *)&this->m_fB0[1]);
          v24 = sub_1024A4520(a1: this, a2: v37, a3, a4: (char *)&v48 + 4, a5: v46, a6: v45);
          v36.f64[0] = sub_1024A4A10(a1: v24, a2: v38, a3: v23, a4: a6, a5: *(double *)a2, a6: *((double *)a2 + 1));
          v36.f64[1] = v25;
          qmemcpy(v34, v43, sizeof(v34));
          if ( *(_QWORD *)&v43[7] != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(*(_QWORD *)&v43[7] + 8LL), 1u, memory_order_relaxed);
          qmemcpy(v35, v44, 28);
          sub_1024C5B50(a1: v51, a2, a3: v34, a4: v18, a5: a6);
          if ( a4 != 0 && v35[1] == 0 )
          {
            m_scale_x = this->m_scale_x;
            v27 = *(_QWORD *)&this->origin_x;
            v28.i64[0] = (int)v27;
            v28.i64[1] = SHIDWORD(v27);
            v36 = vmulq_n_f64(vsubq_f64(v36, vcvtq_f64_s64(v28)), m_scale_x);
            v34[0] = m_scale_x * v34[0];
            sub_1024A4B70(a1: this, a2: v34, a3: v50, a4: &v36, a5: (char *)&v48 + 4, a6: v46, a7: v45, a8: a3, a9: v19);
          }
          sub_10001022C(a1: &v34[7]);
          v23 = (unsigned int)(v23 + 1);
        }
        while ( (int)v23 < v39 );
      }
      sub_10001022C(a1: &v42);
      a5 = v30;
    }
    else
    {
      sub_1024A4520(a1: this, a2: v50, a3, a4: (char *)&v48 + 4, a5: v46, a6: v45);
      if ( a4 != 0 && HIDWORD(v44[0]) == 0 && (unsigned int)sub_1024A4470(a1: this, a2, a3: v43, a4: 0.0) != 0 )
      {
        v20 = this->m_scale_x;
        v21 = *(_QWORD *)&this->origin_x;
        v22.i64[0] = (int)v21;
        v22.i64[1] = SHIDWORD(v21);
        *(float64x2_t *)v34 = vmulq_n_f64(vsubq_f64(*(float64x2_t *)a2, vcvtq_f64_s64(v22)), v20);
        v43[0] = v20 * v43[0];
        sub_1024A4B70(a1: this, a2: v43, a3: v50, a4: v34, a5: (char *)&v48 + 4, a6: v46, a7: v45, a8: a3, a9: v19);
      }
    }
    sub_10001022C(a1: &v43[7]);
    v29 = (v31 == 0) & v32;
    v32 = 0;
  }
  while ( v29 != 0 );
  sub_10001022C(a1: (char *)&v51 + 8);
}
