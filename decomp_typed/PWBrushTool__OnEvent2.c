// PWBrushTool__OnEvent2 @ 0x10288d650
__int64 __fastcall PWBrushTool__OnEvent2(PWBrushTool *this, void *a2)
{
  __int64 v2; // x9
  __int64 v3; // x8
  PWBrushTool *v6; // x19
  int v7; // w23
  __int64 v8; // x8
  __int64 v9; // x9
  int v10; // w21
  __int64 v11; // x8
  __int64 v12; // x0
  double v13; // d8
  __int64 v14; // x8
  __int64 v15; // x8
  int v16; // w0
  __n128 v17; // q0
  __int64 v18; // x8
  __n128 v19; // q0
  __int64 v20; // x8
  double v21; // d8
  __n128 v22; // q0
  __int64 v23; // x0
  _QWORD **v24; // x25
  unsigned __int64 v25; // x8
  __int64 v26; // x21
  double v27; // d8
  double v32; // d10
  __int64 v33; // x22
  __int64 *v34; // x8
  __int64 v35; // x0
  __int64 v36; // x8
  int v37; // w8
  __int64 v38; // x0
  int v39; // w23
  __int64 v40; // x24
  _QWORD **v41; // x28
  __int64 v42; // x0
  __int64 v43; // d0
  int64x2_t v44; // off
  __n128 v45; // q0
  __int64 v46; // x25
  __n128 v47; // q0
  __int64 v48; // x0
  int v49; // w8
  __int64 v50; // x2
  __int64 v51; // x3
  __int64 v52; // x4
  __int64 v53; // x5
  __int64 v54; // x9
  __int64 v55; // x0
  __int64 v56; // x23
  __n128 v57; // q0
  __int64 v58; // x0
  __int64 v59; // x2
  __int64 v60; // x3
  __int64 v61; // x4
  int v62; // w8
  __int64 v63; // x5
  __int64 v64; // x9
  double *v65; // x8
  float64_t v66; // x0
  float64_t v67; // x8
  float64_t v68; // x1
  __int64 v69; // x8
  float64_t v70; // x1
  __int64 v71; // x8
  __int64 v72; // x0
  __int64 v73; // x22
  __n128 v74; // q0
  __int64 v75; // x8
  int v76; // w22
  __n128 v77; // q0
  __int64 v78; // x0
  float64_t v79; // x1
  __n128 v81; // q0
  __int64 v82; // x0
  __int64 v83; // x2
  __int64 v84; // x3
  __int64 v85; // x4
  int v86; // w8
  __int64 v87; // x5
  __int64 v88; // x9
  __int64 v89; // x0
  int v90; // w24
  int v91; // w25
  int v92; // w23
  __int64 v93; // x1
  __n128 v94; // q0
  double *v95; // x8
  float64_t v96; // x0
  float64_t v97; // x8
  _QWORD *v98; // x0
  int v99; // w24
  int v100; // w8
  __int64 v101; // x0
  __int64 v102; // x25
  __int64 v103; // x23
  double v104; // d0
  double v105; // d0
  double v106; // d1
  __int64 v107; // x0
  __int64 v108; // x23
  double v109; // d13
  double v110; // d14
  __int64 v111; // x8
  __int64 v112; // x25
  __int64 v113; // x23
  __int64 v114; // x24
  double v115; // d15
  double v116; // d11
  double v117; // d12
  double v118; // d9
  float64_t v119; // d1
  double v120; // d10
  __int64 v121; // x0
  __int64 v122; // x8
  __int128 v123; // q3
  double v124; // d2
  __int64 v125; // x23
  float64_t v126; // x1
  __int64 v127; // x8
  __int64 v128; // x8
  __n128 v129; // q0
  __int64 v130; // x8
  float64x2_t v132; // [xsp+10h] [xbp-430h]
  float64x2_t v133; // [xsp+20h] [xbp-420h]
  __int64 v134; // [xsp+38h] [xbp-408h]
  float64x2_t v135; // [xsp+40h] [xbp-400h]
  __int64 v136; // [xsp+50h] [xbp-3F0h]
  int v137; // [xsp+5Ch] [xbp-3E4h]
  int v138; // [xsp+60h] [xbp-3E0h]
  __int128 v139; // [xsp+60h] [xbp-3E0h]
  __int64 v140; // [xsp+70h] [xbp-3D0h]
  __int64 v141; // [xsp+80h] [xbp-3C0h] BYREF
  __int64 v142; // [xsp+88h] [xbp-3B8h] BYREF
  __int64 v143; // [xsp+90h] [xbp-3B0h] BYREF
  __int64 v144; // [xsp+98h] [xbp-3A8h] BYREF
  __int64 v145; // [xsp+A0h] [xbp-3A0h] BYREF
  __int64 v146; // [xsp+A8h] [xbp-398h] BYREF
  __int64 v147; // [xsp+B0h] [xbp-390h] BYREF
  __int64 v148; // [xsp+B8h] [xbp-388h] BYREF
  __int64 v149; // [xsp+C0h] [xbp-380h] BYREF
  __int64 v150; // [xsp+C8h] [xbp-378h] BYREF
  float64x2_t v151; // [xsp+D0h] [xbp-370h] BYREF
  float64x2_t v152; // [xsp+E0h] [xbp-360h]
  __int128 v153; // [xsp+F0h] [xbp-350h]
  __int128 v154; // [xsp+100h] [xbp-340h]
  __int128 v155; // [xsp+110h] [xbp-330h]
  __int64 v156; // [xsp+120h] [xbp-320h]
  float64x2_t v157; // [xsp+130h] [xbp-310h] BYREF
  float64x2_t v158; // [xsp+140h] [xbp-300h] BYREF
  float64x2_t v159; // [xsp+150h] [xbp-2F0h] BYREF
  float64x2_t v160; // [xsp+160h] [xbp-2E0h]
  __int128 v161; // [xsp+170h] [xbp-2D0h]
  __int128 v162; // [xsp+180h] [xbp-2C0h]
  __int128 v163; // [xsp+190h] [xbp-2B0h]
  __int64 v164; // [xsp+1A0h] [xbp-2A0h]
  _QWORD v165[2]; // [xsp+1B0h] [xbp-290h] BYREF
  _QWORD v166[2]; // [xsp+1C0h] [xbp-280h] BYREF
  __int64 v167; // [xsp+1D0h] [xbp-270h] BYREF
  __int64 v168; // [xsp+1D8h] [xbp-268h] BYREF
  float64x2_t v169; // [xsp+1E0h] [xbp-260h] BYREF
  __int64 v170; // [xsp+1F0h] [xbp-250h] BYREF
  __int64 v171; // [xsp+1F8h] [xbp-248h] BYREF
  float64x2_t v172; // [xsp+200h] [xbp-240h] BYREF
  float64x2_t v173; // [xsp+210h] [xbp-230h]
  __int128 v174; // [xsp+220h] [xbp-220h]
  __int128 v175; // [xsp+230h] [xbp-210h]
  __int128 v176; // [xsp+240h] [xbp-200h]
  __int128 v177; // [xsp+250h] [xbp-1F0h]
  __int64 v178; // [xsp+260h] [xbp-1E0h]
  __int64 v179; // [xsp+268h] [xbp-1D8h] BYREF
  __int64 v180; // [xsp+270h] [xbp-1D0h] BYREF
  __int64 v181; // [xsp+278h] [xbp-1C8h]
  __int64 v182; // [xsp+280h] [xbp-1C0h] BYREF
  __int64 v183; // [xsp+288h] [xbp-1B8h] BYREF
  __int64 v184; // [xsp+290h] [xbp-1B0h]
  float64x2_t v185; // [xsp+298h] [xbp-1A8h] BYREF
  __n128 v186; // [xsp+2A8h] [xbp-198h] BYREF
  __int64 v187; // [xsp+2B8h] [xbp-188h] BYREF
  __int64 v188; // [xsp+2C0h] [xbp-180h] BYREF
  double v189; // [xsp+2C8h] [xbp-178h] BYREF
  double v190; // [xsp+2D0h] [xbp-170h]
  double v191; // [xsp+2E8h] [xbp-158h]
  int v192; // [xsp+318h] [xbp-128h]
  __int64 v193; // [xsp+320h] [xbp-120h] BYREF
  __int64 v194; // [xsp+328h] [xbp-118h] BYREF
  __int64 v195; // [xsp+330h] [xbp-110h] BYREF
  __int64 v196; // [xsp+338h] [xbp-108h] BYREF
  __int64 v197; // [xsp+340h] [xbp-100h] BYREF
  __int64 v198; // [xsp+348h] [xbp-F8h] BYREF
  __int64 v199; // [xsp+350h] [xbp-F0h] BYREF
  __int64 v200; // [xsp+358h] [xbp-E8h] BYREF
  __int64 v201; // [xsp+360h] [xbp-E0h] BYREF
  __int64 v202; // [xsp+368h] [xbp-D8h] BYREF
  __int64 v203; // [xsp+370h] [xbp-D0h] BYREF
  __int64 v204; // [xsp+378h] [xbp-C8h] BYREF
  __int64 v205; // [xsp+380h] [xbp-C0h] BYREF
  __int64 v206; // [xsp+388h] [xbp-B8h] BYREF
  float64x2_t v207; // [xsp+390h] [xbp-B0h] BYREF

  v2 = *((_QWORD *)a2 + 2);
  v3 = *(_QWORD *)a2;
  if ( v2 == 0 || v3 == 0 )
    return (__int64)this;
  v6 = this;
  if ( *((_DWORD *)a2 + 48) != 0 && LODWORD(this->f160[8]) == 0 )
    return (__int64)this;
  v207 = *((float64x2_t *)a2 + 8);
  v7 = HIDWORD(this->f08[42]);
  if ( v7 != 0 )
  {
    v8 = *((_QWORD *)a2 + 3);
    v205 = v2;
    v206 = v8;
    if ( v8 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v8 + 8), 1u, memory_order_relaxed);
    sub_102996B08(a1: &v205);
    sub_10001022C(a1: &v206);
    HIDWORD(v6->f08[42]) = 0;
    v3 = *(_QWORD *)a2;
  }
  v9 = *((_QWORD *)a2 + 1);
  v203 = v3;
  v204 = v9;
  if ( v9 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v9 + 8), 1u, memory_order_relaxed);
  v10 = sub_102C7042C(a1: &v6->f160[33], a2: &v203);
  sub_10001022C(a1: &v204);
  if ( v10 != 0 )
  {
    if ( (unsigned int)sub_102C70788(a1: &v6->f160[33]) != 0 )
    {
      v11 = *((_QWORD *)a2 + 3);
      v201 = *((_QWORD *)a2 + 2);
      v202 = v11;
      if ( v11 != 0 )
        atomic_fetch_add_explicit((atomic_uint *volatile)(v11 + 8), 1u, memory_order_relaxed);
      sub_102996BD0(a1: &v201);
      sub_10001022C(a1: &v202);
      if ( (unsigned int)sub_102C706F0(a1: &v6->f160[33]) != 0 )
        return sub_10288E794(a1: v6, a2);
      else
        return sub_10288EFC4(a1: v6, a2);
    }
    if ( *((_DWORD *)a2 + 48) == 0 )
    {
      v12 = v6->f160[41];
      if ( v12 != 0 )
      {
        if ( *((_DWORD *)a2 + 49) != 0 )
        {
          sub_1028F2594();
          v12 = v6->f160[41];
        }
        v13 = sub_1028F2354(a1: v12, a2: *((_QWORD *)a2 + 26), a3: *((double *)a2 + 16), a4: *((double *)a2 + 17));
        if ( v13 >= *(double *)&v6->f160[9] )
        {
          v14 = *((_QWORD *)a2 + 3);
          v199 = *((_QWORD *)a2 + 2);
          v200 = v14;
          if ( v14 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v14 + 8), 1u, memory_order_relaxed);
          sub_102996BD0(a1: &v199);
          sub_10001022C(a1: &v200);
          if ( v13 <= 0.9 )
          {
            sub_103120E98(a1: &v172);
            v15 = *((_QWORD *)a2 + 1);
            v197 = *(_QWORD *)a2;
            v198 = v15;
            if ( v15 != 0 )
              atomic_fetch_add_explicit((atomic_uint *volatile)(v15 + 8), 1u, memory_order_relaxed);
            v16 = sub_102C70550(a1: &v6->f160[33], a2: &v197);
            sub_103120F00(a1: &v172, a2: v16);
            v17 = sub_10001022C(a1: &v198);
            v18 = *((_QWORD *)a2 + 3);
            v195 = *((_QWORD *)a2 + 2);
            v196 = v18;
            if ( v18 != 0 )
              atomic_fetch_add_explicit((atomic_uint *volatile)(v18 + 8), 1u, memory_order_relaxed);
            sub_102996B38(a1: &v195, a2: &v172, a3: v17);
            v19 = sub_10001022C(a1: &v196);
            nullsub_3405(a1: &v172, a2: v19);
          }
        }
        *(_OWORD *)&v6->f160[12] = *((_OWORD *)a2 + 8);
      }
    }
  }
  v20 = *((_QWORD *)a2 + 3);
  v193 = *((_QWORD *)a2 + 2);
  v194 = v20;
  if ( v20 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v20 + 8), 1u, memory_order_relaxed);
  v137 = v7;
  v21 = sub_1029926D4(a1: &v193);
  v22 = sub_10001022C(a1: &v194);
  v23 = v6->f08[14];
  if ( v23 == 0
    || *((_DWORD *)a2 + 48) != 0
    || (*(unsigned int (__fastcall **)(__int64, void *, _QWORD, __n128))(*(_QWORD *)v23 + 24LL))(
         a1: v23,
         a2,
         a3: 0,
         a4: v22) != 0 )
  {
    v24 = (_QWORD **)&unk_104D6E000;
    v25 = *(_QWORD *)(qword_104D6E0F0 + 8) - *(_QWORD *)qword_104D6E0F0;
    if ( (int)(v25 >> 4) >= 1 )
    {
      v26 = 0;
      v27 = v21 * 0.01;
      v140 = (v25 >> 4) & 0x7FFFFFFF;
      __asm { FMOV V1.2D, #0.5 }
      v32 = 0.5;
      v22 = (__n128)vdupq_n_s64(0x3FE570A3D70A3D71uLL);
      v132 = (float64x2_t)v22;
      v133 = _Q1;
      while ( 1 )
      {
        v33 = *(_QWORD *)(*v24[30] + 16 * v26);
        v186 = 0u;
        v185 = 0u;
        v184 = 0;
        v183 = 0;
        v34 = (__int64 *)(*(_QWORD *)qword_104D6E100 + 16 * v26);
        v35 = *v34;
        v181 = *v34;
        v36 = v34[1];
        v182 = v36;
        if ( v36 != 0 )
          atomic_fetch_add_explicit((atomic_uint *volatile)(v36 + 8), 1u, memory_order_relaxed);
        v37 = *((_DWORD *)a2 + 48);
        if ( *((_DWORD *)a2 + 49) != 0 && v37 == 0 )
        {
          if ( v35 != 0 )
          {
            sub_1028F2594();
            v37 = *((_DWORD *)a2 + 48);
          }
          else
          {
            v37 = 0;
          }
        }
        v38 = v6->f08[14];
        if ( v38 != 0 && v37 == 0 )
        {
          v39 = sub_102CE8638(a1: v38);
          v40 = sub_102CE8A5C(a1: v6->f08[14]);
          v41 = v24;
          v159.f64[0] = 0.0;
          v151.f64[0] = 0.0;
          if ( v39 != 30 && (unsigned int)sub_102CE8A98(a1: v6->f08[14], a2: &v172) != 0 )
          {
            if ( v26 == 0 )
              v207 = v172;
            v42 = v6->f08[16];
            if ( v42 != 0 )
              sub_102CF95D8(a1: v42, a2: &v172, a3: v26);
            v43 = v6->f08[36];
            v44.i64[0] = (int)v43;
            v44.i64[1] = SHIDWORD(v43);
            v45 = (__n128)vaddq_f64(v172, vcvtq_f64_s64(v44));
            sub_1028F253C(
              a1: v181,
              a2: *((_QWORD *)&v174 + 1),
              a3: v40,
              a4: &v159,
              a5: &v151,
              a6: v45,
              a7: v45.n128_f64[1]);
          }
          if ( (int)v40 >= 1 )
          {
            v46 = 0;
            do
            {
              sub_102CE8A78(a1: &v172, a2: v6->f08[14], a3: v46);
              v48 = v6->f08[16];
              if ( v48 != 0 )
                sub_102CF95D8(a1: v48, a2: &v172, a3: v26);
              v49 = HIDWORD(v6->f160[6]);
              v47.n128_u64[0] = *(_QWORD *)&v173.f64[0];
              v50 = HIDWORD(v173.f64[1]);
              v51 = LODWORD(v173.f64[1]);
              v52 = (unsigned int)v174;
              v53 = *((unsigned int *)a2 + 48);
              v54 = *((_QWORD *)a2 + 3);
              v179 = *((_QWORD *)a2 + 2);
              v180 = v54;
              if ( v54 != 0 )
                atomic_fetch_add_explicit((atomic_uint *volatile)(v54 + 8), 1u, memory_order_relaxed);
              sub_10288CAE0(
                a1: v6,
                a2: &v172,
                a3: v50,
                a4: v51,
                a5: v52,
                a6: v53,
                a7: &v179,
                a8: &v189,
                a9: v47,
                a10: (double)(unsigned int)v46 / (double)(unsigned int)v40 + (double)v49);
              sub_10001022C(a1: &v180);
              if ( DWORD1(v174) != 0 )
                v192 |= 0x10u;
              if ( v39 == 30 )
              {
                v191 = sub_1028F2354(a1: v181, a2: *((_QWORD *)&v174 + 1), a3: v189, a4: v190);
              }
              else
              {
                v191 = v159.f64[0];
                v159.f64[0] = v159.f64[0] + v151.f64[0];
              }
              sub_1028EC2EC(a1: v33, a2: &v189, a3: &v186, a4: v27);
              v46 = (unsigned int)(v46 + 1);
            }
            while ( (_DWORD)v40 != (_DWORD)v46 );
          }
          v24 = v41;
          goto LABEL_70;
        }
        if ( v38 == 0 )
          break;
LABEL_70:
        if ( *((_DWORD *)a2 + 48) == 0 )
          (*((void (__fastcall **)(PWBrushTool *, void *, __int64, __int64))v6->vptr + 64))(a1: v6, a2, a3: 1, a4: 1);
        if ( SLODWORD(v185.f64[0]) < SLODWORD(v185.f64[1]) && SHIDWORD(v185.f64[0]) < SHIDWORD(v185.f64[1]) )
        {
          v172 = v185;
          sub_10221B278(
            a1: &v172,
            a2: (unsigned int)(LODWORD(v6->f08[35]) - LODWORD(v6->f08[36])),
            a3: (unsigned int)(HIDWORD(v6->f08[35]) - HIDWORD(v6->f08[36])));
          v55 = v6->f08[31];
          if ( LODWORD(v6->f08[37]) != 0 )
            sub_1036A517C(a1: v55, a2: &v172);
          else
            sub_1036A5AC8(
              a1: v55,
              a2: LODWORD(v172.f64[0]),
              a3: HIDWORD(v172.f64[0]),
              a4: (unsigned int)(LODWORD(v172.f64[1]) - LODWORD(v172.f64[0])),
              a5: (unsigned int)(HIDWORD(v172.f64[1]) - HIDWORD(v172.f64[0])),
              a6: v6->f08[33],
              a7: LODWORD(v172.f64[0]),
              a8: HIDWORD(v172.f64[0]),
              a9: 0);
          *(_QWORD *)&v172.f64[0] = sub_10288CC9C(a1: v6, a2: &v172);
          v172.f64[1] = v68;
          v69 = *((_QWORD *)a2 + 3);
          v149 = *((_QWORD *)a2 + 2);
          v150 = v69;
          if ( v69 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v69 + 8), 1u, memory_order_relaxed);
          sub_1029A0024(a1: &v149, a2: &v172);
          v22 = sub_10001022C(a1: &v150);
        }
        if ( v186.n128_i32[0] < v186.n128_i32[2] && v186.n128_i32[1] < v186.n128_i32[3] )
          sub_1028EC568(a1: v33, a2: &v186, a3: v22);
        v172 = (float64x2_t)v186;
        if ( (int)v183 < (int)v184 && SHIDWORD(v183) < SHIDWORD(v184) )
        {
          sub_1028EC568(a1: *(_QWORD *)(*(_QWORD *)qword_104D6E0F8 + 16 * v26), a2: &v183, a3: v186);
          sub_10221B388(a1: &v172, a2: &v183);
        }
        if ( SLODWORD(v172.f64[0]) < SLODWORD(v172.f64[1]) && SHIDWORD(v172.f64[0]) < SHIDWORD(v172.f64[1]) )
        {
          *(_QWORD *)&v172.f64[0] = sub_10288CC9C(a1: v6, a2: &v172);
          v172.f64[1] = v70;
          sub_10221B278(a1: &v172, a2: (unsigned int)-LODWORD(v6->f08[35]), a3: (unsigned int)-HIDWORD(v6->f08[35]));
          v71 = *((_QWORD *)a2 + 3);
          v147 = *((_QWORD *)a2 + 2);
          v148 = v71;
          if ( v71 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v71 + 8), 1u, memory_order_relaxed);
          sub_1029A0024(a1: &v147, a2: &v172);
          sub_10001022C(a1: &v148);
          v73 = sub_10310F3E8(a1: v72);
          if ( v73 - v6->f08[41] >= 101 )
          {
            if ( v6->f160[47] != 0 )
              sub_1028A580C(a1: v74);
            sub_1021C13FC(a1: *((_QWORD *)a2 + 2));
            v6->f08[41] = v73;
          }
        }
        v75 = *((_QWORD *)a2 + 1);
        v145 = *(_QWORD *)a2;
        v146 = v75;
        if ( v75 != 0 )
          atomic_fetch_add_explicit((atomic_uint *volatile)(v75 + 8), 1u, memory_order_relaxed);
        if ( (unsigned int)sub_102C7042C(a1: &v6->f160[33], a2: &v145) != 0 )
        {
          v76 = *((_DWORD *)a2 + 48);
          v77 = sub_10001022C(a1: &v146);
          if ( v76 == 0 )
          {
            sub_10288F8CC(a1: v6->f160[52] + 24 * v26, a2: &v189, a3: v77);
            *(_OWORD *)&v6->f160[58] = *((_OWORD *)a2 + 8);
          }
        }
        else
        {
          sub_10001022C(a1: &v146);
        }
        v22 = sub_10001022C(a1: &v182);
        if ( ++v26 == v140 )
          goto LABEL_176;
      }
      if ( v37 != 0 )
      {
        v178 = 0;
        v176 = 0u;
        v177 = 0u;
        v174 = 0u;
        v175 = 0u;
        v172 = 0u;
        v173 = 0u;
        sub_102E1B2A0(a1: *(_QWORD *)a2, a2: &v172);
        if ( LODWORD(v6->f160[8]) != 0
          && HIDWORD(v173.f64[1]) != 2
          && qword_104D6E0F8 != 0
          && v26 < (int)((*(_QWORD *)(qword_104D6E0F8 + 8) - *(_QWORD *)qword_104D6E0F8) >> 4) )
        {
          v56 = *(_QWORD *)(*(_QWORD *)qword_104D6E0F8 + 16 * v26);
          if ( v56 != 0 )
          {
            v57.n128_u64[1] = *(_QWORD *)&v207.f64[1];
            v159 = v207;
            v58 = v6->f08[16];
            if ( v58 != 0 )
              sub_102CF95D8(a1: v58, a2: &v159, a3: v26);
            v57.n128_u64[0] = *((_QWORD *)a2 + 20);
            v60 = *((unsigned int *)a2 + 42);
            v59 = *((unsigned int *)a2 + 43);
            v61 = *((unsigned int *)a2 + 44);
            v62 = HIDWORD(v6->f160[6]);
            v63 = *((unsigned int *)a2 + 48);
            v64 = *((_QWORD *)a2 + 3);
            v170 = *((_QWORD *)a2 + 2);
            v171 = v64;
            if ( v64 != 0 )
              atomic_fetch_add_explicit((atomic_uint *volatile)(v64 + 8), 1u, memory_order_relaxed);
            sub_10288CAE0(
              a1: v6,
              a2: &v159,
              a3: v59,
              a4: v60,
              a5: v61,
              a6: v63,
              a7: &v170,
              a8: &v189,
              a9: v57,
              a10: (double)v62);
            sub_10001022C(a1: &v171);
            if ( qword_104D6E108 != 0
              && v26 < (int)((*(_QWORD *)(qword_104D6E108 + 8) - *(_QWORD *)qword_104D6E108) >> 4) )
            {
              v65 = (double *)(*(_QWORD *)qword_104D6E108 + 16 * v26);
              v66 = *v65;
              v151.f64[0] = *v65;
              v67 = v65[1];
              v151.f64[1] = v67;
              if ( v67 != 0.0 )
                atomic_fetch_add_explicit((atomic_uint *volatile)(*(_QWORD *)&v67 + 8LL), 1u, memory_order_relaxed);
              if ( v66 != 0.0 )
                v191 = sub_1028F2354(a1: *(_QWORD *)&v66, a2: *((_QWORD *)a2 + 26), a3: v189, a4: v190);
              sub_10001022C(a1: &v151.f64[1]);
            }
            sub_1028EC2EC(a1: v56, a2: &v189, a3: &v183, a4: v27);
          }
        }
        goto LABEL_70;
      }
      if ( LODWORD(v6->f160[8]) != 0
        && qword_104D6E0F8 != 0
        && v26 < (int)((*(_QWORD *)(qword_104D6E0F8 + 8) - *(_QWORD *)qword_104D6E0F8) >> 4) )
      {
        v78 = *(_QWORD *)(*(_QWORD *)qword_104D6E0F8 + 16 * v26);
        if ( v78 != 0 )
        {
          *(_QWORD *)&v172.f64[0] = sub_1028ECA60(a1: v78);
          v172.f64[1] = v79;
          if ( SLODWORD(v172.f64[0]) < SLODWORD(v79) && SHIDWORD(v172.f64[0]) < SHIDWORD(v79) )
          {
            sub_10221B388(a1: &v185, a2: &v172);
            sub_10221B2AC(a1: &v172, a2: 1, a3: 1);
            sub_10221B278(
              a1: &v172,
              a2: (unsigned int)(LODWORD(v6->f08[35]) - LODWORD(v6->f08[36])),
              a3: (unsigned int)(HIDWORD(v6->f08[35]) - HIDWORD(v6->f08[36])));
            sub_10221B388(a1: &v183, a2: &v172);
            sub_10221B388(a1: &v186, a2: &v172);
          }
        }
      }
      v81.n128_u64[1] = *(_QWORD *)&v207.f64[1];
      v169 = v207;
      v82 = v6->f08[16];
      if ( v82 != 0 )
        sub_102CF95D8(a1: v82, a2: &v169, a3: v26);
      v81.n128_u64[0] = *((_QWORD *)a2 + 20);
      v84 = *((unsigned int *)a2 + 42);
      v83 = *((unsigned int *)a2 + 43);
      v85 = *((unsigned int *)a2 + 44);
      v86 = HIDWORD(v6->f160[6]);
      v87 = *((unsigned int *)a2 + 48);
      v88 = *((_QWORD *)a2 + 3);
      v167 = *((_QWORD *)a2 + 2);
      v168 = v88;
      if ( v88 != 0 )
        atomic_fetch_add_explicit((atomic_uint *volatile)(v88 + 8), 1u, memory_order_relaxed);
      sub_10288CAE0(
        a1: v6,
        a2: &v169,
        a3: v83,
        a4: v84,
        a5: v85,
        a6: v87,
        a7: &v167,
        a8: &v189,
        a9: v81,
        a10: (double)v86);
      sub_10001022C(a1: &v168);
      v191 = sub_1028F2354(a1: v181, a2: *((_QWORD *)a2 + 26), a3: v189, a4: v190);
      sub_1028EC2EC(a1: v33, a2: &v189, a3: &v186, a4: v27);
      if ( LODWORD(v6->f160[8]) == 0 )
        goto LABEL_70;
      if ( qword_104D6E0F8 == 0 )
        goto LABEL_70;
      if ( v26 >= (int)((*(_QWORD *)(qword_104D6E0F8 + 8) - *(_QWORD *)qword_104D6E0F8) >> 4) )
        goto LABEL_70;
      v89 = *(_QWORD *)(*(_QWORD *)qword_104D6E0F8 + 16 * v26);
      if ( v89 == 0 )
        goto LABEL_70;
      v138 = v6->f08[36];
      v90 = v6->f08[35];
      v91 = HIDWORD(v6->f08[36]);
      v92 = HIDWORD(v6->f08[35]);
      v134 = *(_QWORD *)(*(_QWORD *)qword_104D6E0F8 + 16 * v26);
      v166[0] = sub_1028ECA60(a1: v89);
      v166[1] = v93;
      sub_10221B278(a1: v166, a2: (unsigned int)(v90 - v138), a3: (unsigned int)(v92 - v91));
      sub_1028EC768(a1: v134, a2: v166);
      if ( qword_104D6E108 != 0 && v26 < (int)((*(_QWORD *)(qword_104D6E108 + 8) - *(_QWORD *)qword_104D6E108) >> 4) )
      {
        v95 = (double *)(*(_QWORD *)qword_104D6E108 + 16 * v26);
        v96 = *v95;
        v172.f64[0] = *v95;
        v97 = v95[1];
        v172.f64[1] = v97;
        if ( v97 != 0.0 )
          atomic_fetch_add_explicit((atomic_uint *volatile)(*(_QWORD *)&v97 + 8LL), 1u, memory_order_relaxed);
        if ( v96 != 0.0 )
          sub_1028F25A8(a1: *(_QWORD *)&v96, a2: v181);
        v94 = sub_10001022C(a1: &v172.f64[1]);
      }
      sub_1028ED510(a1: v134, a2: v33, a3: v94);
      v165[0] = 0;
      v165[1] = 0;
      sub_1028ED4EC(a1: &v172, a2: v33);
      v98 = sub_1028ED4C0(a1: &v159, a2: v33);
      v172 = vmulq_f64(vaddq_f64(v172, v159), v133);
      v173 = vmulq_f64(vaddq_f64(v173, v160), v133);
      *(double *)&v174 = (*(double *)&v174 + *(double *)&v161) * v32;
      *((_QWORD *)&v174 + 1) = sub_102217CA4(a1: v98, a2: *((double *)&v174 + 1), a3: *((double *)&v161 + 1), a4: 0.5);
      DWORD1(v177) = 1;
      sub_1028EC2EC(a1: v134, a2: &v172, a3: v165, a4: v27);
      HIDWORD(v164) = 1;
      sub_1028EC2EC(a1: v134, a2: &v159, a3: v165, a4: v27);
      v99 = sub_102E25794(a1: *(_QWORD *)a2);
      v100 = *((_DWORD *)a2 + 46);
      if ( (unsigned int)(v100 - 2) >= 2 )
      {
        if ( v100 == 4 && sub_1020D9264() != 0 )
        {
          v104 = sub_102136524() * v32;
          if ( v99 >= (int)(v104 + dbl_1042E2100[v104 < 0.0]) )
            LODWORD(v102) = (int)(v104 + dbl_1042E2100[v104 < 0.0]);
          else
            LODWORD(v102) = v99;
LABEL_157:
          if ( (int)v102 >= 1 )
          {
            v105 = sub_102E2579C(a1: *(_QWORD *)a2, a2: 0);
            v158.f64[0] = v105;
            v158.f64[1] = v106;
            v107 = v6->f08[16];
            if ( v107 != 0 )
            {
              sub_102CF95D8(a1: v107, a2: &v158, a3: v26);
              v106 = v158.f64[1];
              v105 = v158.f64[0];
            }
            v108 = (unsigned int)v102;
            v109 = (double)SLODWORD(v6->f08[36]);
            v110 = (double)SHIDWORD(v6->f08[36]);
            v158.f64[0] = v105 + v109;
            v158.f64[1] = v106 + v110;
            std::vector<AVE_MultiPass::_S_AVE_MPCluster>::resize(a1: &v6->f08[22], a2: (unsigned int)v102);
            std::vector<llbuild::core::KeyID>::resize(
              this: (std::vector<llbuild::core::KeyID> *)&v6->f08[25],
              a2: (unsigned int)v102);
            v111 = (unsigned int)v102;
            v112 = 0;
            v113 = 16 * v108;
            v136 = v111;
            v114 = 8 * v111 - 8;
            v115 = 0.0;
            v116 = 0.0;
            v117 = 0.0;
            do
            {
              v118 = sub_102E2579C(a1: *(_QWORD *)a2, a2: v112);
              v120 = v119;
              v151.f64[0] = v118;
              v151.f64[1] = v119;
              v121 = v6->f08[16];
              if ( v121 != 0 )
              {
                sub_102CF95D8(a1: v121, a2: &v151, a3: v26);
                v120 = v151.f64[1];
                v118 = v151.f64[0];
              }
              v116 = v116 + v120;
              v117 = v117 + v118;
              v115 = v115 + sub_102E257EC(a1: *(_QWORD *)a2, a2: v112++);
              v122 = v6->f08[22] + v113;
              *(double *)(v122 - 16) = v117 / (double)(unsigned int)v112 + v109;
              *(double *)(v122 - 8) = v116 / (double)(unsigned int)v112 + v110;
              *(double *)(v6->f08[25] + v114) = v115 / (double)(unsigned int)v112;
              v113 -= 16;
              v114 -= 8;
            }
            while ( v136 != v112 );
            v135 = v158;
            v157 = 0u;
            v32 = 0.5;
            if ( (unsigned int)sub_102193758(
                                 a1: &v157,
                                 a2: v172.f64[0],
                                 a3: v172.f64[1],
                                 a4: v159.f64[0],
                                 a5: v159.f64[1]) != 0 )
            {
              v124 = vmuld_lane_f64(v158.f64[1] - v159.f64[1], v157, 1) + v157.f64[0] * (v158.f64[0] - v159.f64[0]);
              if ( v124 > 0.0 )
                v135 = vaddq_f64(v159, vmulq_f64(vmulq_n_f64(v157, v124), v132));
            }
            v125 = 0;
            v156 = v164;
            v153 = v161;
            v154 = v162;
            v155 = v163;
            v151 = v159;
            v152 = v160;
            *(double *)&v123 = 1.0 / (double)(unsigned int)v136;
            do
            {
              v139 = v123;
              v151 = vaddq_f64(
                       vmulq_n_f64(
                         vaddq_f64(vmulq_n_f64(v135, *(double *)&v123), vmulq_n_f64(v159, 1.0 - *(double *)&v123)),
                         1.0 - *(double *)&v123),
                       vmulq_n_f64(*(float64x2_t *)(v6->f08[22] + 16 * v125), *(double *)&v123));
              v152.f64[0] = *(float64_t *)(v6->f08[25] + 8 * v125);
              sub_1028EC2EC(a1: v134, a2: &v151, a3: v165, a4: v27);
              *((_QWORD *)&v123 + 1) = *((_QWORD *)&v139 + 1);
              *(double *)&v123 = 1.0 / (double)(unsigned int)v136 + *(double *)&v139;
              ++v125;
            }
            while ( v136 != v125 );
          }
        }
      }
      else if ( sub_1020BDAA4() != 0 )
      {
        v101 = sub_102136514();
        if ( v99 >= 1 )
        {
          v102 = 0;
          v103 = v101 + (*((_QWORD *)a2 + 26) - v101) / 2;
          while ( sub_102E25830(a1: *(_QWORD *)a2, a2: v102) >= v103 )
          {
            v102 = (unsigned int)(v102 + 1);
            if ( v99 == (_DWORD)v102 )
            {
              LODWORD(v102) = v99;
              goto LABEL_157;
            }
          }
          goto LABEL_157;
        }
      }
      sub_10221B388(a1: &v183, a2: v165);
      v24 = (_QWORD **)&unk_104D6E000;
      goto LABEL_70;
    }
  }
  else
  {
    v172 = 0u;
    sub_10288F4B4(a1: v6, a2: &v172);
    if ( SLODWORD(v172.f64[0]) < SLODWORD(v172.f64[1]) && SHIDWORD(v172.f64[0]) < SHIDWORD(v172.f64[1]) )
    {
      *(_QWORD *)&v172.f64[0] = sub_10288CC9C(a1: v6, a2: &v172);
      v172.f64[1] = v126;
      sub_10221B278(a1: &v172, a2: (unsigned int)-LODWORD(v6->f08[35]), a3: (unsigned int)-HIDWORD(v6->f08[35]));
      v127 = *((_QWORD *)a2 + 3);
      v187 = *((_QWORD *)a2 + 2);
      v188 = v127;
      if ( v127 != 0 )
        atomic_fetch_add_explicit((atomic_uint *volatile)(v127 + 8), 1u, memory_order_relaxed);
      sub_1029A0024(a1: &v187, a2: &v172);
      v22 = sub_10001022C(a1: &v188);
    }
  }
LABEL_176:
  v128 = *((_QWORD *)a2 + 3);
  v143 = *((_QWORD *)a2 + 2);
  v144 = v128;
  if ( v128 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v128 + 8), 1u, memory_order_relaxed);
  (*((void (__fastcall **)(PWBrushTool *, __int64 *, float64x2_t *, __n128))v6->vptr + 81))(
    a1: v6,
    a2: &v143,
    a3: &v207,
    a4: v22);
  v129.n128_u64[1] = sub_10001022C(a1: &v144).n128_u64[1];
  if ( v137 != 0 )
  {
    v130 = *((_QWORD *)a2 + 3);
    v141 = *((_QWORD *)a2 + 2);
    v142 = v130;
    if ( v130 != 0 )
