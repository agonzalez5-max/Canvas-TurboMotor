// PWBrushTrackingTool__OnStroke @ 0x1028eed5c
double __fastcall PWBrushTrackingTool__OnStroke(PWBrushTrackingTool *this, void *a2, void *a3)
{
  __int64 v6; // x8
  __int64 v7; // x8
  __int64 v8; // x8
  __int64 v9; // x8
  __int64 v10; // x8
  __int64 v11; // x8
  __int128 v12; // q1
  __int128 v13; // q1
  __int128 v14; // q1
  __int64 v15; // x0
  __int64 v16; // x0
  int m_state438; // w8
  int v18; // w9
  _BOOL4 v20; // w8
  int v21; // w9
  double result; // d0
  __int64 v23; // [xsp+0h] [xbp-140h] BYREF
  __int64 v24; // [xsp+8h] [xbp-138h] BYREF
  __int128 v25; // [xsp+10h] [xbp-130h] BYREF
  __int64 v26; // [xsp+20h] [xbp-120h]
  int v27; // [xsp+30h] [xbp-110h] BYREF
  int v28; // [xsp+34h] [xbp-10Ch] BYREF
  __int64 a2a; // [xsp+38h] [xbp-108h] BYREF
  _QWORD v30[2]; // [xsp+40h] [xbp-100h] BYREF
  _QWORD v31[2]; // [xsp+50h] [xbp-F0h] BYREF
  _QWORD v32[2]; // [xsp+60h] [xbp-E0h] BYREF
  _QWORD v33[2]; // [xsp+70h] [xbp-D0h] BYREF
  _QWORD v34[2]; // [xsp+80h] [xbp-C0h] BYREF
  _QWORD v35[9]; // [xsp+90h] [xbp-B0h] BYREF
  __int128 v36; // [xsp+D8h] [xbp-68h]
  __int128 v37; // [xsp+E8h] [xbp-58h]
  __int128 v38; // [xsp+F8h] [xbp-48h]
  __int64 v39; // [xsp+108h] [xbp-38h]

  v6 = *((_QWORD *)a2 + 1);
  a2a = *(_QWORD *)a2;
  v30[0] = v6;
  if ( v6 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v6 + 8), 1u, memory_order_relaxed);
  v7 = *((_QWORD *)a2 + 3);
  v30[1] = *((_QWORD *)a2 + 2);
  v31[0] = v7;
  if ( v7 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v7 + 8), 1u, memory_order_relaxed);
  v8 = *((_QWORD *)a2 + 5);
  v31[1] = *((_QWORD *)a2 + 4);
  v32[0] = v8;
  if ( v8 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v8 + 8), 1u, memory_order_relaxed);
  v9 = *((_QWORD *)a2 + 7);
  v32[1] = *((_QWORD *)a2 + 6);
  v33[0] = v9;
  if ( v9 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v9 + 8), 1u, memory_order_relaxed);
  v10 = *((_QWORD *)a2 + 9);
  v33[1] = *((_QWORD *)a2 + 8);
  v34[0] = v10;
  if ( v10 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v10 + 8), 1u, memory_order_relaxed);
  v11 = *((_QWORD *)a2 + 11);
  v34[1] = *((_QWORD *)a2 + 10);
  v35[0] = v11;
  if ( v11 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v11 + 8), 1u, memory_order_relaxed);
  v12 = *((_OWORD *)a2 + 11);
  v36 = *((_OWORD *)a2 + 10);
  v37 = v12;
  v38 = *((_OWORD *)a2 + 12);
  v39 = *((_QWORD *)a2 + 26);
  v13 = *((_OWORD *)a2 + 7);
  *(_OWORD *)&v35[1] = *((_OWORD *)a2 + 6);
  *(_OWORD *)&v35[3] = v13;
  v14 = *((_OWORD *)a2 + 9);
  *(_OWORD *)&v35[5] = *((_OWORD *)a2 + 8);
  *(_OWORD *)&v35[7] = v14;
  v15 = sub_10214DC18(a1: &unk_104CB31A8);
  v16 = sub_1021B0540(a1: &this->m_dispatcher, a2: v15);
  this->m_state438 = 0;
  if ( (unsigned int)sub_102194C08(a1: v16) == 3 && (unsigned int)sub_102194D14() == 3 )
    this->m_state438 = sub_102E2A5F8(a1: a2a) == 0;
  m_state438 = this->m_state438;
  v18 = *((_DWORD *)a2 + 46);
  if ( m_state438 != 0 || v18 != 4 )
  {
    v20 = m_state438 != 0 && v18 == 4;
    if ( (v18 & 0xFFFFFFFE) == 2 || v20 )
    {
      v27 = 0;
      sub_10131AA14(a1: *(_QWORD *)a2, a2: 9520, a3: &v27);
      if ( v27 != 0 )
      {
        v28 = 0;
        this->m_state434 = 0;
      }
      else
      {
        LODWORD(v25) = 0;
        sub_10131AA14(a1: *(_QWORD *)a2, a2: 9501, a3: &v25);
        if ( (_DWORD)v25 != 0 )
          v21 = 2;
        else
          v21 = 1;
        v28 = v21;
        this->m_state434 = 1;
      }
      sub_1028EE370(a1: &this->m_tracking, a2: &v28);
      v25 = *((_OWORD *)a2 + 6);
      v26 = *((_QWORD *)a2 + 20);
      sub_1028EE37C(a1: &this->m_tracking, a2: &v25);
      if ( this->m_state434 == 0 )
      {
        sub_1028EE2E4(a1: &v23, a2: &this->m_tracking);
        *(_QWORD *)&v36 = sub_1024A9958(a1: v23, a2: *(double *)&v36);
        sub_10001022C(a1: &v24);
      }
    }
    PWBrushTool__OnEvent((PWBrushTool *)this, a2: &a2a, a3);
  }
  sub_10001022C(a1: v35);
  sub_10001022C(a1: v34);
  sub_10001022C(a1: v33);
  sub_10001022C(a1: v32);
  sub_10001022C(a1: v31);
  *(_QWORD *)&result = sub_10001022C(a1: v30).n128_u64[0];
  return result;
}
