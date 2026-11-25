// PWBrushDraw__InitFromStroke @ 0x1024a39a4
__int64 __fastcall PWBrushDraw__InitFromStroke(PWBrushDraw *this, void *a2, __int64 *a3)
{
  PWBrushDraw *v5; // x19
  __int64 v6; // x1
  __int64 m_offscreenSet; // x0
  __int64 v8; // x8
  PWBrushOffscreenSet *v9; // x0
  __int64 v10; // x8
  __n128 v11; // q0
  __int64 v12; // x21
  __int64 v14; // [xsp+0h] [xbp-80h] BYREF
  __int64 v15; // [xsp+8h] [xbp-78h] BYREF
  __int64 v16; // [xsp+10h] [xbp-70h] BYREF
  _QWORD v17[2]; // [xsp+18h] [xbp-68h] BYREF
  __int64 v18; // [xsp+28h] [xbp-58h] BYREF
  __int128 v19; // [xsp+30h] [xbp-50h] BYREF
  _QWORD v20[2]; // [xsp+40h] [xbp-40h] BYREF
  __int128 a2a; // [xsp+50h] [xbp-30h] BYREF

  if ( a2 != nullptr )
  {
    v5 = this;
    this->m_flag256 = *((_DWORD *)a3 + 16);
    *(_QWORD *)&this->origin_x = a3[4];
    this->m_f212 = 0;
    a2a = *((_OWORD *)a3 + 3);
    v20[0] = sub_10368A964(a1: *a3);
    v20[1] = v6;
    this = (PWBrushDraw *)sub_10221B560(a1: &a2a, a2: v20);
    if ( (_DWORD)this != 0 )
    {
      *(_OWORD *)&v5->base_08 = a2a;
      sub_10221B278(a1: &v5->base_08, a2: (unsigned int)v5->origin_x, a3: (unsigned int)v5->origin_y);
      v19 = *((_OWORD *)a2 + 5);
      this = (PWBrushDraw *)sub_10221B560(a1: &v5->base_08, a2: &v19);
      if ( (_DWORD)this != 0 )
      {
        PWBrushDraw__Setup(this: v5);
        this = (PWBrushDraw *)v5->m_offscreenSet;
        if ( this != nullptr )
        {
          PWBrushOffscreenSet__SetRect((PWBrushOffscreenSet *)this, a2: &a2a);
          m_offscreenSet = (__int64)v5->m_offscreenSet;
          v8 = a3[1];
          v17[1] = *a3;
          v18 = v8;
          if ( v8 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v8 + 8), 1u, memory_order_relaxed);
          sub_1024AC87C(a1: m_offscreenSet);
          sub_10001022C(a1: &v18);
          v9 = v5->m_offscreenSet;
          v10 = a3[3];
          v16 = a3[2];
          v17[0] = v10;
          if ( v10 != 0 )
            atomic_fetch_add_explicit((atomic_uint *volatile)(v10 + 8), 1u, memory_order_relaxed);
          PWBrushOffscreenSet__SetA(this: v9, a2: (__int64)&v16, a3: a3[5]);
          sub_10001022C(a1: v17);
          this = (PWBrushDraw *)sub_1024A3BF0(a1: v5, a2, a3: a3[4]);
          if ( v5->m_f88 != nullptr )
          {
            sub_1024ACA3C(a1: v5->m_offscreenSet, a2: 0, a3: 0, a4: 0, a5: 0, a6: 0, a7: 0);
            sub_1024A1A74(a1: v5, a2: 1, a3: 0);
            v12 = v5->m_f304[0];
            if ( v12 != 0 )
            {
              sub_1024AC43C(result: (__int64)v5->m_offscreenSet, a2: 0, a3: &v14);
              sub_10250F3B8(a1: v12, a2: &v14, a3: a2a, a4: *((_QWORD *)&a2a + 1));
              v11 = sub_10001022C(a1: &v15);
            }
            (*(void (__fastcall **)(void *, PWBrushDraw *, __n128))(*(_QWORD *)a2 + 232LL))(a1: a2, a2: v5, a3: v11);
            sub_1024A1B5C(a1: v5, a2: (unsigned int)v5->m_flag616);
            sub_1024A1EBC(a1: v5, a2: &a2a);
            sub_1024A2004(a1: v5, a2: a2a, a3: *((_QWORD *)&a2a + 1), a4: 1);
            return PWBrushOffscreenSet__Commit(this: v5->m_offscreenSet);
          }
        }
      }
    }
  }
  return (__int64)this;
}
