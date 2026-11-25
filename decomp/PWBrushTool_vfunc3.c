// label: PWBrushTool_vfunc3
// addr: 0x10288d650
// vfunc_source: decompile
__int64 __fastcall sub_10288D650(__int64 result, _QWORD *a2)
{
  __int64 v2; // x9
  __int64 v3; // x8
  __int64 v6; // x19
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
  float64_t v78; // x1
  __n128 v80; // q0
  __int64 v81; // x0
  __int64 v82; // x2
  __int64 v83; // x3
  __int64 v84; // x4
  int v85; // w8
  __int64 v86; // x5
  __int64 v87; // x9
  int v88; // w24
  int v89; // w25
  int v90; // w23
  __int64 v91; // x1
  __n128 v92; // q0
  double *v93; // x8
  float64_t v94; // x0
  float64_t v95; // x8
  _QWORD *v96; // x0
  int v97; // w24
  int v98; // w8
  __int64 v99; // x0
  __int64 v100; // x25
  __int64 v101; // x23
  double v102; // d0
  double v103; // d0
  double v104; // d1
  __int64 v105; // x0
  __int64 v106; // x23
  double v107; // d13
  double v108; // d14
  __int64 v109; // x8
  __int64 v110; // x25
  __int64 v111; // x23
  __int64 v112; // x24
  double v113; // d15
  double v114; // d11
  double v115; // d12
  double v116; // d9
  float64_t v117; // d1
  double v118; // d10
  __int64 v119; // x0
  __int64 v120; // x8
  __int128 v121; // q3
  double v122; // d2
  __int64 v123; // x23
  float64_t v124; // x1
  __int64 v125; // x8
  __int64 v126; // x8
  __n128 v127; // q0
  __int64 v128; // x8
  float64x2_t v129; // [xsp+10h] [xbp-430h]
  float64x2_t v130; // [xsp+20h] [xbp-420h]
  __int64 v131; // [xsp+38h] [xbp-408h]
  float64x2_t v132; // [xsp+40h] [xbp-400h]
  __int64 v133; // [xsp+50h] [xbp-3F0h]
  int v134; // [xsp+5Ch] [xbp-3E4h]
  int v135; // [xsp+60h] [xbp-3E0h]
  __int128 v136; // [xsp+60h] [xbp-3E0h]
  __int64 v137; // [xsp+70h] [xbp-3D0h]
  __int64 v138; // [xsp+80h] [xbp-3C0h] BYREF
  __int64 v139; // [xsp+88h] [xbp-3B8h] BYREF
  __int64 v140; // [xsp+90h] [xbp-3B0h] BYREF
  __int64 v141; // [xsp+98h] [xbp-3A8h] BYREF
  __int64 v142; // [xsp+A0h] [xbp-3A0h] BYREF
  __int64 v143; // [xsp+A8h] [xbp-398h] BYREF
  __int64 v144; // [xsp+B0h] [xbp-390h] BYREF
  __int64 v145; // [xsp+B8h] [xbp-388h] BYREF
  __int64 v146; // [xsp+C0h] [xbp-380h] BYREF
  __int64 v147; // [xsp+C8h] [xbp-378h] BYREF
  float64x2_t v148; // [xsp+D0h] [xbp-370h] BYREF
  float64x2_t v149; // [xsp+E0h] [xbp-360h]
  __int128 v150; // [xsp+F0h] [xbp-350h]
  __int128 v151; // [xsp+100h] [xbp-340h]
  __int128 v152; // [xsp+110h] [xbp-330h]
  __int64 v153; // [xsp+120h] [xbp-320h]
  float64x2_t v154; // [xsp+130h] [xbp-310h] BYREF
  float64x2_t v155; // [xsp+140h] [xbp-300h] BYREF
  float64x2_t v156; // [xsp+150h] [xbp-2F0h] BYREF
  float64x2_t v157; // [xsp+160h] [xbp-2E0h]
  __int128 v158; // [xsp+170h] [xbp-2D0h]
  __int128 v159; // [xsp+180h] [xbp-2C0h]
  __int128 v160; // [xsp+190h] [xbp-2B0h]
  __int64 v161; // [xsp+1A0h] [xbp-2A0h]
  _QWORD v162[2]; // [xsp+1B0h] [xbp-290h] BYREF
  _QWORD v163[2]; // [xsp+1C0h] [xbp-280h] BYREF
  __int64 v164; // [xsp+1D0h] [xbp-270h] BYREF
  __int64 v165; // [xsp+1D8h] [xbp-268h] BYREF
  float64x2_t v166; // [xsp+1E0h] [xbp-260h] BYREF
  __int64 v167; // [xsp+1F0h] [xbp-250h] BYREF
  __int64 v168; // [xsp+1F8h] [xbp-248h] BYREF
  float64x2_t v169; // [xsp+200h] [xbp-240h] BYREF
  float64x2_t v170; // [xsp+210h] [xbp-230h]
  __int128 v171; // [xsp+220h] [xbp-220h]
  __int128 v172; // [xsp+230h] [xbp-210h]
  __int128 v173; // [xsp+240h] [xbp-200h]
  __int128 v174; // [xsp+250h] [xbp-1F0h]
  __int64 v175; // [xsp+260h] [xbp-1E0h]
  __int64 v176; // [xsp+268h] [xbp-1D8h] BYREF
  __int64 v177; // [xsp+270h] [xbp-1D0h] BYREF
  __int64 v178; // [xsp+278h] [xbp-1C8h]
  __int64 v179; // [xsp+280h] [xbp-1C0h] BYREF
  __int64 v180; // [xsp+288h] [xbp-1B8h] BYREF
  __int64 v181; // [xsp+290h] [xbp-1B0h]
  float64x2_t v182; // [xsp+298h] [xbp-1A8h] BYREF
  __n128 v183; // [xsp+2A8h] [xbp-198h] BYREF
  __int64 v184; // [xsp+2B8h] [xbp-188h] BYREF
  __int64 v185; // [xsp+2C0h] [xbp-180h] BYREF
  double v186; // [xsp+2C8h] [xbp-178h] BYREF
  double v187; // [xsp+2D0h] [xbp-170h]
  double v188; // [xsp+2E8h] [xbp-158h]
  int v189; // [xsp+318h] [xbp-128h]
  __int64 v190; // [xsp+320h] [xbp-120h] BYREF
  __int64 v191; // [xsp+328h] [xbp-118h] BYREF
  __int64 v192; // [xsp+330h] [xbp-110h] BYREF
  __int64 v193; // [xsp+338h] [xbp-108h] BYREF
  __int64 v194; // [xsp+340h] [xbp-100h] BYREF
  __int64 v195; // [xsp+348h] [xbp-F8h] BYREF
  __int64 v196; // [xsp+350h] [xbp-F0h] BYREF
  __int64 v197; // [xsp+358h] [xbp-E8h] BYREF
  __int64 v198; // [xsp+360h] [xbp-E0h] BYREF
  __int64 v199; // [xsp+368h] [xbp-D8h] BYREF
  __int64 v200; // [xsp+370h] [xbp-D0h] BYREF
  __int64 v201; // [xsp+378h] [xbp-C8h] BYREF
  __int64 v202; // [xsp+380h] [xbp-C0h] BYREF
  __int64 v203; // [xsp+388h] [xbp-B8h] BYREF
  float64x2_t v204; // [xsp+390h] [xbp-B0h] BYREF

  v2 = a2[2];
  v3 = *a2;
  if ( v2 == 0 || v3 == 0 )
    return result;
  v6 = result;
  if ( *((_DWORD *)a2 + 48) != 0 && *(_DWORD *)(result + 416) == 0 )
    return result;
  v204 = *((float64x2_t *)a2 + 8);
  v7 = *(_DWORD *)(result + 348);
  if ( v7 != 0 )
  {
    v8 = a2[3];
    v202 = v2;
    v203 = v8;
    if ( v8 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v8 + 8), 1u, memory_order_relaxed);
    sub_102996B08(a1: &v202);
    sub_10001022C(a1: &v203);
    *(_DWORD *)(v6 + 348) = 0;
    v3 = *a2;
  }
  v9 = a2[1];
  v200 = v3;
  v201 = v9;
  if ( v9 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v9 + 8), 1u, memory_order_relaxed);
  v10 = sub_102C7042C(a1: v6 + 616, a2: &v200);
  sub_10001022C(a1: &v201);
  if ( v10 != 0 )
  {
    if ( (unsigned int)sub_102C70788(a1: v6 + 616) != 0 )
    {
      v11 = a2[3];
      v198 = a2[2];
      v199 = v11;
      if ( v11 != 0 )
        atomic_fetch_add_explicit((atomic_uint *volatile)(v11 + 8), 1u, memory_order_relaxed);
      sub_102996BD0(a1: &v198);
      sub_10001022C(a1: &v199);
      if ( (unsigned int)sub_102C706F0(a1: v6 + 616) != 0 )
        return sub_10288E794(a1: v6, a2);
      else
        return sub_10288EFC4(a1: v6, a2);
    }
    if ( *((_DWORD *)a2 + 48) == 0 )
    {
      v12 = *(_QWORD *)(v6 + 680);
      if ( v12 != 0 )
      {
        if ( *((_DWORD *)a2 + 49) != 0 )
        {
          sub_1028F2594();
          v12 = *(_QWORD *)(v6 + 680);
        }
        v13 = sub_1028F2354(a1: v12, a2: a2[26], a3: *((double *)a2 + 16), a4: *((double *)a2 + 17));
        if ( v13 >= *(double *)(v6 + 424) )
        {
          v14 = a2[3];
          v196 = a2[2];
          v197 = v14;
          if ( v14 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v14 + 8), 1u, memory_order_relaxed);
          sub_102996BD0(a1: &v196);
          sub_10001022C(a1: &v197);
          if ( v13 <= 0.9 )
          {
            sub_103120E98(a1: &v169);
            v15 = a2[1];
            v194 = *a2;
            v195 = v15;
            if ( v15 != 0 )
              atomic_fetch_add_explicit((atomic_uint *volatile)(v15 + 8), 1u, memory_order_relaxed);
            v16 = sub_102C70550(a1: v6 + 616, a2: &v194);
            sub_103120F00(a1: &v169, a2: v16);
            v17 = sub_10001022C(a1: &v195);
            v18 = a2[3];
            v192 = a2[2];
            v193 = v18;
            if ( v18 != 0 )
              atomic_fetch_add_explicit((atomic_uint *volatile)(v18 + 8), 1u, memory_order_relaxed);
            sub_102996B38(a1: &v192, a2: &v169, a3: v17);
            v19 = sub_10001022C(a1: &v193);
            nullsub_3405(a1: &v169, a2: v19);
          }
        }
        *(_OWORD *)(v6 + 448) = *((_OWORD *)a2 + 8);
      }
    }
  }
  v20 = a2[3];
  v190 = a2[2];
  v191 = v20;
  if ( v20 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v20 + 8), 1u, memory_order_relaxed);
  v134 = v7;
  v21 = sub_1029926D4(a1: &v190);
  v22 = sub_10001022C(a1: &v191);
  v23 = *(_QWORD *)(v6 + 120);
  if ( v23 == 0
    || *((_DWORD *)a2 + 48) != 0
    || (*(unsigned int (__fastcall **)(__int64, _QWORD *, _QWORD, __n128))(*(_QWORD *)v23 + 24LL))(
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
      v137 = (v25 >> 4) & 0x7FFFFFFF;
      __asm { FMOV V1.2D, #0.5 }
      v32 = 0.5;
      v22 = (__n128)vdupq_n_s64(0x3FE570A3D70A3D71uLL);
      v129 = (float64x2_t)v22;
      v130 = _Q1;
      while ( 1 )
      {
        v33 = *(_QWORD *)(*v24[30] + 16 * v26);
        v183 = 0u;
        v182 = 0u;
        v181 = 0;
        v180 = 0;
        v34 = (__int64 *)(*(_QWORD *)qword_104D6E100 + 16 * v26);
        v35 = *v34;
        v178 = *v34;
        v36 = v34[1];
        v179 = v36;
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
        v38 = *(_QWORD *)(v6 + 120);
        if ( v38 != 0 && v37 == 0 )
        {
          v39 = sub_102CE8638();
          v40 = sub_102CE8A5C(a1: *(_QWORD *)(v6 + 120));
          v41 = v24;
          v156.f64[0] = 0.0;
          v148.f64[0] = 0.0;
          if ( v39 != 30 && (unsigned int)sub_102CE8A98(a1: *(_QWORD *)(v6 + 120), a2: &v169) != 0 )
          {
            if ( v26 == 0 )
              v204 = v169;
            v42 = *(_QWORD *)(v6 + 136);
            if ( v42 != 0 )
              sub_102CF95D8(a1: v42, a2: &v169, a3: v26);
            v43 = *(_QWORD *)(v6 + 296);
            v44.i64[0] = (int)v43;
            v44.i64[1] = SHIDWORD(v43);
            v45 = (__n128)vaddq_f64(v169, vcvtq_f64_s64(v44));
            sub_1028F253C(
              a1: v178,
              a2: *((_QWORD *)&v171 + 1),
              a3: v40,
              a4: &v156,
              a5: &v148,
              a6: v45,
              a7: v45.n128_f64[1]);
          }
          if ( (int)v40 >= 1 )
          {
            v46 = 0;
            do
            {
              sub_102CE8A78(a1: &v169, a2: *(_QWORD *)(v6 + 120), a3: v46);
              v48 = *(_QWORD *)(v6 + 136);
              if ( v48 != 0 )
                sub_102CF95D8(a1: v48, a2: &v169, a3: v26);
              v49 = *(_DWORD *)(v6 + 404);
              v47.n128_u64[0] = *(_QWORD *)&v170.f64[0];
              v50 = HIDWORD(v170.f64[1]);
              v51 = LODWORD(v170.f64[1]);
              v52 = (unsigned int)v171;
              v53 = *((unsigned int *)a2 + 48);
              v54 = a2[3];
              v176 = a2[2];
              v177 = v54;
              if ( v54 != 0 )
                atomic_fetch_add_explicit((atomic_uint *volatile)(v54 + 8), 1u, memory_order_relaxed);
              sub_10288CAE0(
                a1: v6,
                a2: &v169,
                a3: v50,
                a4: v51,
                a5: v52,
                a6: v53,
                a7: &v176,
                a8: &v186,
                a9: v47,
                a10: (double)(unsigned int)v46 / (double)(unsigned int)v40 + (double)v49);
              sub_10001022C(a1: &v177);
              if ( DWORD1(v171) != 0 )
                v189 |= 0x10u;
              if ( v39 == 30 )
              {
                v188 = sub_1028F2354(a1: v178, a2: *((_QWORD *)&v171 + 1), a3: v186, a4: v187);
              }
              else
              {
                v188 = v156.f64[0];
                v156.f64[0] = v156.f64[0] + v148.f64[0];
              }
              sub_1028EC2EC(a1: v33, a2: &v186, a3: &v183, a4: v27);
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
          (*(void (__fastcall **)(__int64, _QWORD *, __int64, __int64))(*(_QWORD *)v6 + 512LL))(
            a1: v6,
            a2,
            a3: 1,
            a4: 1);
        if ( SLODWORD(v182.f64[0]) < SLODWORD(v182.f64[1]) && SHIDWORD(v182.f64[0]) < SHIDWORD(v182.f64[1]) )
        {
          v169 = v182;
          sub_10221B278(
            a1: &v169,
            a2: (unsigned int)(*(_DWORD *)(v6 + 288) - *(_DWORD *)(v6 + 296)),
            a3: (unsigned int)(*(_DWORD *)(v6 + 292) - *(_DWORD *)(v6 + 300)));
          v55 = *(_QWORD *)(v6 + 256);
          if ( *(_DWORD *)(v6 + 304) != 0 )
            sub_1036A517C(a1: v55, a2: &v169);
          else
            sub_1036A5AC8(
              a1: v55,
              a2: LODWORD(v169.f64[0]),
              a3: HIDWORD(v169.f64[0]),
              a4: (unsigned int)(LODWORD(v169.f64[1]) - LODWORD(v169.f64[0])),
              a5: (unsigned int)(HIDWORD(v169.f64[1]) - HIDWORD(v169.f64[0])),
              a6: *(_QWORD *)(v6 + 272),
              a7: LODWORD(v169.f64[0]),
              a8: HIDWORD(v169.f64[0]),
              a9: 0);
          *(_QWORD *)&v169.f64[0] = sub_10288CC9C(a1: v6, a2: &v169);
          v169.f64[1] = v68;
          v69 = a2[3];
          v146 = a2[2];
          v147 = v69;
          if ( v69 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v69 + 8), 1u, memory_order_relaxed);
          sub_1029A0024(a1: &v146, a2: &v169);
          v22 = sub_10001022C(a1: &v147);
        }
        if ( v183.n128_i32[0] < v183.n128_i32[2] && v183.n128_i32[1] < v183.n128_i32[3] )
          sub_1028EC568(a1: v33, a2: &v183, a3: v22);
        v169 = (float64x2_t)v183;
        if ( (int)v180 < (int)v181 && SHIDWORD(v180) < SHIDWORD(v181) )
        {
          sub_1028EC568(a1: *(_QWORD *)(*(_QWORD *)qword_104D6E0F8 + 16 * v26), a2: &v180, a3: v183);
          sub_10221B388(a1: &v169, a2: &v180);
        }
        if ( SLODWORD(v169.f64[0]) < SLODWORD(v169.f64[1]) && SHIDWORD(v169.f64[0]) < SHIDWORD(v169.f64[1]) )
        {
          *(_QWORD *)&v169.f64[0] = sub_10288CC9C(a1: v6, a2: &v169);
          v169.f64[1] = v70;
          sub_10221B278(a1: &v169, a2: (unsigned int)-*(_DWORD *)(v6 + 288), a3: (unsigned int)-*(_DWORD *)(v6 + 292));
          v71 = a2[3];
          v144 = a2[2];
          v145 = v71;
          if ( v71 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v71 + 8), 1u, memory_order_relaxed);
          sub_1029A0024(a1: &v144, a2: &v169);
          sub_10001022C(a1: &v145);
          v73 = sub_10310F3E8(a1: v72);
          if ( v73 - *(_QWORD *)(v6 + 336) >= 101 )
          {
            if ( *(_QWORD *)(v6 + 728) != 0 )
              sub_1028A580C(a1: v74);
            sub_1021C13FC(a1: a2[2]);
            *(_QWORD *)(v6 + 336) = v73;
          }
        }
        v75 = a2[1];
        v142 = *a2;
        v143 = v75;
        if ( v75 != 0 )
          atomic_fetch_add_explicit((atomic_uint *volatile)(v75 + 8), 1u, memory_order_relaxed);
        if ( (unsigned int)sub_102C7042C(a1: v6 + 616, a2: &v142) != 0 )
        {
          v76 = *((_DWORD *)a2 + 48);
          v77 = sub_10001022C(a1: &v143);
          if ( v76 == 0 )
          {
            sub_10288F8CC(a1: *(_QWORD *)(v6 + 768) + 24 * v26, a2: &v186, a3: v77);
            *(_OWORD *)(v6 + 816) = *((_OWORD *)a2 + 8);
          }
        }
        else
        {
          sub_10001022C(a1: &v143);
        }
        v22 = sub_10001022C(a1: &v179);
        if ( ++v26 == v137 )
          goto LABEL_176;
      }
      if ( v37 != 0 )
      {
        v175 = 0;
        v173 = 0u;
        v174 = 0u;
        v171 = 0u;
        v172 = 0u;
        v169 = 0u;
        v170 = 0u;
        sub_102E1B2A0(a1: *a2, a2: &v169);
        if ( *(_DWORD *)(v6 + 416) != 0
          && HIDWORD(v170.f64[1]) != 2
          && qword_104D6E0F8 != 0
          && v26 < (int)((*(_QWORD *)(qword_104D6E0F8 + 8) - *(_QWORD *)qword_104D6E0F8) >> 4) )
        {
          v56 = *(_QWORD *)(*(_QWORD *)qword_104D6E0F8 + 16 * v26);
          if ( v56 != 0 )
          {
            v57.n128_u64[1] = *(_QWORD *)&v204.f64[1];
            v156 = v204;
            v58 = *(_QWORD *)(v6 + 136);
            if ( v58 != 0 )
              sub_102CF95D8(a1: v58, a2: &v156, a3: v26);
            v57.n128_u64[0] = a2[20];
            v60 = *((unsigned int *)a2 + 42);
            v59 = *((unsigned int *)a2 + 43);
            v61 = *((unsigned int *)a2 + 44);
            v62 = *(_DWORD *)(v6 + 404);
            v63 = *((unsigned int *)a2 + 48);
            v64 = a2[3];
            v167 = a2[2];
            v168 = v64;
            if ( v64 != 0 )
              atomic_fetch_add_explicit((atomic_uint *volatile)(v64 + 8), 1u, memory_order_relaxed);
            sub_10288CAE0(
              a1: v6,
              a2: &v156,
              a3: v59,
              a4: v60,
              a5: v61,
              a6: v63,
              a7: &v167,
              a8: &v186,
              a9: v57,
              a10: (double)v62);
            sub_10001022C(a1: &v168);
            if ( qword_104D6E108 != 0
              && v26 < (int)((*(_QWORD *)(qword_104D6E108 + 8) - *(_QWORD *)qword_104D6E108) >> 4) )
            {
              v65 = (double *)(*(_QWORD *)qword_104D6E108 + 16 * v26);
              v66 = *v65;
              v148.f64[0] = *v65;
              v67 = v65[1];
              v148.f64[1] = v67;
              if ( v67 != 0.0 )
                atomic_fetch_add_explicit((atomic_uint *volatile)(*(_QWORD *)&v67 + 8LL), 1u, memory_order_relaxed);
              if ( v66 != 0.0 )
                v188 = sub_1028F2354(a1: *(_QWORD *)&v66, a2: a2[26], a3: v186, a4: v187);
              sub_10001022C(a1: &v148.f64[1]);
            }
            sub_1028EC2EC(a1: v56, a2: &v186, a3: &v180, a4: v27);
          }
        }
        goto LABEL_70;
      }
      if ( *(_DWORD *)(v6 + 416) != 0
        && qword_104D6E0F8 != 0
        && v26 < (int)((*(_QWORD *)(qword_104D6E0F8 + 8) - *(_QWORD *)qword_104D6E0F8) >> 4)
        && *(_QWORD *)(*(_QWORD *)qword_104D6E0F8 + 16 * v26) != 0 )
      {
        *(_QWORD *)&v169.f64[0] = sub_1028ECA60();
        v169.f64[1] = v78;
        if ( SLODWORD(v169.f64[0]) < SLODWORD(v78) && SHIDWORD(v169.f64[0]) < SHIDWORD(v78) )
        {
          sub_10221B388(a1: &v182, a2: &v169);
          sub_10221B2AC(a1: &v169, a2: 1, a3: 1);
          sub_10221B278(
            a1: &v169,
            a2: (unsigned int)(*(_DWORD *)(v6 + 288) - *(_DWORD *)(v6 + 296)),
            a3: (unsigned int)(*(_DWORD *)(v6 + 292) - *(_DWORD *)(v6 + 300)));
          sub_10221B388(a1: &v180, a2: &v169);
          sub_10221B388(a1: &v183, a2: &v169);
        }
      }
      v80.n128_u64[1] = *(_QWORD *)&v204.f64[1];
      v166 = v204;
      v81 = *(_QWORD *)(v6 + 136);
      if ( v81 != 0 )
        sub_102CF95D8(a1: v81, a2: &v166, a3: v26);
      v80.n128_u64[0] = a2[20];
      v83 = *((unsigned int *)a2 + 42);
      v82 = *((unsigned int *)a2 + 43);
      v84 = *((unsigned int *)a2 + 44);
      v85 = *(_DWORD *)(v6 + 404);
      v86 = *((unsigned int *)a2 + 48);
      v87 = a2[3];
      v164 = a2[2];
      v165 = v87;
      if ( v87 != 0 )
        atomic_fetch_add_explicit((atomic_uint *volatile)(v87 + 8), 1u, memory_order_relaxed);
      sub_10288CAE0(
        a1: v6,
        a2: &v166,
        a3: v82,
        a4: v83,
        a5: v84,
        a6: v86,
        a7: &v164,
        a8: &v186,
        a9: v80,
        a10: (double)v85);
      sub_10001022C(a1: &v165);
      v188 = sub_1028F2354(a1: v178, a2: a2[26], a3: v186, a4: v187);
      sub_1028EC2EC(a1: v33, a2: &v186, a3: &v183, a4: v27);
      if ( *(_DWORD *)(v6 + 416) == 0
        || qword_104D6E0F8 == 0
        || v26 >= (int)((*(_QWORD *)(qword_104D6E0F8 + 8) - *(_QWORD *)qword_104D6E0F8) >> 4)
        || *(_QWORD *)(*(_QWORD *)qword_104D6E0F8 + 16 * v26) == 0 )
      {
        goto LABEL_70;
      }
      v135 = *(_DWORD *)(v6 + 296);
      v88 = *(_DWORD *)(v6 + 288);
      v89 = *(_DWORD *)(v6 + 300);
      v90 = *(_DWORD *)(v6 + 292);
      v131 = *(_QWORD *)(*(_QWORD *)qword_104D6E0F8 + 16 * v26);
      v163[0] = sub_1028ECA60();
      v163[1] = v91;
      sub_10221B278(a1: v163, a2: (unsigned int)(v88 - v135), a3: (unsigned int)(v90 - v89));
      sub_1028EC768(a1: v131, a2: v163);
      if ( qword_104D6E108 != 0 && v26 < (int)((*(_QWORD *)(qword_104D6E108 + 8) - *(_QWORD *)qword_104D6E108) >> 4) )
      {
        v93 = (double *)(*(_QWORD *)qword_104D6E108 + 16 * v26);
        v94 = *v93;
        v169.f64[0] = *v93;
        v95 = v93[1];
        v169.f64[1] = v95;
        if ( v95 != 0.0 )
          atomic_fetch_add_explicit((atomic_uint *volatile)(*(_QWORD *)&v95 + 8LL), 1u, memory_order_relaxed);
        if ( v94 != 0.0 )
          sub_1028F25A8(a1: *(_QWORD *)&v94, a2: v178);
        v92 = sub_10001022C(a1: &v169.f64[1]);
      }
      sub_1028ED510(a1: v131, a2: v33, a3: v92);
      v162[0] = 0;
      v162[1] = 0;
      sub_1028ED4EC(a1: &v169, a2: v33);
      v96 = sub_1028ED4C0(a1: &v156, a2: v33);
      v169 = vmulq_f64(vaddq_f64(v169, v156), v130);
      v170 = vmulq_f64(vaddq_f64(v170, v157), v130);
      *(double *)&v171 = (*(double *)&v171 + *(double *)&v158) * v32;
      *((_QWORD *)&v171 + 1) = sub_102217CA4(a1: v96, a2: *((double *)&v171 + 1), a3: *((double *)&v158 + 1), a4: 0.5);
      DWORD1(v174) = 1;
      sub_1028EC2EC(a1: v131, a2: &v169, a3: v162, a4: v27);
      HIDWORD(v161) = 1;
      sub_1028EC2EC(a1: v131, a2: &v156, a3: v162, a4: v27);
      v97 = sub_102E25794(a1: *a2);
      v98 = *((_DWORD *)a2 + 46);
      if ( (unsigned int)(v98 - 2) >= 2 )
      {
        if ( v98 == 4 && sub_1020D9264() != 0 )
        {
          v102 = sub_102136524() * v32;
          if ( v97 >= (int)(v102 + dbl_1042E2100[v102 < 0.0]) )
            LODWORD(v100) = (int)(v102 + dbl_1042E2100[v102 < 0.0]);
          else
            LODWORD(v100) = v97;
LABEL_157:
          if ( (int)v100 >= 1 )
          {
            v103 = sub_102E2579C(a1: *a2, a2: 0);
            v155.f64[0] = v103;
            v155.f64[1] = v104;
            v105 = *(_QWORD *)(v6 + 136);
            if ( v105 != 0 )
            {
              sub_102CF95D8(a1: v105, a2: &v155, a3: v26);
              v104 = v155.f64[1];
              v103 = v155.f64[0];
            }
            v106 = (unsigned int)v100;
            v107 = (double)*(int *)(v6 + 296);
            v108 = (double)*(int *)(v6 + 300);
            v155.f64[0] = v103 + v107;
            v155.f64[1] = v104 + v108;
            std::vector<AVE_MultiPass::_S_AVE_MPCluster>::resize(a1: v6 + 184, a2: (unsigned int)v100);
            std::vector<llbuild::core::KeyID>::resize(
              this: (std::vector<llbuild::core::KeyID> *)(v6 + 208),
              a2: (unsigned int)v100);
            v109 = (unsigned int)v100;
            v110 = 0;
            v111 = 16 * v106;
            v133 = v109;
            v112 = 8 * v109 - 8;
            v113 = 0.0;
            v114 = 0.0;
            v115 = 0.0;
            do
            {
              v116 = sub_102E2579C(a1: *a2, a2: v110);
              v118 = v117;
              v148.f64[0] = v116;
              v148.f64[1] = v117;
              v119 = *(_QWORD *)(v6 + 136);
              if ( v119 != 0 )
              {
                sub_102CF95D8(a1: v119, a2: &v148, a3: v26);
                v118 = v148.f64[1];
                v116 = v148.f64[0];
              }
              v114 = v114 + v118;
              v115 = v115 + v116;
              v113 = v113 + sub_102E257EC(a1: *a2, a2: v110++);
              v120 = *(_QWORD *)(v6 + 184) + v111;
              *(double *)(v120 - 16) = v115 / (double)(unsigned int)v110 + v107;
              *(double *)(v120 - 8) = v114 / (double)(unsigned int)v110 + v108;
              *(double *)(*(_QWORD *)(v6 + 208) + v112) = v113 / (double)(unsigned int)v110;
              v111 -= 16;
              v112 -= 8;
            }
            while ( v133 != v110 );
            v132 = v155;
            v154 = 0u;
            v32 = 0.5;
            if ( (unsigned int)sub_102193758(
                                 a1: &v154,
                                 a2: v169.f64[0],
                                 a3: v169.f64[1],
                                 a4: v156.f64[0],
                                 a5: v156.f64[1]) != 0 )
            {
              v122 = vmuld_lane_f64(v155.f64[1] - v156.f64[1], v154, 1) + v154.f64[0] * (v155.f64[0] - v156.f64[0]);
              if ( v122 > 0.0 )
                v132 = vaddq_f64(v156, vmulq_f64(vmulq_n_f64(v154, v122), v129));
            }
            v123 = 0;
            v153 = v161;
            v150 = v158;
            v151 = v159;
            v152 = v160;
            v148 = v156;
            v149 = v157;
            *(double *)&v121 = 1.0 / (double)(unsigned int)v133;
            do
            {
              v136 = v121;
              v148 = vaddq_f64(
                       vmulq_n_f64(
                         vaddq_f64(vmulq_n_f64(v132, *(double *)&v121), vmulq_n_f64(v156, 1.0 - *(double *)&v121)),
                         1.0 - *(double *)&v121),
                       vmulq_n_f64(*(float64x2_t *)(*(_QWORD *)(v6 + 184) + 16 * v123), *(double *)&v121));
              v149.f64[0] = *(float64_t *)(*(_QWORD *)(v6 + 208) + 8 * v123);
              sub_1028EC2EC(a1: v131, a2: &v148, a3: v162, a4: v27);
              *((_QWORD *)&v121 + 1) = *((_QWORD *)&v136 + 1);
              *(double *)&v121 = 1.0 / (double)(unsigned int)v133 + *(double *)&v136;
              ++v123;
            }
            while ( v133 != v123 );
          }
        }
      }
      else if ( sub_1020BDAA4() != 0 )
      {
        v99 = sub_102136514();
        if ( v97 >= 1 )
        {
          v100 = 0;
          v101 = v99 + (a2[26] - v99) / 2;
          while ( sub_102E25830(a1: *a2, a2: v100) >= v101 )
          {
            v100 = (unsigned int)(v100 + 1);
            if ( v97 == (_DWORD)v100 )
            {
              LODWORD(v100) = v97;
              goto LABEL_157;
            }
          }
          goto LABEL_157;
        }
      }
      sub_10221B388(a1: &v180, a2: v162);
      v24 = (_QWORD **)&unk_104D6E000;
      goto LABEL_70;
    }
  }
  else
  {
    v169 = 0u;
    sub_10288F4B4(a1: v6, a2: &v169);
    if ( SLODWORD(v169.f64[0]) < SLODWORD(v169.f64[1]) && SHIDWORD(v169.f64[0]) < SHIDWORD(v169.f64[1]) )
    {
      *(_QWORD *)&v169.f64[0] = sub_10288CC9C(a1: v6, a2: &v169);
      v169.f64[1] = v124;
      sub_10221B278(a1: &v169, a2: (unsigned int)-*(_DWORD *)(v6 + 288), a3: (unsigned int)-*(_DWORD *)(v6 + 292));
      v125 = a2[3];
      v184 = a2[2];
      v185 = v125;
      if ( v125 != 0 )
        atomic_fetch_add_explicit((atomic_uint *volatile)(v125 + 8), 1u, memory_order_relaxed);
      sub_1029A0024(a1: &v184, a2: &v169);
      v22 = sub_10001022C(a1: &v185);
    }
  }
LABEL_176:
  v126 = a2[3];
  v140 = a2[2];
  v141 = v126;
  if ( v126 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v126 + 8), 1u, memory_order_relaxed);
  (*(void (__fastcall **)(__int64, __int64 *, float64x2_t *, __n128))(*(_QWORD *)v6 + 648LL))(
    a1: v6,
    a2: &v140,
    a3: &v204,
    a4: v22);
  v127.n128_u64[1] = sub_10001022C(a1: &v141).n128_u64[1];
  if ( v134 != 0 )
  {
    v128 = a2[3];
    v138 = a2[2];
    v139 = v128;
    if ( v128 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v128 + 8), 1u, memory_order_relaxed);
    sub_102996A4C(a1: &v138);
    v127.n128_u64[1] = sub_10001022C(a1: &v139).n128_u64[1];
    *(_DWORD *)(v6 + 348) = 1;
  }
  ++*(_DWORD *)(v6 + 404);
  v127.n128_u64[0] = a2[20];
  if ( *(double *)(v6 + 408) < v127.n128_f64[0] )
    *(_QWORD *)(v6 + 408) = v127.n128_u64[0];
  result = *(_QWORD *)(v6 + 728);
  if ( result != 0 )
    return sub_1028A580C(a1: v127);
  return result;
}
