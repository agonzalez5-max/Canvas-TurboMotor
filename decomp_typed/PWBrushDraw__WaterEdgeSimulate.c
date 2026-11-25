// PWBrushDraw__WaterEdgeSimulate @ 0x1024a4520
void __fastcall PWBrushDraw__WaterEdgeSimulate(
        PWBrushDraw *this,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        void *a7)
{
  __n128 v7; // q0
  __int64 v14; // x8
  __int64 v15; // x8
  unsigned __int64 v16; // x25
  unsigned __int64 v17; // x26
  __int64 v18; // x0
  unsigned __int64 v19; // x8
  unsigned __int64 v20; // x2
  int v21; // w1
  unsigned __int64 v22; // x3
  __int64 v23; // x0
  unsigned __int64 v24; // x1
  unsigned int v25; // w0
  __int64 v26; // x23
  __int64 v27; // x22
  __int64 v28; // x27
  unsigned int v29; // w0
  unsigned __int64 v30; // x8
  int m_flag192; // w8
  __n128 v32; // q0
  unsigned __int64 v33; // d1
  int m_f200_high; // w24
  unsigned int v35; // w8
  double v36; // d10
  unsigned int v37; // w23
  unsigned __int64 v38; // d3
  double v39; // d0
  double v40; // d0
  double v41; // d11
  double v42; // d8
  double v43; // d10
  int v44; // w21
  int v45; // w22
  int v46; // w0
  __int64 v47; // x2
  __int64 v48; // x0
  int v49; // w1
  __int64 v50; // x1
  __int64 v51; // x0
  unsigned int v52; // w20
  unsigned int v53; // w21
  __n128 v54; // q0
  unsigned __int64 v55; // d1
  unsigned __int64 v56; // d2
  double v57; // d1
  unsigned int v58; // w0
  __int64 v59; // [xsp+0h] [xbp-C0h]
  __int64 v60; // [xsp+8h] [xbp-B8h]
  unsigned int v61; // [xsp+10h] [xbp-B0h]
  _DWORD v62[3]; // [xsp+14h] [xbp-ACh] BYREF
  __int64 v63; // [xsp+20h] [xbp-A0h] BYREF
  _DWORD v64[3]; // [xsp+28h] [xbp-98h] BYREF
  unsigned int v65; // [xsp+34h] [xbp-8Ch] BYREF
  __int64 v66; // [xsp+38h] [xbp-88h] BYREF
  int v67; // [xsp+40h] [xbp-80h] BYREF
  int v68; // [xsp+44h] [xbp-7Ch] BYREF
  int v69; // [xsp+48h] [xbp-78h]
  int v70; // [xsp+4Ch] [xbp-74h]

  v14 = *(_QWORD *)this->m_f78;
  *(_DWORD *)(a4 + 8) = this->m_f78[2];
  *(_QWORD *)a4 = v14;
  v15 = *(_QWORD *)&this->m_f78[3];
  *(_DWORD *)(a5 + 8) = this->m_f78[5];
  *(_QWORD *)a5 = v15;
  if ( fabs(*(double *)(a2 + 8)) > 0.00000001
    || fabs(*(double *)(a2 + 16)) > 0.00000001
    || fabs(*(double *)(a2 + 24)) > 0.00000001 )
  {
    if ( *(_DWORD *)(a2 + 32) == 2
      || (sub_1024A4C40(a1: a4, a2: *(double *)this->m_f90, a3: *(double *)&this->m_f90[1], a4: *(double *)this->m_fA0),
          *(_DWORD *)(a2 + 32) != 1) )
    {
      sub_1024A4C40(a1: a5, a2: *(double *)&this->m_fA0[1], a3: *(double *)this->m_fB0, a4: *(double *)&this->m_fB0[1]);
    }
  }
  v7.n128_u64[0] = *(_QWORD *)a2;
  if ( *(double *)a2 > 0.00000001 )
  {
    v16 = (unsigned __int64)(v7.n128_f64[0] * 32768.0 + 0.50000001);
    v17 = 0x8000 - v16;
    if ( (this->m_default224 & 0x20) != 0 && *(_DWORD *)(a2 + 36) == 1 )
    {
      LODWORD(v63) = sub_10221AA6C(a1: a4);
      HIDWORD(v63) = sub_10221AA70(a1: a4);
      v64[0] = sub_10221AA78(a1: a4);
      v68 = sub_10221AA6C(a1: a5);
      v69 = sub_10221AA70(a1: a5);
      v70 = sub_10221AA78(a1: a5);
      v18 = sub_10247A738(a1: &v63, a2: &v68, a3: v17, a4: v16, a5: HIDWORD(this->m_f216), a6: 1);
      v19 = (unsigned int)(65537 * v18);
      v20 = (unsigned int)(65537 * HIDWORD(v18));
      v22 = (unsigned int)(65537 * v21);
      v23 = a4;
      v24 = v19;
    }
    else
    {
      v60 = (unsigned int)sub_10221AA80(a1: a4);
      v59 = (unsigned int)sub_10221AA84(a1: a4);
      sub_10221AA8C(a1: a4);
      v61 = a3;
      v26 = v25;
      v27 = (unsigned int)sub_10221AA80(a1: a5);
      v28 = (unsigned int)sub_10221AA84(a1: a5);
      sub_10221AA8C(a1: a5);
      v24 = (v27 * v16 + v17 * v60 + 0x4000) >> 15;
      v20 = (v28 * v16 + v17 * v59 + 0x4000) >> 15;
      v30 = v29 * v16 + v17 * v26;
      a3 = v61;
      v22 = (v30 + 0x4000) >> 15;
      v23 = a4;
    }
    sub_10221ABCC(a1: v23, a2: v24, a3: v20, a4: v22);
  }
  m_flag192 = this->m_flag192;
  if ( m_flag192 == 2 )
  {
    if ( HIDWORD(this->m_f200) != 0 )
      v50 = 0;
    else
      v50 = 0xFFFFFFFFLL;
    v51 = a6;
    goto LABEL_31;
  }
  if ( m_flag192 != 1 )
  {
    v51 = a6;
    v50 = 0xFFFFFFFFLL;
LABEL_31:
    sub_102218DD0(a1: v51, a2: v50, a3: v7);
    return;
  }
  v67 = 0;
  v66 = 0;
  v65 = 0;
  sub_1024A5A14(a1: &v63, a2: this->m_f320[0], a3);
  if ( (unsigned int)sub_102485410(a1: v63, a2: &v67, a3: (char *)&v66 + 4, a4: &v66, a5: &v65) != 0 )
  {
    m_f200_high = HIDWORD(this->m_f200);
    v35 = m_f200_high != 0 ? 0 : -1;
    v36 = (double)v35;
    LODWORD(v33) = v67;
    v32.n128_f64[0] = (1.0 - *(double *)(a2 + 56)) * (double)v33 + (double)v35 * *(double *)(a2 + 56) + 0.50000001;
    v37 = (unsigned int)v32.n128_f64[0];
    sub_102218DD0(a1: a6, a2: (unsigned int)v32.n128_f64[0], a3: v32);
    if ( v37 != 0 )
    {
      v39 = *(double *)(a2 + 48);
      if ( v39 < 0.99999999 )
      {
        if ( v39 <= 0.00000001 || m_f200_high != 0 )
        {
          if ( v67 != 0 )
            sub_10221ABCC(a1: a4, a2: HIDWORD(v66), a3: (unsigned int)v66, a4: v65);
        }
        else
        {
          v40 = v39 * v39;
          LODWORD(v38) = v67;
          v41 = (1.0 - v40) * (double)v38;
          v42 = v40 * v36;
          v43 = 1.0 / (v40 * v36 + v41);
          if ( (this->m_default224 & 0x20) != 0 && *(_DWORD *)(a2 + 36) == 1 )
          {
            v44 = sub_10221AA6C(a1: a4);
            v45 = sub_10221AA70(a1: a4);
            v46 = sub_10221AA78(a1: a4);
            v68 = v44;
            v69 = v45;
            v70 = v46;
            v62[0] = HIWORD(v66);
            v62[1] = WORD1(v66);
            v62[2] = HIWORD(v65);
            v47 = (unsigned int)(v42 * v43 * 65535.0 + 0.50000001);
            v48 = sub_10247A738(
                    a1: &v68,
                    a2: v62,
                    a3: v47,
                    a4: (unsigned int)(0xFFFF - v47),
                    a5: HIDWORD(this->m_f216),
                    a6: 1);
            sub_10221ABCC(
              a1: a4,
              a2: (unsigned int)(65537 * v48),
              a3: (unsigned int)(65537 * HIDWORD(v48)),
              a4: (unsigned int)(65537 * v49));
          }
          else
          {
            v52 = sub_10221AA80(a1: a4);
            v53 = sub_10221AA84(a1: a4);
            v54 = sub_10221AA8C(a1: a4);
            v54.n128_u32[0] = HIDWORD(v66);
            *(double *)&v55 = v42 * (double)v52;
            v54.n128_f64[0] = v43 * (*(double *)&v55 + (double)v54.n128_u64[0] * v41);
            LODWORD(v55) = v66;
            *(double *)&v56 = v42 * (double)v53;
            v57 = v43 * (*(double *)&v56 + (double)v55 * v41);
            LODWORD(v56) = v65;
            sub_10221ABCC(
              a1: a4,
              a2: (unsigned int)(v54.n128_f64[0] + 0.50000001),
              a3: (unsigned int)(v57 + 0.50000001),
              a4: (unsigned int)(v43 * (v42 * (double)v58 + (double)v56 * v41) + 0.50000001));
          }
        }
      }
    }
  }
  sub_10001022C(a1: v64);
}
