// PWLayerRender__Render @ 0x1025b1780
void __fastcall PWLayerRender__Render(
        PWLayerRender *this,
        void *a2,
        void *a3,
        void *a4,
        void *a5,
        void *a6,
        void *a7,
        void *a8,
        double a9,
        int a10,
        int a11,
        int a12,
        unsigned int a13,
        void *a14)
{
  __int64 v18; // x0
  __int64 v19; // x28
  __int64 v20; // x8
  __int64 v21; // x27
  __int64 v22; // x26
  __n128 v23; // q0
  __int64 v24; // x9
  __int64 *v25; // x25
  __int64 v26; // x8
  __n128 v27; // q0
  __int64 v28; // x28
  __n128 v29; // q0
  __int64 v30; // x8
  int v31; // w25
  __n128 v32; // q0
  __int64 v33; // x8
  __n128 v34; // q0
  unsigned __int64 v35; // x8
  __int64 v36; // x25
  __int64 v37; // x26
  __int64 *v38; // x8
  __int64 v39; // x8
  __int64 v40; // x8
  __int64 *i; // x26
  __int64 v42; // x8
  __int64 v43; // x9
  int v44; // w25
  __n128 v45; // q0
  __int64 v46; // x25
  __int64 v47; // x7
  __int64 v48; // x8
  __int64 *j; // x26
  __int64 v50; // x8
  __int64 v51; // x9
  int v52; // w25
  __n128 v53; // q0
  __int64 v54; // x25
  __int64 v55; // x7
  __int64 v56; // x24
  __n128 v57; // q0
  __int64 v58; // x8
  __n128 v59; // q0
  __int64 k; // x0
  __n128 v61; // q0
  __int128 v62; // q0
  __int128 v63; // q1
  __int64 v64; // x8
  __n128 v65; // q0
  __n128 v66; // q0
  __int64 v67; // [xsp+0h] [xbp-3A0h]
  __int64 v68; // [xsp+0h] [xbp-3A0h]
  __int64 v69; // [xsp+0h] [xbp-3A0h]
  __int64 v70; // [xsp+0h] [xbp-3A0h]
  __int64 v71; // [xsp+8h] [xbp-398h]
  _BYTE v75[4]; // [xsp+54h] [xbp-34Ch] BYREF
  __int64 v76; // [xsp+58h] [xbp-348h] BYREF
  __int64 v77; // [xsp+60h] [xbp-340h] BYREF
  __int64 v78; // [xsp+68h] [xbp-338h] BYREF
  __int128 v79; // [xsp+70h] [xbp-330h] BYREF
  __int64 v80; // [xsp+80h] [xbp-320h] BYREF
  __int64 v81; // [xsp+88h] [xbp-318h] BYREF
  __int64 v82; // [xsp+90h] [xbp-310h] BYREF
  __int64 v83; // [xsp+98h] [xbp-308h] BYREF
  __int64 v84; // [xsp+A0h] [xbp-300h] BYREF
  __int64 v85; // [xsp+A8h] [xbp-2F8h] BYREF
  __int64 v86; // [xsp+B0h] [xbp-2F0h] BYREF
  __int64 v87; // [xsp+B8h] [xbp-2E8h] BYREF
  __int64 v88; // [xsp+C0h] [xbp-2E0h] BYREF
  __int64 v89; // [xsp+C8h] [xbp-2D8h] BYREF
  __int64 v90; // [xsp+D0h] [xbp-2D0h] BYREF
  __int64 v91; // [xsp+D8h] [xbp-2C8h] BYREF
  __int64 v92; // [xsp+E0h] [xbp-2C0h] BYREF
  __int64 v93; // [xsp+E8h] [xbp-2B8h] BYREF
  __int64 v94; // [xsp+F0h] [xbp-2B0h] BYREF
  __int64 v95; // [xsp+F8h] [xbp-2A8h] BYREF
  __int64 v96; // [xsp+100h] [xbp-2A0h] BYREF
  __int64 v97; // [xsp+108h] [xbp-298h] BYREF
  __n128 v98; // [xsp+110h] [xbp-290h] BYREF
  __int64 v99; // [xsp+120h] [xbp-280h]
  __int64 v100; // [xsp+128h] [xbp-278h] BYREF
  __int64 v101; // [xsp+130h] [xbp-270h] BYREF
  __int64 v102; // [xsp+138h] [xbp-268h] BYREF
  __int64 v103; // [xsp+140h] [xbp-260h] BYREF
  __int64 v104; // [xsp+148h] [xbp-258h] BYREF
  _BYTE v105[304]; // [xsp+150h] [xbp-250h] BYREF
  __int64 v106; // [xsp+280h] [xbp-120h] BYREF
  __int64 v107; // [xsp+288h] [xbp-118h] BYREF
  __int64 v108; // [xsp+290h] [xbp-110h] BYREF
  __int64 v109; // [xsp+298h] [xbp-108h] BYREF
  __int64 v110; // [xsp+2A0h] [xbp-100h] BYREF
  __int64 v111; // [xsp+2A8h] [xbp-F8h] BYREF
  __int64 v112; // [xsp+2B0h] [xbp-F0h] BYREF
  __int64 v113; // [xsp+2B8h] [xbp-E8h] BYREF
  _BYTE v114[4]; // [xsp+2C4h] [xbp-DCh] BYREF
  __int64 v115; // [xsp+2C8h] [xbp-D8h] BYREF
  void *v116; // [xsp+2D0h] [xbp-D0h] BYREF
  void *v117; // [xsp+2D8h] [xbp-C8h]
  _QWORD v118[6]; // [xsp+2E0h] [xbp-C0h] BYREF
  _QWORD v119[2]; // [xsp+310h] [xbp-90h] BYREF

  v116 = a4;
  v117 = a5;
  sub_102218D08(a1: v114);
  sub_102218D08(a1: &v115);
  sub_102218D08(a1: (char *)&v115 + 4);
  v18 = sub_10221AB44(a1: v114, a2: 255, a3: 255, a4: 255);
  v19 = HIDWORD(this->f08[21]);
  v20 = *((_QWORD *)a2 + 1);
  v110 = *(_QWORD *)a2;
  v111 = v20;
  if ( v20 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v20 + 8), 1u, memory_order_relaxed);
  sub_1025B22AC(a1: &v112, a2: v18, a3: &v110, a4: a13);
  sub_10001022C(a1: &v111);
  if ( v112 != 0 )
  {
    v21 = sub_1025F6E94(a1: v112, a2: a9);
    sub_1025F6F7C(a1: &v104, a2: v112, a3: v21);
    v22 = v104;
    v23 = sub_10001022C(a1: v105);
    sub_10310D4D0(a1: &v104, a2: &this->f08[29], a3: v23);
    LODWORD(v118[0]) = 2;
    std::__tree<int>::__emplace_unique_key_args<int,int const&>(a1: &this->f08[31], a2: v118, a3: v118);
    LODWORD(v118[0]) = 3;
    std::__tree<int>::__emplace_unique_key_args<int,int const&>(a1: &this->f08[31], a2: v118, a3: v118);
    this->f08[3] = *(_QWORD *)a3;
    sub_10005A220(a1: &this->f08[4], a2: (char *)a3 + 8);
    sub_10310D56C(a1: &v104);
    if ( v22 != 0
      && (LODWORD(this->f08[22]) != 0
       || HIDWORD(this->f08[22]) != 0
       || (unsigned int)sub_103688D68(a1: v22, a2: (unsigned int)v116, a3: HIDWORD(v116)) == 0) )
    {
      if ( *(_QWORD *)a14 != 0 )
      {
        v24 = *((_QWORD *)a14 + 1);
        v25 = &v109;
        v108 = *(_QWORD *)a14;
        v109 = v24;
        if ( v24 != 0 )
          atomic_fetch_add_explicit((atomic_uint *volatile)(v24 + 8), 1u, memory_order_relaxed);
        sub_1025B239C(a1: this, a2: v22, a3: &v108, a4: v116, a5: v117, a6, a7: a13, a8: a9);
      }
      else
      {
        v25 = &v107;
        v26 = *((_QWORD *)a2 + 1);
        v106 = *(_QWORD *)a2;
        v107 = v26;
        if ( v26 != 0 )
          atomic_fetch_add_explicit((atomic_uint *volatile)(v26 + 8), 1u, memory_order_relaxed);
        LODWORD(v71) = 0;
        HIDWORD(v71) = a13;
        sub_1025B2664(
          a1: this,
          a2: &v106,
          a3: v116,
          a4: v117,
          a5: v22,
          a6: v22,
          a7: a6,
          a8: v19,
          a9,
          a10: v114,
          a11: v71,
          a12: 0);
      }
      v27 = sub_10001022C(a1: v25);
      sub_103688750(a1: v22, a2: (unsigned int)v116, a3: HIDWORD(v116), a4: v27);
    }
    if ( a10 != 0 && a13 != 1 && *(_QWORD *)a8 != 0 )
    {
      sub_1025F6F7C(a1: &v104, a2: *(_QWORD *)a8, a3: v21);
      v28 = v104;
      v29 = sub_10001022C(a1: v105);
      if ( v28 != 0
        && (LODWORD(this->f08[22]) != 0
         || HIDWORD(this->f08[22]) != 0
         || (unsigned int)sub_103688D68(a1: v28, a2: (unsigned int)v116, a3: HIDWORD(v116)) == 0) )
      {
        sub_103690AD4(a1: &v104, a2: v28, a3: v29);
        sub_103690CBC(a1: &v104, a2: 1, a3: &v116);
        v30 = *((_QWORD *)a2 + 1);
        v102 = *(_QWORD *)a2;
        v103 = v30;
        if ( v30 != 0 )
          atomic_fetch_add_explicit((atomic_uint *volatile)(v30 + 8), 1u, memory_order_relaxed);
        v31 = sub_1025A0290(a1: &v102);
        v32 = sub_10001022C(a1: &v103);
        if ( v31 != 0 )
        {
          v33 = *((_QWORD *)a2 + 1);
          v100 = *(_QWORD *)a2;
          v101 = v33;
          if ( v33 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v33 + 8), 1u, memory_order_relaxed);
          LOBYTE(v118[0]) = 0;
          HIDWORD(v67) = a13;
          LODWORD(v67) = 0;
          sub_1025B34BC(
            a1: this,
            a2: &v100,
            a3: v116,
            a4: v117,
            a5: 256,
            a6: &v104,
            a7: a6,
            a8: 0,
            a9,
            a10: v67,
            a11: 0,
            a12: v118,
            a13: 0);
          v34 = sub_10001022C(a1: &v101);
        }
        else
        {
          sub_1036A58CC(
            a1: v28,
            a2: (unsigned int)v116,
            a3: HIDWORD(v116),
            a4: (unsigned int)((_DWORD)v117 - (_DWORD)v116),
            a5: (unsigned int)(HIDWORD(v117) - HIDWORD(v116)),
            a6: v22,
            a7: (unsigned int)v116,
            a8: HIDWORD(v116),
            a9: v32);
        }
        v98 = 0u;
        v99 = 0;
        if ( *(_QWORD *)a14 != 0 )
        {
          v35 = *(_QWORD *)(*(_QWORD *)a14 + 8LL) - **(_QWORD **)a14;
          if ( (int)(v35 >> 4) >= 1 )
          {
            v36 = 0;
            v37 = (v35 >> 4) & 0x7FFFFFFF;
            do
            {
              v38 = (__int64 *)(**(_QWORD **)a14 + v36);
              v96 = *v38;
              v39 = v38[1];
              v97 = v39;
              if ( v39 != 0 )
                atomic_fetch_add_explicit((atomic_uint *volatile)(v39 + 8), 1u, memory_order_relaxed);
              sub_1025B42D8(a1: this, a2: &v96, a3: &v98, a4: v34);
              v34 = sub_10001022C(a1: &v97);
              v36 += 16;
              --v37;
            }
            while ( v37 != 0 );
          }
        }
        else
        {
          v40 = *((_QWORD *)a2 + 1);
          v94 = *(_QWORD *)a2;
          v95 = v40;
          if ( v40 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v40 + 8), 1u, memory_order_relaxed);
          sub_1025B42D8(a1: this, a2: &v94, a3: &v98, a4: v34);
          v34 = sub_10001022C(a1: &v95);
        }
        if ( (a10 & 2) != 0 )
        {
          v34 = v98;
          for ( i = (__int64 *)v98.n128_u64[0]; i != (__int64 *)v98.n128_u64[1]; i += 2 )
          {
            v42 = *i;
            v43 = i[1];
            v118[0] = *i;
            v118[1] = v43;
            if ( v43 != 0 )
            {
              atomic_fetch_add_explicit((atomic_uint *volatile)(v43 + 8), 1u, memory_order_relaxed);
              v92 = v42;
              v93 = v118[1];
              if ( v118[1] != 0 )
                atomic_fetch_add_explicit((atomic_uint *volatile)(v118[1] + 8LL), 1u, memory_order_relaxed);
            }
            else
            {
              v92 = v42;
              v93 = 0;
            }
            v44 = sub_102624F68(a1: &v92, a2: 3);
            v45 = sub_10001022C(a1: &v93);
            if ( v44 != 0 )
            {
              v46 = sub_10257670C(a1: v118[0], a2: v45);
              v47 = sub_102576D40(a1: v118[0]);
              v90 = v118[0];
              v91 = v118[1];
              if ( v118[1] != 0 )
                atomic_fetch_add_explicit((atomic_uint *volatile)(v118[1] + 8LL), 1u, memory_order_relaxed);
              LOBYTE(v119[0]) = 0;
              HIDWORD(v68) = a13;
              LODWORD(v68) = 0;
              sub_1025B34BC(
                a1: this,
                a2: &v90,
                a3: v116,
                a4: v117,
                a5: v46,
                a6: &v104,
                a7: a6,
                a8: v47,
                a9,
                a10: v68,
                a11: 0,
                a12: v119,
                a13: 0);
              sub_10001022C(a1: &v91);
            }
            v34 = sub_10001022C(a1: &v118[1]);
          }
        }
        if ( (a10 & 1) != 0 && *(_QWORD *)a7 != 0 && (unsigned int)sub_1020AF64C(a1: v34) != 0 )
        {
          sub_10310D4D0(a1: v118, a2: &this->f08[29], a3: v34);
          v48 = *((_QWORD *)a7 + 1);
          v88 = *(_QWORD *)a7;
          v89 = v48;
          if ( v48 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v48 + 8), 1u, memory_order_relaxed);
          sub_1021B38BC(a1: v28, a2: &v88, a3: v116, a4: v117);
          sub_10001022C(a1: &v89);
          sub_10310D56C(a1: v118);
        }
        if ( (a10 & 4) != 0 )
        {
          v34 = v98;
          for ( j = (__int64 *)v98.n128_u64[0]; j != (__int64 *)v98.n128_u64[1]; j += 2 )
          {
            v50 = *j;
            v51 = j[1];
            v118[0] = *j;
            v118[1] = v51;
            if ( v51 != 0 )
            {
              atomic_fetch_add_explicit((atomic_uint *volatile)(v51 + 8), 1u, memory_order_relaxed);
              v86 = v50;
              v87 = v118[1];
              if ( v118[1] != 0 )
                atomic_fetch_add_explicit((atomic_uint *volatile)(v118[1] + 8LL), 1u, memory_order_relaxed);
            }
            else
            {
              v86 = v50;
              v87 = 0;
            }
            v52 = sub_102624F68(a1: &v86, a2: 2);
            v53 = sub_10001022C(a1: &v87);
            if ( v52 != 0 )
            {
              v54 = sub_10257670C(a1: v118[0], a2: v53);
              v55 = sub_102576D40(a1: v118[0]);
              v84 = v118[0];
              v85 = v118[1];
              if ( v118[1] != 0 )
                atomic_fetch_add_explicit((atomic_uint *volatile)(v118[1] + 8LL), 1u, memory_order_relaxed);
              LOBYTE(v119[0]) = 0;
              HIDWORD(v69) = a13;
              LODWORD(v69) = 0;
              sub_1025B34BC(
                a1: this,
                a2: &v84,
                a3: v116,
                a4: v117,
                a5: v54,
                a6: &v104,
                a7: a6,
                a8: v55,
                a9,
                a10: v69,
                a11: 0,
                a12: v119,
                a13: 0);
              sub_10001022C(a1: &v85);
            }
            v34 = sub_10001022C(a1: &v118[1]);
          }
        }
        if ( (a10 & 8) != 0 && *(_QWORD *)a3 != 0 )
        {
          v56 = HIDWORD(this->f08[6]);
          if ( (unsigned int)sub_1025761A0(a1: v34) != 0 && (unsigned int)sub_102574AA8(a1: *(_QWORD *)a3) != 0 )
          {
            v58 = *((_QWORD *)a3 + 1);
            v82 = *(_QWORD *)a3;
            v83 = v58;
            if ( v58 != 0 )
              atomic_fetch_add_explicit((atomic_uint *volatile)(v58 + 8), 1u, memory_order_relaxed);
            sub_1025B4408(a1: this, a2: &v82, a3: v116, a4: v117, a5: v56, a6: &v104, a7: a6, a8: a9);
            v57 = sub_10001022C(a1: &v83);
          }
          sub_10257537C(a1: v119, a2: *(_QWORD *)a3, a3: v57);
          for ( k = v119[0]; v119[0] != 0; k = v119[0] )
          {
            if ( k == *(_QWORD *)a2 )
              break;
            if ( (unsigned int)sub_1025761A0(a1: v59) != 0 )
            {
              v80 = v119[0];
              v81 = v119[1];
              if ( v119[1] != 0 )
                atomic_fetch_add_explicit((atomic_uint *volatile)(v119[1] + 8LL), 1u, memory_order_relaxed);
              v56 = (unsigned int)((int)v56 / 2);
              sub_1025B4408(a1: this, a2: &v80, a3: v116, a4: v117, a5: v56, a6: &v104, a7: a6, a8: a9);
              v61 = sub_10001022C(a1: &v81);
            }
            sub_10257537C(a1: &v79, a2: v119[0], a3: v61);
            v62 = v79;
            v79 = 0u;
            v63 = *(_OWORD *)v119;
            *(_OWORD *)v119 = v62;
            *(_OWORD *)v118 = v63;
            sub_10001022C(a1: &v118[1]);
            v59 = sub_10001022C(a1: (char *)&v79 + 8);
          }
          v34 = sub_10001022C(a1: &v119[1]);
        }
        if ( (a10 & 0x10) != 0 )
        {
          v64 = *((_QWORD *)a2 + 1);
          v77 = *(_QWORD *)a2;
          v78 = v64;
          if ( v64 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v64 + 8), 1u, memory_order_relaxed);
          sub_1025A8E80(a1: v118, a2: &v77, a3: v34);
          v65 = sub_10001022C(a1: &v78);
          v119[1] = 0;
          v119[0] = 0;
          while ( (unsigned int)sub_1025A904C(a1: v118, a2: v119, a3: v65) != 0 )
          {
            if ( (unsigned int)sub_102574AA8(a1: v119[0]) != 0
              && (unsigned int)sub_1025770A8(a1: v119[0]) != 0
              && (unsigned int)sub_1025770E0(a1: v119[0], a2: 2) != 0 )
            {
              sub_103689F4C(a1: &v79);
              if ( (_QWORD)v79 != 0 )
              {
                sub_10368A83C(a1: v79, a2: v28);
                sub_102218D08(a1: v75);
                sub_102218D08(a1: &v76);
                sub_102218D08(a1: (char *)&v76 + 4);
                sub_1025770B8(a1: v119[0], a2: v75);
                sub_1036A142C(a1: v79, a2: &v116, a3: v75, a4: 0);
                HIDWORD(v70) = (int)sub_10257670C(a1: v119[0], a2: v66) / 2;
                LODWORD(v70) = 2;
                sub_1036A68C4(
                  a1: v28,
                  a2: (unsigned int)v116,
                  a3: HIDWORD(v116),
                  a4: (unsigned int)((_DWORD)v117 - (_DWORD)v116),
                  a5: (unsigned int)(HIDWORD(v117) - HIDWORD(v116)),
                  a6: v79,
                  a7: (unsigned int)v116,
                  a8: HIDWORD(v116),
                  a9: v70,
                  a10: 0);
              }
              v65 = sub_10001022C(a1: (char *)&v79 + 8);
            }
          }
          sub_10001022C(a1: &v119[1]);
          dropbox::lifecycle::LifecycleObjectsFactoryImpl::~LifecycleObjectsFactoryImpl(this: (dropbox::lifecycle::LifecycleObjectsFactoryImpl *)v118);
        }
        sub_103688750(a1: v28, a2: (unsigned int)v116, a3: HIDWORD(v116), a4: v34);
        v118[0] = &v98;
        sub_100209428(a1: v118);
        sub_103690C1C(a1: &v104);
      }
    }
  }
  sub_10001022C(a1: &v113);
}
