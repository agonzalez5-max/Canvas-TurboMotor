// label: PWGaussianBlurFilterPass_finish
// addr: 0x102acfb1c
// vfunc_source: decompile
bool __fastcall sub_102ACFB1C(__int64 a1, __int64 a2, __int64 a3)
{
  __int64 v5; // x8
  __int64 v6; // x9
  __int128 v8; // q0
  unsigned __int64 v9; // x27
  __n128 v10; // q0
  __n128 v11; // q0
  unsigned int v12; // w23
  int v13; // w23
  int v14; // x0^4
  __int64 v15; // x1
  unsigned __int64 v16; // x28
  double v17; // d0
  __n128 v18; // q0
  __int64 v19; // x24
  double v20; // d8
  __int64 v21; // x0
  int v22; // w25
  int v23; // w25
  __n128 v24; // q0
  _BOOL8 v25; // x21
  int v26; // w23
  int v27; // w25
  int v28; // w0
  bool v29; // w24
  _BOOL8 v30; // x28
  int v31; // w24
  int v32; // w25
  int v33; // w21
  int v34; // w23
  __int64 v35; // x26
  __int64 v36; // x27
  __int64 v37; // x24
  __int64 v38; // x25
  int v39; // w1
  double v40; // d8
  __int64 v41; // x0
  int v42; // w22
  int v43; // w22
  int v44; // w21
  unsigned __int64 v46; // [xsp+8h] [xbp-588h]
  unsigned __int64 v47; // [xsp+10h] [xbp-580h]
  int v48; // [xsp+18h] [xbp-578h]
  int v49; // [xsp+1Ch] [xbp-574h]
  __int64 v50; // [xsp+20h] [xbp-570h] BYREF
  __int64 v51; // [xsp+28h] [xbp-568h] BYREF
  __int64 v52; // [xsp+30h] [xbp-560h] BYREF
  __int64 v53; // [xsp+38h] [xbp-558h] BYREF
  __int64 v54; // [xsp+40h] [xbp-550h] BYREF
  __int64 v55; // [xsp+48h] [xbp-548h] BYREF
  __int64 v56; // [xsp+50h] [xbp-540h] BYREF
  __int64 v57; // [xsp+58h] [xbp-538h] BYREF
  __int64 v58; // [xsp+60h] [xbp-530h] BYREF
  int v59; // [xsp+68h] [xbp-528h]
  _QWORD v60[2]; // [xsp+70h] [xbp-520h] BYREF
  unsigned __int64 v61; // [xsp+80h] [xbp-510h] BYREF
  __int64 v62; // [xsp+88h] [xbp-508h] BYREF
  __int64 v63; // [xsp+90h] [xbp-500h] BYREF
  __int64 v64; // [xsp+98h] [xbp-4F8h]
  _QWORD v65[7]; // [xsp+A0h] [xbp-4F0h] BYREF
  __int64 v66; // [xsp+D8h] [xbp-4B8h] BYREF
  __int64 v67; // [xsp+E0h] [xbp-4B0h] BYREF
  __int64 v68; // [xsp+E8h] [xbp-4A8h] BYREF
  __int64 v69; // [xsp+F0h] [xbp-4A0h] BYREF
  __int64 v70; // [xsp+F8h] [xbp-498h] BYREF
  __int64 v71; // [xsp+100h] [xbp-490h] BYREF
  __int64 v72; // [xsp+108h] [xbp-488h] BYREF
  __int64 v73; // [xsp+110h] [xbp-480h] BYREF
  _QWORD v74[39]; // [xsp+118h] [xbp-478h] BYREF
  __int64 v75; // [xsp+250h] [xbp-340h] BYREF
  __int64 v76; // [xsp+258h] [xbp-338h] BYREF
  _QWORD v77[2]; // [xsp+260h] [xbp-330h] BYREF
  _BYTE v78[312]; // [xsp+270h] [xbp-320h] BYREF
  __int64 v79; // [xsp+3A8h] [xbp-1E8h] BYREF
  __int64 v80; // [xsp+3B0h] [xbp-1E0h] BYREF
  _BYTE v81[312]; // [xsp+3B8h] [xbp-1D8h] BYREF
  __int64 v82; // [xsp+4F0h] [xbp-A0h] BYREF
  __int64 v83; // [xsp+4F8h] [xbp-98h] BYREF
  __int128 v84; // [xsp+500h] [xbp-90h] BYREF
  int v85[8]; // [xsp+510h] [xbp-80h] BYREF

  if ( *(_DWORD *)(a1 + 12) >= *(_DWORD *)(a1 + 8) )
  {
    sub_102C791F8(a1: a2);
    sub_102C79208(a1: a2, a2: *(unsigned int *)(a1 + 12));
    return false;
  }
  v5 = *(unsigned int *)(a1 + 16);
  v6 = *(_QWORD *)(a1 + 24);
  if ( (int)v5 >= (int)((unsigned __int64)(*(_QWORD *)(a1 + 32) - v6) >> 4) )
  {
LABEL_62:
    sub_102C791F8(a1: a2);
    sub_102C79208(a1: a2, a2: *(unsigned int *)(a1 + 12));
    return *(_DWORD *)(a1 + 12) < *(_DWORD *)(a1 + 8);
  }
  v8 = 0u;
  *(_OWORD *)v85 = 0u;
  if ( (v5 & 0x80000000) == 0 )
    v8 = *(_OWORD *)(v6 + 16 * v5);
  v84 = v8;
  v9 = sub_102C79158(a1: a3);
  sub_102C790CC(a1: &v82, a2: a3);
  sub_103690AD4(a1: v81, a2: v82, a3: v10);
  if ( (unsigned int)sub_103690C34(a1: v81, a2: 1) == 0 )
  {
LABEL_37:
    sub_103690C1C(a1: v81);
    sub_10001022C(a1: &v83);
    return false;
  }
  sub_102C790AC(a1: &v79, a2: a3);
  sub_103690AD4(a1: v78, a2: v79, a3: v11);
  if ( (unsigned int)sub_103690C34(a1: v78, a2: 0) == 0 )
  {
    sub_103690C1C(a1: v78);
    sub_10001022C(a1: &v80);
    goto LABEL_37;
  }
  v12 = sub_102C7917C(a1: a3);
  v77[0] = 0;
  v77[1] = v12 | (unsigned __int64)(sub_102C7918C(a1: a3) << 32);
  v13 = sub_102C79158(a1: a3);
  v14 = (unsigned __int64)sub_102C79158(a1: a3) >> 32;
  sub_10221B278(a1: v77, a2: (unsigned int)-v13, a3: (unsigned int)-v14);
  v74[0] = sub_10368A964(a1: v79);
  v74[1] = v15;
  sub_10221B560(a1: v77, a2: v74);
  v16 = HIDWORD(v9);
  v17 = *(double *)(a1 + 2352);
  if ( v17 < 0.0 || fabs(v17) <= 0.00000001 )
  {
    *(_OWORD *)v85 = v84;
    LODWORD(v25) = 1;
    goto LABEL_50;
  }
  if ( (unsigned int)sub_102C79114(a1: a3) == 0 )
  {
    if ( (unsigned int)sub_10252C5DC(a1: a1 + 48) == 0 )
    {
      v56 = v82;
      v57 = v83;
      if ( v83 != 0 )
        atomic_fetch_add_explicit((atomic_uint *volatile)(v83 + 8), 1u, memory_order_relaxed);
      v54 = v79;
      v55 = v80;
      if ( v80 != 0 )
        atomic_fetch_add_explicit((atomic_uint *volatile)(v80 + 8), 1u, memory_order_relaxed);
      v74[0] = v84;
      v40 = *(double *)(a1 + 2352);
      v41 = sub_102C7916C(a1: a3);
      v42 = sub_10252AEBC(a1: a1 + 48, a2: &v56, a3: &v84, a4: &v54, a5: v74, a6: v77, a7: 0, a8: v41, a9: v40);
      sub_10001022C(a1: &v55);
      sub_10001022C(a1: &v57);
      if ( v42 == 0 )
        goto LABEL_60;
    }
    v52 = v82;
    v53 = v83;
    if ( v83 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v83 + 8), 1u, memory_order_relaxed);
    v50 = v79;
    v51 = v80;
    if ( v80 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v80 + 8), 1u, memory_order_relaxed);
    v43 = sub_102AD0304(a1: &v52, a2: &v50, a3: v85, a4: a1 + 48);
    sub_10001022C(a1: &v51);
    sub_10001022C(a1: &v53);
    LODWORD(v25) = v43 == 1;
    if ( v43 == 2 )
      goto LABEL_60;
    goto LABEL_50;
  }
  sub_102C790F0(a1: &v75, a2: a3);
  sub_103690AD4(a1: v74, a2: v75, a3: v18);
  if ( (unsigned int)sub_103690C34(a1: v74, a2: 0) != 0 )
  {
    v19 = sub_102C79144(a1: a3);
    if ( (unsigned int)sub_10252C5DC(a1: a1 + 48) != 0 )
      goto LABEL_17;
    v72 = v82;
    v73 = v83;
    if ( v83 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v83 + 8), 1u, memory_order_relaxed);
    v70 = v79;
    v71 = v80;
    if ( v80 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v80 + 8), 1u, memory_order_relaxed);
    v65[0] = v84;
    v20 = *(double *)(a1 + 2352);
    v21 = sub_102C7916C(a1: a3);
    v22 = sub_10252AEBC(a1: a1 + 48, a2: &v72, a3: &v84, a4: &v70, a5: v65, a6: v77, a7: 0, a8: v21, a9: v20);
    sub_10001022C(a1: &v71);
    sub_10001022C(a1: &v73);
    if ( v22 != 0 )
    {
LABEL_17:
      v68 = v82;
      v69 = v83;
      if ( v83 != 0 )
        atomic_fetch_add_explicit((atomic_uint *volatile)(v83 + 8), 1u, memory_order_relaxed);
      v66 = v79;
      v67 = v80;
      if ( v80 != 0 )
        atomic_fetch_add_explicit((atomic_uint *volatile)(v80 + 8), 1u, memory_order_relaxed);
      v23 = sub_102AD0304(a1: &v68, a2: &v66, a3: v85, a4: a1 + 48);
      sub_10001022C(a1: &v67);
      v24 = sub_10001022C(a1: &v69);
      v25 = v23 == 1;
      if ( v23 == 2 )
        goto LABEL_57;
      sub_103686968(a1: v65, a2: v82, a3: v85, a4: 1, a5: v24);
      v46 = HIDWORD(v9);
      v47 = v9;
      v26 = v9 - v19;
      v27 = HIDWORD(v9) - HIDWORD(v19);
      v63 = 0;
      v64 = 0;
      v48 = HIDWORD(v9) - HIDWORD(v19);
      v49 = v9 - v19;
      while ( 1 )
      {
        v28 = sub_103686A98(a1: v65, a2: &v63);
        v29 = v28 == 0;
        if ( v28 == 0 )
          break;
        if ( (unsigned int)sub_103690D88(a1: v74, a2: (unsigned int)(v26 + v63), a3: (unsigned int)(v27 + HIDWORD(v63))) != 0 )
        {
          if ( *(_DWORD *)(a1 + 2360) == 0 )
          {
            v30 = v25;
            v31 = v64;
            v32 = HIDWORD(v64);
            v34 = v63;
            v33 = HIDWORD(v63);
            v35 = sub_103690E3C(a1: v81);
            v36 = sub_103690E64(a1: v81);
            sub_10208F418(a1: &v61);
            v37 = (unsigned int)(v31 - v34);
            v38 = (unsigned int)(v32 - v33);
            sub_10208FB2C(a1: v61, a2: v37, a3: v38, a4: v35, a5: v36);
            v25 = v30;
            if ( (unsigned int)sub_1020919D8(
                                 a1: v61,
                                 a2: 0,
                                 a3: 0,
                                 a4: v37,
                                 a5: v38,
                                 a6: v82,
                                 a7: (unsigned int)v63,
                                 a8: HIDWORD(v63)) != 0 )
            {
              v60[0] = 0;
              v60[1] = v37 | (v38 << 32);
              v58 = sub_10221AD0C(a1: 255, a2: 255, a3: 255);
              v59 = v39;
              if ( (unsigned int)sub_1036A5AC8(
                                   a1: v82,
                                   a2: (unsigned int)v63,
                                   a3: HIDWORD(v63),
                                   a4: v37,
                                   a5: v38,
                                   a6: v79,
                                   a7: (unsigned int)v63,
                                   a8: HIDWORD(v63),
                                   a9: 0) != 0 )
                sub_102C78758(a1: a3, a2: &v63, a3: v61, a4: v60, a5: 100, a6: 1, a7: &v58);
            }
            sub_10001022C(a1: &v62);
            v27 = v48;
            v26 = v49;
          }
        }
        else if ( (unsigned int)sub_103690D88(a1: v81, a2: (unsigned int)v63, a3: HIDWORD(v63)) != 0 )
        {
          if ( (unsigned int)sub_103690D88(a1: v78, a2: (unsigned int)v63, a3: HIDWORD(v63)) != 0 )
          {
            v61 = (unsigned int)(v64 - v63) | ((unsigned __int64)(unsigned int)(HIDWORD(v64) - HIDWORD(v63)) << 32);
            if ( (unsigned int)sub_1036AF56C(a1: v81, a2: v78, a3: &v61, a4: 0, a5: 0) == 0 )
              break;
          }
          else
          {
            sub_103690EE4(a1: v81, a2: (unsigned int)v63, a3: HIDWORD(v63));
          }
        }
      }
      v16 = v46;
      v9 = v47;
LABEL_59:
      sub_103690C1C(a1: v74);
      sub_10001022C(a1: &v76);
      if ( !v29 )
      {
LABEL_60:
        v44 = 0;
        goto LABEL_61;
      }
LABEL_50:
      if ( v85[0] < v85[2] && v85[1] < v85[3] )
      {
        sub_10221B278(a1: v85, a2: v9, a3: v16);
        sub_102C7921C(a1: a2, a2: v85);
      }
      if ( v25 )
        *(int32x2_t *)(a1 + 12) = vadd_s32(*(int32x2_t *)(a1 + 12), (int32x2_t)0x100000001LL);
      v44 = 1;
LABEL_61:
      sub_103690C1C(a1: v78);
      sub_10001022C(a1: &v80);
      sub_103690C1C(a1: v81);
      sub_10001022C(a1: &v83);
      if ( v44 != 0 )
        goto LABEL_62;
      return false;
    }
  }
  LODWORD(v25) = 0;
LABEL_57:
  v29 = false;
  goto LABEL_59;
}
