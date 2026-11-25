// PWBrushDraw__Draw @ 0x1024a2cd0
__int64 __fastcall PWBrushDraw__Draw(PWBrushDraw *this, __int64 a2, __int64 a3, __int64 a4, __int64 a5, __int64 a6)
{
  int v7; // w23
  int v8; // w21
  PWBrushStyle *m_brushStyle; // x8
  atomic_uint *m_brushStyleCtrl; // x9
  __int128 v14; // q0
  __int128 v15; // q1
  __int64 result; // x0
  __int128 v17; // [xsp+0h] [xbp-70h] BYREF
  __int128 v18; // [xsp+10h] [xbp-60h] BYREF
  __int128 v19; // [xsp+20h] [xbp-50h] BYREF

  v7 = a5;
  v8 = a4;
  m_brushStyle = this->m_brushStyle;
  m_brushStyleCtrl = (atomic_uint *)this->m_brushStyleCtrl;
  *(_QWORD *)&v18 = m_brushStyle;
  *((_QWORD *)&v18 + 1) = m_brushStyleCtrl;
  if ( m_brushStyleCtrl != nullptr )
    atomic_fetch_add_explicit(m_brushStyleCtrl + 2, 1u, memory_order_relaxed);
  if ( (_DWORD)a3 != 0 )
  {
    sub_1024C1BE0(a1: &v17, a2: this->m_brushStyle);
    v14 = v17;
    v15 = v18;
    v17 = 0u;
    v18 = v14;
    v19 = v15;
    sub_10001022C(a1: (char *)&v19 + 8);
    sub_10001022C(a1: (char *)&v17 + 8);
    m_brushStyle = (PWBrushStyle *)v18;
  }
  if ( m_brushStyle != nullptr )
  {
    if ( (m_brushStyle->flags & 0x20) != 0 )
      PWBrushDraw__DrawWaterEdge(this, a2, a3, a4: v8, a5: a6);
    else
      PWBrushDraw__DrawNormal(this, (void *)a2, a3, a4: v8, a5: v7, a6);
    if ( this->m_f576[0] != 0 )
      sub_1024A02A8();
  }
  sub_10001022C(a1: (char *)&v18 + 8);
  return result;
}
