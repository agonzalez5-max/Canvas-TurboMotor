// PWBrushDraw__DrawStroke @ 0x1024a3e68
__int64 __fastcall PWBrushDraw__DrawStroke(PWBrushDraw *this, void *a2, __int64 *a3, void *a4)
{
  PWBrushOffscreenSet *m_offscreenSet; // x0
  __int64 v9; // x8
  PWBrushOffscreenSet *v10; // x0
  __int64 v11; // x8
  __int64 v12; // x1
  __int64 v13; // x20
  __int128 v15; // [xsp+0h] [xbp-90h] BYREF
  _QWORD v16[2]; // [xsp+10h] [xbp-80h] BYREF
  __int64 v17; // [xsp+20h] [xbp-70h] BYREF
  __int64 v18; // [xsp+28h] [xbp-68h] BYREF
  __int128 a2a; // [xsp+30h] [xbp-60h] BYREF
  __int64 v20; // [xsp+40h] [xbp-50h] BYREF
  _QWORD v21[2]; // [xsp+48h] [xbp-48h] BYREF
  __int64 v22; // [xsp+58h] [xbp-38h] BYREF

  if ( a2 == nullptr )
    return 0;
  this->m_flag256 = *((_DWORD *)a3 + 16);
  PWBrushDraw__Setup(this);
  m_offscreenSet = this->m_offscreenSet;
  if ( m_offscreenSet == nullptr )
    return 0;
  v9 = a3[1];
  v21[1] = *a3;
  v22 = v9;
  if ( v9 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v9 + 8), 1u, memory_order_relaxed);
  sub_1024AC87C(a1: (__int64)m_offscreenSet);
  sub_10001022C(a1: &v22);
  v10 = this->m_offscreenSet;
  v11 = a3[3];
  v20 = a3[2];
  v21[0] = v11;
  if ( v11 != 0 )
    atomic_fetch_add_explicit((atomic_uint *volatile)(v11 + 8), 1u, memory_order_relaxed);
  PWBrushOffscreenSet__SetA(this: v10, a2: (__int64)&v20, a3: a3[5]);
  sub_10001022C(a1: v21);
  *(_QWORD *)&this->origin_x = a3[4];
  a2a = *((_OWORD *)a3 + 3);
  sub_1024AC2DC(result: &this->m_offscreenSet->vptr, a2: 0, a3: &v17);
  if ( v17 != 0
    && (v16[0] = sub_10368A964(a1: v17), v16[1] = v12, (unsigned int)sub_10221B560(a1: &a2a, a2: v16) != 0)
    && (PWBrushOffscreenSet__SetRect(this: this->m_offscreenSet, a2: &a2a),
        *(_OWORD *)&this->base_08 = a2a,
        sub_10221B278(a1: &this->base_08, a2: (unsigned int)this->origin_x, a3: (unsigned int)this->origin_y),
        v15 = *((_OWORD *)a2 + 5),
        (unsigned int)sub_10221B560(a1: &this->base_08, a2: &v15) != 0)
    && (PWBrushDraw__ExecuteDraw(this, a2, a3: a3[4], a4: 0, a5: 0, a6: 0, a7: 1, a8: 0), this->m_brushStyle != nullptr) )
  {
    if ( this->m_flag192 != 0
      || this->m_flag208 != 0
      || (*(unsigned int (__fastcall **)(void *, PWBrushDraw *))(*(_QWORD *)a2 + 224LL))(a1: a2, a2: this) == 0 )
    {
      v13 = 0;
      *(_DWORD *)a4 = 0;
    }
    else
    {
      v13 = 1;
    }
  }
  else
  {
    v13 = 0;
  }
  sub_10001022C(a1: &v18);
  return v13;
}
