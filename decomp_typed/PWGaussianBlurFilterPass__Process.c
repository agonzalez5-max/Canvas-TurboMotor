// PWGaussianBlurFilterPass__Process @ 0x102acfb1c
void __fastcall PWGaussianBlurFilterPass__Process(PWGaussianBlurFilterPass *this)
{
  __int64 v1; // x1
  __int64 v2; // x2
  __int64 v3; // x20
  __int64 v5; // x8
  __int64 v6; // x9
  __int64 v7; // x22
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
  unsigned __int64 v45; // [xsp+8h] [xbp-588h]
  unsigned __int64 v46; // [xsp+10h] [xbp-580h]
  int v47; // [xsp+18h] [xbp-578h]
  int v48; // [xsp+1Ch] [xbp-574h]
  __int64 v49; // [xsp+20h] [xbp-570h] BYREF
  __int64 v50; // [xsp+28h] [xbp-568h] BYREF
  __int64 v51; // [xsp+30h] [xbp-560h] BYREF
  __int64 v52; // [xsp+38h] [xbp-558h] BYREF
  __int64 v53; // [xsp+40h] [xbp-550h] BYREF
  __int64 v54; // [xsp+48h] [xbp-548h] BYREF
  __int64 v55; // [xsp+50h] [xbp-540h] BYREF
  __int64 v56; // [xsp+58h] [xbp-538h] BYREF
  __int64 v57; // [xsp+60h] [xbp-530h] BYREF
  int v58; // [xsp+68h] [xbp-528h]
  _QWORD v59[2]; // [xsp+70h] [xbp-520h] BYREF
  unsigned __int64 v60; // [xsp+80h] [xbp-510h] BYREF
  __int64 v61; // [xsp+88h] [xbp-508h] BYREF
  __int64 v62; // [xsp+90h] [xbp-500h] BYREF
  __int64 v63; // [xsp+98h] [xbp-4F8h]
  _QWORD v64[7]; // [xsp+A0h] [xbp-4F0h] BYREF
  __int64 v65; // [xsp+D8h] [xbp-4B8h] BYREF
  __int64 v66; // [xsp+E0h] [xbp-4B0h] BYREF
  __int64 v67; // [xsp+E8h] [xbp-4A8h] BYREF
  __int64 v68; // [xsp+F0h] [xbp-4A0h] BYREF
  __int64 v69; // [xsp+F8h] [xbp-498h] BYREF
  __int64 v70; // [xsp+100h] [xbp-490h] BYREF
  __int64 v71; // [xsp+108h] [xbp-488h] BYREF
  __int64 v72; // [xsp+110h] [xbp-480h] BYREF
  _QWORD v73[39]; // [xsp+118h] [xbp-478h] BYREF
  __int64 v74; // [xsp+250h] [xbp-340h] BYREF
  __int64 v75; // [xsp+258h] [xbp-338h] BYREF
  _QWORD v76[2]; // [xsp+260h] [xbp-330h] BYREF
  _BYTE v77[312]; // [xsp+270h] [xbp-320h] BYREF
  __int64 v78; // [xsp+3A8h] [xbp-1E8h] BYREF
  __int64 v79; // [xsp+3B0h] [xbp-1E0h] BYREF
  _BYTE v80[312]; // [xsp+3B8h] [xbp-1D8h] BYREF
  __int64 v81; // [xsp+4F0h] [xbp-A0h] BYREF
  __int64 v82; // [xsp+4F8h] [xbp-98h] BYREF
  __int128 v83; // [xsp+500h] [xbp-90h] BYREF
  int v84[8]; // [xsp+510h] [xbp-80h] BYREF

  v3 = v1;
  if ( SHIDWORD(this->f08[0]) >= SLODWORD(this->f08[0]) )
  {
    sub_102C791F8();
    sub_102C79208(a1: v3, a2: HIDWORD(this->f08[0]));
    return;
  }
  v5 = LODWORD(this->f08[1]);
  v6 = this->f08[2];
  if ( (int)v5 < (int)((unsigned __int64)(this->f08[3] - v6) >> 4) )
  {
    v7 = v2;
    v8 = 0u;
    *(_OWORD *)v84 = 0u;
    if ( (v5 & 0x80000000) == 0 )
      v8 = *(_OWORD *)(v6 + 16 * v5);
    v83 = v8;
    v9 = sub_102C79158();
    sub_102C790CC(a1: &v81, a2: v7);
    sub_103690AD4(a1: v80, a2: v81, a3: v10);
    if ( (unsigned int)sub_103690C34(a1: v80, a2: 1) != 0 )
    {
      sub_102C790AC(a1: &v78, a2: v7);
      sub_103690AD4(a1: v77, a2: v78, a3: v11);
      if ( (unsigned int)sub_103690C34(a1: v77, a2: 0) != 0 )
      {
        v12 = sub_102C7917C(a1: v7);
        v76[0] = 0;
        v76[1] = v12 | (unsigned __int64)(sub_102C7918C(a1: v7) << 32);
        v13 = sub_102C79158();
        v14 = (unsigned __int64)sub_102C79158() >> 32;
        sub_10221B278(a1: v76, a2: (unsigned int)-v13, a3: (unsigned int)-v14);
        v73[0] = sub_10368A964(a1: v78);
        v73[1] = v15;
        sub_10221B560(a1: v76, a2: v73);
        v16 = HIDWORD(v9);
        v17 = *(double *)&this->f08[293];
        if ( v17 < 0.0 || fabs(v17) <= 0.00000001 )
        {
          *(_OWORD *)v84 = v83;
          LODWORD(v25) = 1;
          goto LABEL_50;
        }
        if ( (unsigned int)sub_102C79114(a1: v7) == 0 )
        {
          if ( (unsigned int)sub_10252C5DC(a1: &this->f08[5]) == 0 )
          {
            v55 = v81;
            v56 = v82;
            if ( v82 != 0 )
              atomic_fetch_add_explicit((atomic_uint *volatile)(v82 + 8), 1u, memory_order_relaxed);
            v53 = v78;
            v54 = v79;
            if ( v79 != 0 )
              atomic_fetch_add_explicit((atomic_uint *volatile)(v79 + 8), 1u, memory_order_relaxed);
            v73[0] = v83;
            v40 = *(double *)&this->f08[293];
            v41 = sub_102C7916C(a1: v7);
            v42 = sub_10252AEBC(
                    a1: &this->f08[5],
                    a2: &v55,
                    a3: &v83,
                    a4: &v53,
                    a5: v73,
                    a6: v76,
                    a7: 0,
                    a8: v41,
                    a9: v40);
            sub_10001022C(a1: &v54);
            sub_10001022C(a1: &v56);
            if ( v42 == 0 )
              goto LABEL_60;
          }
          v51 = v81;
          v52 = v82;
          if ( v82 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v82 + 8), 1u, memory_order_relaxed);
          v49 = v78;
          v50 = v79;
          if ( v79 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v79 + 8), 1u, memory_order_relaxed);
          v43 = sub_102AD0304(a1: &v51, a2: &v49, a3: v84, a4: &this->f08[5]);
          sub_10001022C(a1: &v50);
          sub_10001022C(a1: &v52);
          LODWORD(v25) = v43 == 1;
          if ( v43 == 2 )
            goto LABEL_60;
          goto LABEL_50;
        }
        sub_102C790F0(a1: &v74, a2: v7);
        sub_103690AD4(a1: v73, a2: v74, a3: v18);
        if ( (unsigned int)sub_103690C34(a1: v73, a2: 0) == 0 )
          goto LABEL_56;
        v19 = sub_102C79144(a1: v7);
        if ( (unsigned int)sub_10252C5DC(a1: &this->f08[5]) != 0 )
          goto LABEL_17;
        v71 = v81;
        v72 = v82;
        if ( v82 != 0 )
          atomic_fetch_add_explicit((atomic_uint *volatile)(v82 + 8), 1u, memory_order_relaxed);
        v69 = v78;
        v70 = v79;
        if ( v79 != 0 )
          atomic_fetch_add_explicit((atomic_uint *volatile)(v79 + 8), 1u, memory_order_relaxed);
        v64[0] = v83;
        v20 = *(double *)&this->f08[293];
        v21 = sub_102C7916C(a1: v7);
        v22 = sub_10252AEBC(a1: &this->f08[5], a2: &v71, a3: &v83, a4: &v69, a5: v64, a6: v76, a7: 0, a8: v21, a9: v20);
        sub_10001022C(a1: &v70);
        sub_10001022C(a1: &v72);
        if ( v22 != 0 )
        {
LABEL_17:
          v67 = v81;
          v68 = v82;
          if ( v82 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v82 + 8), 1u, memory_order_relaxed);
          v65 = v78;
          v66 = v79;
          if ( v79 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v79 + 8), 1u, memory_order_relaxed);
          v23 = sub_102AD0304(a1: &v67, a2: &v65, a3: v84, a4: &this->f08[5]);
          sub_10001022C(a1: &v66);
          v24 = sub_10001022C(a1: &v68);
          v25 = v23 == 1;
          if ( v23 != 2 )
          {
            sub_103686968(a1: v64, a2: v81, a3: v84, a4: 1, a5: v24);
            v45 = HIDWORD(v9);
            v46 = v9;
            v26 = v9 - v19;
            v27 = HIDWORD(v9) - HIDWORD(v19);
            v62 = 0;
            v63 = 0;
            v47 = HIDWORD(v9) - HIDWORD(v19);
            v48 = v9 - v19;
            while ( 1 )
            {
              v28 = sub_103686A98(a1: v64, a2: &v62);
              v29 = v28 == 0;
              if ( v28 == 0 )
                break;
              if ( (unsigned int)sub_103690D88(
                                   a1: v73,
                                   a2: (unsigned int)(v26 + v62),
                                   a3: (unsigned int)(v27 + HIDWORD(v62))) != 0 )
              {
                if ( *((_DWORD *)this + 590) == 0 )
                {
                  v30 = v25;
                  v31 = v63;
                  v32 = HIDWORD(v63);
                  v34 = v62;
                  v33 = HIDWORD(v62);
                  v35 = sub_103690E3C(a1: v80);
                  v36 = sub_103690E64(a1: v80);
                  sub_10208F418(a1: &v60);
                  v37 = (unsigned int)(v31 - v34);
                  v38 = (unsigned int)(v32 - v33);
                  sub_10208FB2C(a1: v60, a2: v37, a3: v38, a4: v35, a5: v36);
                  v25 = v30;
                  if ( (unsigned int)sub_1020919D8(
                                       a1: v60,
                                       a2: 0,
                                       a3: 0,
                                       a4: v37,
                                       a5: v38,
                                       a6: v81,
                                       a7: (unsigned int)v62,
                                       a8: HIDWORD(v62)) != 0 )
                  {
                    v59[0] = 0;
                    v59[1] = v37 | (v38 << 32);
                    v57 = sub_10221AD0C(a1: 255, a2: 255, a3: 255);
                    v58 = v39;
                    if ( (unsigned int)sub_1036A5AC8(
                                         a1: v81,
                                         a2: (unsigned int)v62,
                                         a3: HIDWORD(v62),
                                         a4: v37,
                                         a5: v38,
                                         a6: v78,
                                         a7: (unsigned int)v62,
                                         a8: HIDWORD(v62),
                                         a9: 0) != 0 )
                      sub_102C78758(a1: v7, a2: &v62, a3: v60, a4: v59, a5: 100, a6: 1, a7: &v57);
                  }
                  sub_10001022C(a1: &v61);
                  v27 = v47;
                  v26 = v48;
                }
              }
              else if ( (unsigned int)sub_103690D88(a1: v80, a2: (unsigned int)v62, a3: HIDWORD(v62)) != 0 )
              {
                if ( (unsigned int)sub_103690D88(a1: v77, a2: (unsigned int)v62, a3: HIDWORD(v62)) != 0 )
                {
                  v60 = (unsigned int)(v63 - v62)
                      | ((unsigned __int64)(unsigned int)(HIDWORD(v63) - HIDWORD(v62)) << 32);
                  if ( (unsigned int)sub_1036AF56C(a1: v80, a2: v77, a3: &v60, a4: 0, a5: 0) == 0 )
                    break;
                }
                else
                {
                  sub_103690EE4(a1: v80, a2: (unsigned int)v62, a3: HIDWORD(v62));
                }
              }
            }
            v16 = v45;
            v9 = v46;
LABEL_59:
            sub_103690C1C(a1: v73);
            sub_10001022C(a1: &v75);
            if ( !v29 )
            {
LABEL_60:
              v44 = 0;
              goto LABEL_61;
            }
LABEL_50:
            if ( v84[0] < v84[2] && v84[1] < v84[3] )
            {
              sub_10221B278(a1: v84, a2: v9, a3: v16);
              sub_102C7921C(a1: v3, a2: v84);
            }
            if ( v25 )
              *(int32x2_t *)((char *)this->f08 + 4) = vadd_s32(
                                                        *(int32x2_t *)((char *)this->f08 + 4),
                                                        (int32x2_t)0x100000001LL);
            v44 = 1;
LABEL_61:
            sub_103690C1C(a1: v77);
            sub_10001022C(a1: &v79);
            sub_103690C1C(a1: v80);
            sub_10001022C(a1: &v82);
            if ( v44 == 0 )
              return;
            goto LABEL_62;
          }
        }
        else
        {
LABEL_56:
          LODWORD(v25) = 0;
        }
        v29 = false;
        goto LABEL_59;
      }
      sub_103690C1C(a1: v77);
      sub_10001022C(a1: &v79);
    }
    sub_103690C1C(a1: v80);
    sub_10001022C(a1: &v82);
    return;
  }
LABEL_62:
  sub_102C791F8();
  sub_102C79208(a1: v3, a2: HIDWORD(this->f08[0]));
}
