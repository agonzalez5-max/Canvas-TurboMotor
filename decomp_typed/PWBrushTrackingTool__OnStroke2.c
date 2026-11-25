// PWBrushTrackingTool__OnStroke2 @ 0x1028ef000
double __fastcall PWBrushTrackingTool__OnStroke2(PWBrushTrackingTool *this, __int64 *a2)
{
  __int64 v3; // x8
  __int64 v4; // x8
  __int64 v5; // x8
  __int64 v6; // x8
  __int64 v7; // x8
  __int64 v8; // x8
  __int128 v9; // q0
  __int128 v10; // q2
  __int128 v11; // q2
  __int128 v12; // q1
  __int128 v13; // q3
  int v14; // w8
  double result; // d0
  __int128 v16; // [xsp+0h] [xbp-110h] BYREF
  __int64 v17; // [xsp+10h] [xbp-100h]
  __int64 a2a; // [xsp+18h] [xbp-F8h] BYREF
  _QWORD v19[2]; // [xsp+20h] [xbp-F0h] BYREF
  _QWORD v20[2]; // [xsp+30h] [xbp-E0h] BYREF
  _QWORD v21[2]; // [xsp+40h] [xbp-D0h] BYREF
  _QWORD v22[2]; // [xsp+50h] [xbp-C0h] BYREF
  _QWORD v23[2]; // [xsp+60h] [xbp-B0h] BYREF
  __int64 v24; // [xsp+70h] [xbp-A0h] BYREF
  __int128 v25; // [xsp+78h] [xbp-98h]
  __int128 v26; // [xsp+88h] [xbp-88h]
  __int128 v27; // [xsp+98h] [xbp-78h]
  __int128 v28; // [xsp+A8h] [xbp-68h]
  __int128 v29; // [xsp+B8h] [xbp-58h]
  __int128 v30; // [xsp+C8h] [xbp-48h]
  __int128 v31; // [xsp+D8h] [xbp-38h]
  __int64 v32; // [xsp+E8h] [xbp-28h]

  if ( *((_DWORD *)a2 + 48) == 0 )
  {
    v3 = a2[1];
    a2a = *a2;
    v19[0] = v3;
    if ( v3 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v3 + 8), 1u, memory_order_relaxed);
    v4 = a2[3];
    v19[1] = a2[2];
    v20[0] = v4;
    if ( v4 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v4 + 8), 1u, memory_order_relaxed);
    v5 = a2[5];
    v20[1] = a2[4];
    v21[0] = v5;
    if ( v5 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v5 + 8), 1u, memory_order_relaxed);
    v6 = a2[7];
    v21[1] = a2[6];
    v22[0] = v6;
    if ( v6 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v6 + 8), 1u, memory_order_relaxed);
    v7 = a2[9];
    v22[1] = a2[8];
    v23[0] = v7;
    if ( v7 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v7 + 8), 1u, memory_order_relaxed);
    v8 = a2[11];
    v23[1] = a2[10];
    v24 = v8;
    if ( v8 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v8 + 8), 1u, memory_order_relaxed);
    v9 = *((_OWORD *)a2 + 10);
    v10 = *((_OWORD *)a2 + 12);
    v30 = *((_OWORD *)a2 + 11);
    v31 = v10;
    v11 = *((_OWORD *)a2 + 7);
    v25 = *((_OWORD *)a2 + 6);
    v12 = *((_OWORD *)a2 + 8);
    v13 = *((_OWORD *)a2 + 9);
    v26 = v11;
    v27 = v12;
    v32 = a2[26];
    v14 = *((_DWORD *)a2 + 46);
    v28 = v13;
    v29 = v9;
    if ( (v14 & 0xFFFFFFFE) == 2 || v14 == 4 && this->m_state438 != 0 )
    {
      if ( this->m_state434 != 0 )
      {
        v16 = *((_OWORD *)a2 + 6);
        v17 = a2[20];
        sub_1028EE37C(a1: &this->m_tracking, a2: &v16);
      }
      else
      {
        sub_1028EE2E4(a1: &v16, a2: &this->m_tracking);
        *(_QWORD *)&v29 = sub_1024A9958(a1: v16, a2: *(double *)&v29);
        sub_10001022C(a1: (char *)&v16 + 8);
      }
    }
    PWBrushTool__OnEvent2((PWBrushTool *)this, a2: &a2a);
    sub_10001022C(a1: &v24);
    sub_10001022C(a1: v23);
    sub_10001022C(a1: v22);
    sub_10001022C(a1: v21);
    sub_10001022C(a1: v20);
    *(_QWORD *)&result = sub_10001022C(a1: v19).n128_u64[0];
  }
  return result;
}
