// label: PWBrushDraw_WaterStep3_0x4520
// addr: 0x1024a4520
// vfunc_source: decompile
void __fastcall sub_1024A4520(__int64 a1, __int64 a2, __int64 a3, __int64 a4, __int64 a5, __int64 a6, __n128 a7)
{
  __int64 v13; // x8
  __int64 v14; // x8
  unsigned __int64 v15; // x25
  unsigned __int64 v16; // x26
  __int64 v17; // x0
  unsigned __int64 v18; // x8
  unsigned __int64 v19; // x2
  int v20; // w1
  unsigned __int64 v21; // x3
  __int64 v22; // x0
  unsigned __int64 v23; // x1
  __int64 v24; // x23
  __int64 v25; // x22
  __int64 v26; // x27
  unsigned int v27; // w0
  unsigned __int64 v28; // x8
  int v29; // w8
  __n128 v30; // q0
  unsigned __int64 v31; // d1
  int v32; // w24
  unsigned int v33; // w8
  double v34; // d10
  unsigned int v35; // w23
  unsigned __int64 v36; // d3
  double v37; // d0
  double v38; // d0
  double v39; // d11
  double v40; // d8
  double v41; // d10
  int v42; // w21
  int v43; // w22
  int v44; // w0
  __int64 v45; // x2
  __int64 v46; // x0
  int v47; // w1
  __int64 v48; // x1
  __int64 v49; // x0
  unsigned int v50; // w20
  unsigned int v51; // w21
  __n128 v52; // q0
  unsigned __int64 v53; // d1
  unsigned __int64 v54; // d2
  double v55; // d1
  unsigned int v56; // w0
  __int64 v57; // [xsp+0h] [xbp-C0h]
  __int64 v58; // [xsp+8h] [xbp-B8h]
  unsigned int v59; // [xsp+10h] [xbp-B0h]
  _DWORD v60[3]; // [xsp+14h] [xbp-ACh] BYREF
  __int64 v61; // [xsp+20h] [xbp-A0h] BYREF
  _DWORD v62[3]; // [xsp+28h] [xbp-98h] BYREF
  unsigned int v63; // [xsp+34h] [xbp-8Ch] BYREF
  __int64 v64; // [xsp+38h] [xbp-88h] BYREF
  int v65; // [xsp+40h] [xbp-80h] BYREF
  int v66; // [xsp+44h] [xbp-7Ch] BYREF
  int v67; // [xsp+48h] [xbp-78h]
  int v68; // [xsp+4Ch] [xbp-74h]

  v13 = *(_QWORD *)(a1 + 120);
  *(_DWORD *)(a4 + 8) = *(_DWORD *)(a1 + 128);
  *(_QWORD *)a4 = v13;
  v14 = *(_QWORD *)(a1 + 132);
  *(_DWORD *)(a5 + 8) = *(_DWORD *)(a1 + 140);
  *(_QWORD *)a5 = v14;
  if ( fabs(*(double *)(a2 + 8)) > 0.00000001
    || fabs(*(double *)(a2 + 16)) > 0.00000001
    || fabs(*(double *)(a2 + 24)) > 0.00000001 )
  {
    if ( *(_DWORD *)(a2 + 32) == 2
      || (sub_1024A4C40(a1: a4, a2: *(double *)(a1 + 144), a3: *(double *)(a1 + 152), a4: *(double *)(a1 + 160)),
          *(_DWORD *)(a2 + 32) != 1) )
    {
      sub_1024A4C40(a1: a5, a2: *(double *)(a1 + 168), a3: *(double *)(a1 + 176), a4: *(double *)(a1 + 184));
    }
  }
  a7.n128_u64[0] = *(_QWORD *)a2;
  if ( *(double *)a2 > 0.00000001 )
  {
    v15 = (unsigned __int64)(a7.n128_f64[0] * 32768.0 + 0.50000001);
    v16 = 0x8000 - v15;
    if ( (*(_BYTE *)(a1 + 224) & 0x20) != 0 && *(_DWORD *)(a2 + 36) == 1 )
    {
      LODWORD(v61) = sub_10221AA6C(a1: a4);
      HIDWORD(v61) = sub_10221AA70(a1: a4);
      v62[0] = sub_10221AA78(a1: a4);
      v66 = sub_10221AA6C(a1: a5);
      v67 = sub_10221AA70(a1: a5);
      v68 = sub_10221AA78(a1: a5);
      v17 = sub_10247A738(a1: &v61, a2: &v66, a3: v16, a4: v15, a5: *(unsigned int *)(a1 + 220), a6: 1);
      v18 = (unsigned int)(65537 * v17);
      v19 = (unsigned int)(65537 * HIDWORD(v17));
      v21 = (unsigned int)(65537 * v20);
      v22 = a4;
      v23 = v18;
    }
    else
    {
      v58 = (unsigned int)sub_10221AA80(a1: a4);
      v57 = (unsigned int)sub_10221AA84(a1: a4);
      v59 = a3;
      v24 = (unsigned int)((__int64 (__fastcall *)(__int64))sub_10221AA8C)(a1: a4);
      v25 = (unsigned int)sub_10221AA80(a1: a5);
      v26 = (unsigned int)sub_10221AA84(a1: a5);
      v27 = ((__int64 (__fastcall *)(__int64))sub_10221AA8C)(a1: a5);
      v23 = (v25 * v15 + v16 * v58 + 0x4000) >> 15;
      v19 = (v26 * v15 + v16 * v57 + 0x4000) >> 15;
      v28 = v27 * v15 + v16 * v24;
      a3 = v59;
      v21 = (v28 + 0x4000) >> 15;
      v22 = a4;
    }
    sub_10221ABCC(a1: v22, a2: v23, a3: v19, a4: v21);
  }
  v29 = *(_DWORD *)(a1 + 192);
  if ( v29 == 2 )
  {
    if ( *(_DWORD *)(a1 + 204) != 0 )
      v48 = 0;
    else
      v48 = 0xFFFFFFFFLL;
    v49 = a6;
    goto LABEL_31;
  }
  if ( v29 != 1 )
  {
    v49 = a6;
    v48 = 0xFFFFFFFFLL;
LABEL_31:
    sub_102218DD0(a1: v49, a2: v48, a3: a7);
    return;
  }
  v65 = 0;
  v64 = 0;
  v63 = 0;
  sub_1024A5A14(a1: &v61, a2: *(_QWORD *)(a1 + 320), a3);
  if ( (unsigned int)sub_102485410(a1: v61, a2: &v65, a3: (char *)&v64 + 4, a4: &v64, a5: &v63) != 0 )
  {
    v32 = *(_DWORD *)(a1 + 204);
    v33 = v32 != 0 ? 0 : -1;
    v34 = (double)v33;
    LODWORD(v31) = v65;
    v30.n128_f64[0] = (1.0 - *(double *)(a2 + 56)) * (double)v31 + (double)v33 * *(double *)(a2 + 56) + 0.50000001;
    v35 = (unsigned int)v30.n128_f64[0];
    sub_102218DD0(a1: a6, a2: (unsigned int)v30.n128_f64[0], a3: v30);
    if ( v35 != 0 )
    {
      v37 = *(double *)(a2 + 48);
      if ( v37 < 0.99999999 )
      {
        if ( v37 <= 0.00000001 || v32 != 0 )
        {
          if ( v65 != 0 )
            sub_10221ABCC(a1: a4, a2: HIDWORD(v64), a3: (unsigned int)v64, a4: v63);
        }
        else
        {
          v38 = v37 * v37;
          LODWORD(v36) = v65;
          v39 = (1.0 - v38) * (double)v36;
          v40 = v38 * v34;
          v41 = 1.0 / (v38 * v34 + v39);
          if ( (*(_BYTE *)(a1 + 224) & 0x20) != 0 && *(_DWORD *)(a2 + 36) == 1 )
          {
            v42 = sub_10221AA6C(a1: a4);
            v43 = sub_10221AA70(a1: a4);
            v44 = sub_10221AA78(a1: a4);
            v66 = v42;
            v67 = v43;
            v68 = v44;
            v60[0] = HIWORD(v64);
            v60[1] = WORD1(v64);
            v60[2] = HIWORD(v63);
            v45 = (unsigned int)(v40 * v41 * 65535.0 + 0.50000001);
            v46 = sub_10247A738(
                    a1: &v66,
                    a2: v60,
                    a3: v45,
                    a4: (unsigned int)(0xFFFF - v45),
                    a5: *(unsigned int *)(a1 + 220),
                    a6: 1);
            sub_10221ABCC(
              a1: a4,
              a2: (unsigned int)(65537 * v46),
              a3: (unsigned int)(65537 * HIDWORD(v46)),
              a4: (unsigned int)(65537 * v47));
          }
          else
          {
            v50 = sub_10221AA80(a1: a4);
            v51 = sub_10221AA84(a1: a4);
            v52 = sub_10221AA8C(a1: a4);
            v52.n128_u32[0] = HIDWORD(v64);
            *(double *)&v53 = v40 * (double)v50;
            v52.n128_f64[0] = v41 * (*(double *)&v53 + (double)v52.n128_u64[0] * v39);
            LODWORD(v53) = v64;
            *(double *)&v54 = v40 * (double)v51;
            v55 = v41 * (*(double *)&v54 + (double)v53 * v39);
            LODWORD(v54) = v63;
            sub_10221ABCC(
              a1: a4,
              a2: (unsigned int)(v52.n128_f64[0] + 0.50000001),
              a3: (unsigned int)(v55 + 0.50000001),
              a4: (unsigned int)(v41 * (v40 * (double)v56 + (double)v54 * v39) + 0.50000001));
          }
        }
      }
    }
  }
  sub_10001022C(a1: v62);
}
