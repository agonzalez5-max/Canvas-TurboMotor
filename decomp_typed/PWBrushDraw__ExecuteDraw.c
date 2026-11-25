// PWBrushDraw__ExecuteDraw @ 0x1024a13d4
void __fastcall PWBrushDraw__ExecuteDraw(
        PWBrushDraw *this,
        void *a2,
        __int64 a3,
        int a4,
        __int64 a5,
        int a6,
        int a7,
        int a8)
{
  __int128 v16; // q0
  __n128 v17; // q0
  __int128 v18; // q0
  __int128 v19; // q1
  __n128 v20; // q0
  double v21; // d8
  int v22; // w1
  int v23; // w1
  int v24; // w8
  double m_scale_x; // d0
  __int64 v26; // x8
  int v27; // w9
  __int64 v28; // x8
  double v29; // d2
  double v30; // d1
  double v31; // d5
  int v32; // w8
  double v33; // d0
  double v34; // d1
  int m_flag192; // w10
  __int16 v36; // w8
  double m_scale_y; // d0
  double *v38; // x8
  double v39; // d0
  __int64 v40; // x8
  double v41; // d2
  double v42; // d1
  double v43; // d5
  double v44; // d0
  double v45; // d1
  PWBrushStyle *m_brushStyle; // x0
  __int16 v47; // [xsp+Ch] [xbp-2F4h]
  int v48; // [xsp+24h] [xbp-2DCh]
  __int64 v49; // [xsp+28h] [xbp-2D8h]
  __int64 v50; // [xsp+70h] [xbp-290h] BYREF
  __int64 v51; // [xsp+78h] [xbp-288h] BYREF
  __int128 v52; // [xsp+80h] [xbp-280h] BYREF
  double v53; // [xsp+90h] [xbp-270h]
  int v54; // [xsp+98h] [xbp-268h]
  int v55; // [xsp+9Ch] [xbp-264h]
  int v56; // [xsp+A0h] [xbp-260h]
  int v57; // [xsp+A4h] [xbp-25Ch]
  int v58; // [xsp+A8h] [xbp-258h]
  int v59; // [xsp+ACh] [xbp-254h]
  double v60; // [xsp+B0h] [xbp-250h]
  int v61; // [xsp+B8h] [xbp-248h]
  int v62; // [xsp+BCh] [xbp-244h]
  double v63; // [xsp+C0h] [xbp-240h]
  int v64; // [xsp+C8h] [xbp-238h]
  __int128 v65; // [xsp+D0h] [xbp-230h]
  _QWORD v66[2]; // [xsp+E0h] [xbp-220h] BYREF
  _QWORD v67[4]; // [xsp+F0h] [xbp-210h] BYREF
  int v68; // [xsp+110h] [xbp-1F0h]
  int v69; // [xsp+114h] [xbp-1ECh]
  int v70; // [xsp+118h] [xbp-1E8h]
  _BYTE v71[16]; // [xsp+128h] [xbp-1D8h] BYREF
  double v72; // [xsp+138h] [xbp-1C8h]
  float64x2_t v73; // [xsp+148h] [xbp-1B8h]
  int v74; // [xsp+168h] [xbp-198h]
  __int64 v75; // [xsp+16Ch] [xbp-194h]
  int m_flag256; // [xsp+174h] [xbp-18Ch]
  int v77; // [xsp+178h] [xbp-188h]
  int v78; // [xsp+17Ch] [xbp-184h]
  int v79; // [xsp+180h] [xbp-180h]
  double v80; // [xsp+188h] [xbp-178h]
  int v81; // [xsp+190h] [xbp-170h]
  int v82; // [xsp+194h] [xbp-16Ch]
  int v83; // [xsp+198h] [xbp-168h]
  int v84; // [xsp+19Ch] [xbp-164h]
  int v85; // [xsp+1A0h] [xbp-160h]
  int v86; // [xsp+1A4h] [xbp-15Ch]
  int v87; // [xsp+1A8h] [xbp-158h]
  __int64 v88; // [xsp+1B0h] [xbp-150h]
  _BYTE v89[16]; // [xsp+1C0h] [xbp-140h] BYREF
  double v90; // [xsp+1D0h] [xbp-130h]
  float64x2_t v91; // [xsp+1E0h] [xbp-120h]
  int v92; // [xsp+200h] [xbp-100h]
  __int64 m_f216; // [xsp+204h] [xbp-FCh]
  __int128 v94; // [xsp+210h] [xbp-F0h] BYREF
  int v95; // [xsp+220h] [xbp-E0h]
  __int64 v96; // [xsp+224h] [xbp-DCh]
  int v97; // [xsp+22Ch] [xbp-D4h]
  __int64 v98; // [xsp+230h] [xbp-D0h]
  int v99; // [xsp+238h] [xbp-C8h]
  double v100; // [xsp+240h] [xbp-C0h]
  int v101; // [xsp+248h] [xbp-B8h]
  __int128 v102; // [xsp+250h] [xbp-B0h]
  double v103; // [xsp+260h] [xbp-A0h]
  __int64 v104; // [xsp+268h] [xbp-98h]
  double v105; // [xsp+270h] [xbp-90h]
  __int64 v106; // [xsp+280h] [xbp-80h] BYREF
  __int64 v107; // [xsp+288h] [xbp-78h] BYREF

  if ( a2 == nullptr )
    return;
  if ( this->m_offscreenSet == nullptr )
    return;
  v16 = *(_OWORD *)&this->m_f88;
  *(_OWORD *)&this->m_f88 = 0u;
  v52 = v16;
  v17 = sub_10001022C(a1: (char *)&v52 + 8);
  (*(void (__fastcall **)(__int128 *__return_ptr, void *, __n128))(*(_QWORD *)a2 + 152LL))(a1: &v94, a2, a3: v17);
  v18 = v94;
  v94 = 0u;
  v19 = *(_OWORD *)&this->m_brushStyle;
  *(_OWORD *)&this->m_brushStyle = v18;
  v52 = v19;
  sub_10001022C(a1: (char *)&v52 + 8);
  v20 = sub_10001022C(a1: (char *)&v94 + 8);
  if ( this->m_brushStyle == nullptr )
    return;
  this->m_size = (*(double (__fastcall **)(void *, __n128))(*(_QWORD *)a2 + 136LL))(a1: a2, a2: v20);
  v21 = (*(double (__fastcall **)(void *))(*(_QWORD *)a2 + 120LL))(a1: a2);
  *(_QWORD *)this->m_f78 = (*(__int64 (__fastcall **)(void *))(*(_QWORD *)a2 + 72LL))(a1: a2);
  this->m_f78[2] = v22;
  *(_QWORD *)&this->m_f78[3] = (*(__int64 (__fastcall **)(void *))(*(_QWORD *)a2 + 88LL))(a1: a2);
  this->m_f78[5] = v23;
  sub_1024A4048(a1: this);
  this->m_f212 = 0;
  if ( a7 != 0 && this->m_f288[0] == 0 )
  {
    m_scale_x = this->m_scale_x;
    if ( m_scale_x >= 0.99999999
      && m_scale_x <= 1.00000001
      && (unsigned int)sub_1024C52E0(a1: this->m_brushStyle, a2: (unsigned int)this->m_flag256) != 0 )
    {
      v26 = *((_QWORD *)a2 + 6);
      if ( v26 == 0 || (*(_BYTE *)(v26 + 64) & 0x10) == 0 && (*(_BYTE *)(*((_QWORD *)a2 + 7) + 64LL) & 0x20) == 0 )
        this->m_f212 = 1;
    }
  }
  this->m_default224 = 33;
  sub_1024AC2DC(result: &this->m_offscreenSet->vptr, a2: 0, a3: &v106);
  if ( v106 != 0 )
    this->m_default224 = sub_10368B258();
  sub_1024C38C0(a1: this->m_brushStyle);
  this->m_f216 = v96;
  if ( HIDWORD(v94) == 0 )
    goto LABEL_13;
  switch ( v95 )
  {
    case 0:
      v24 = 1;
      goto LABEL_23;
    case 1:
      v24 = 2;
      goto LABEL_23;
    case 2:
      v24 = 3;
LABEL_23:
      this->m_flag192 = v24;
LABEL_24:
      v27 = v94;
      this->m_f196 = v97;
      HIDWORD(this->m_f200) = v27 == 27;
      sub_1024A57D8(a1: &v52);
      if ( (this->m_brushStyle->f88[72] & 1) != 0 )
      {
        sub_1024C3A34();
        if ( (v71[8] & 0x10) != 0 )
        {
          HIDWORD(v67[1]) = 1;
          v28 = 264;
        }
        else
        {
          LODWORD(v67[2]) = 1;
          v28 = 272;
        }
        v29 = *(double *)((char *)&this->vptr + v28);
        v72 = v29 * v72;
        v73 = vmulq_n_f64(v73, v29);
        v30 = v29 * (double)(int)a3;
        if ( v30 >= 0.0 )
          v31 = 0.00000001;
        else
          v31 = -0.99999999;
        v32 = (int)(v30 + v31);
        v33 = v29 * (double)SHIDWORD(a3);
        if ( v33 >= 0.0 )
          v34 = 0.00000001;
        else
          v34 = -0.99999999;
        v69 = v32;
        v70 = (int)(v33 + v34);
      }
      *(_QWORD *)&v52 = *(_QWORD *)this->m_f78;
      DWORD2(v52) = this->m_f78[2];
      v53 = sub_1024C3670(a1: this->m_brushStyle);
      m_flag192 = this->m_flag192;
      v54 = WORD2(v94) & 0x1000;
      v55 = m_flag192;
      v58 = v94;
      v59 = DWORD2(v94);
      v60 = v21;
      LODWORD(v67[1]) = sub_1024C278C(a1: this->m_brushStyle);
      v67[3] = v98;
      v68 = a8;
      v74 = a4;
      v75 = a5;
      m_flag256 = this->m_flag256;
      m_f216 = this->m_f216;
      v36 = v99;
      this->m_flag208 = v99;
      if ( (v36 & 1) != 0 )
      {
        v61 = 1;
        v62 = v36 & 0x10;
        m_scale_y = this->m_scale_y;
        v63 = v100 * m_scale_y;
        if ( v101 == 1 )
        {
          v38 = (double *)v67;
          v64 = 1;
          v39 = v105;
          v66[1] = v104;
          goto LABEL_41;
        }
        if ( v101 == 0 )
        {
          v64 = 0;
          v65 = v102;
          if ( (v36 & 0x100) != 0 )
          {
            v38 = (double *)v66;
            v39 = m_scale_y * v103;
LABEL_41:
            *v38 = v39;
          }
        }
      }
      sub_1024C1BE0(a1: &v50, a2: this->m_brushStyle);
      this->m_f70 = 0;
      LODWORD(this->m_f200) = 0;
      if ( v50 != 0 )
      {
        sub_1024C38C0(a1: v50);
        v77 = 1;
        *(double *)&this->m_f70 = sub_1024C2654(a1: v50);
        v78 = sub_1024C2818(a1: v50);
        v79 = *(_DWORD *)(v50 + 128) & 0x40000;
        v80 = sub_1024C3670(a1: v50);
        v81 = v47 & 0x1000;
        v83 = sub_1024C278C(a1: v50);
        v88 = v49;
        v82 = 0;
        if ( HIDWORD(this->m_f200) != 0 )
          goto LABEL_51;
        if ( HIDWORD(v94) != 0 )
        {
          if ( v95 != 2 || v79 == 0 && (unsigned int)sub_1024C516C(a1: v50) == 0 )
          {
LABEL_51:
            if ( (*(_BYTE *)(v50 + 712) & 1) != 0 )
            {
              sub_1024C3A34();
              if ( (v89[8] & 0x10) != 0 )
              {
                v84 = 1;
                v40 = 264;
              }
              else
              {
                v85 = 1;
                v40 = 272;
              }
              v41 = *(double *)((char *)&this->vptr + v40);
              v90 = v41 * v90;
              v91 = vmulq_n_f64(v91, v41);
              v42 = v41 * (double)(int)a3;
              if ( v42 >= 0.0 )
                v43 = 0.00000001;
              else
                v43 = -0.99999999;
              v86 = (int)(v42 + v43);
              v44 = v41 * (double)SHIDWORD(a3);
              if ( v44 >= 0.0 )
                v45 = 0.00000001;
              else
                v45 = -0.99999999;
              v87 = (int)(v44 + v45);
            }
            goto LABEL_62;
          }
          v82 = 1;
        }
        else if ( v79 == 0 )
        {
          goto LABEL_51;
        }
        LODWORD(this->m_f200) = v48;
        goto LABEL_51;
      }
LABEL_62:
      m_brushStyle = this->m_brushStyle;
      v92 = m_brushStyle->flags & 0x400;
      if ( this->m_flag192 == 2 )
      {
        v56 = (int)sub_1024C37E8(a1: this->m_size * this->m_scale_x);
        m_brushStyle = this->m_brushStyle;
      }
      else
      {
        v56 = 0;
      }
      v57 = sub_1024C3684(a1: m_brushStyle);
      this->m_f352 = 0;
      if ( a6 != 0
        && this->m_f212 == 0
        && this->m_f288[0] == 0
        && (int)sub_10267F94C() >= 2
        && (unsigned int)sub_1024C51B0(a1: this->m_brushStyle, a2: (unsigned int)this->m_flag256, a3: this->m_size) != 0 )
      {
        this->m_f352 = 2;
      }
      sub_1024A60B8(a1: this->m_f320[0], a2: &v52, a3: 1);
      sub_1024A60B8(a1: this->m_f336[0], a2: &v52, a3: this->m_f352 == 2);
      sub_1024A2250(a1: this);
      sub_1024A0410(a1: (__int64)this->m_sub1);
      sub_1024A0410(a1: (__int64)this->m_sub2);
      sub_10001022C(a1: &v51);
      sub_10001022C(a1: v89);
      sub_10001022C(a1: v71);
      sub_10001022C(a1: &v107);
      break;
    default:
LABEL_13:
      this->m_flag192 = 0;
      goto LABEL_24;
  }
}
