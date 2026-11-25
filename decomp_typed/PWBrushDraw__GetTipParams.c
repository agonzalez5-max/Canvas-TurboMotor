// PWBrushDraw__GetTipParams @ 0x1024a2b24
__int64 __fastcall PWBrushDraw__GetTipParams(PWBrushDraw *this, __int64 a2, int a3, void *a4)
{
  PWBrushStyle *m_brushStyle; // x0
  atomic_uint *m_brushStyleCtrl; // x9
  __int128 v9; // q0
  __int128 v10; // q1
  __int64 v11; // d1
  __int64 result; // x0
  __int128 v13; // [xsp+0h] [xbp-50h] BYREF
  __int128 v14; // [xsp+10h] [xbp-40h] BYREF
  __int128 v15; // [xsp+20h] [xbp-30h] BYREF

  *(_DWORD *)a4 = 0;
  m_brushStyle = this->m_brushStyle;
  m_brushStyleCtrl = (atomic_uint *)this->m_brushStyleCtrl;
  *(_QWORD *)&v14 = m_brushStyle;
  *((_QWORD *)&v14 + 1) = m_brushStyleCtrl;
  if ( m_brushStyleCtrl != nullptr )
    atomic_fetch_add_explicit(m_brushStyleCtrl + 2, 1u, memory_order_relaxed);
  if ( a3 != 0 )
  {
    sub_1024C1BE0(a1: &v13, a2: this->m_brushStyle);
    v9 = v13;
    v10 = v14;
    v13 = 0u;
    v14 = v9;
    v15 = v10;
    sub_10001022C(a1: (char *)&v15 + 8);
    sub_10001022C(a1: (char *)&v13 + 8);
    m_brushStyle = (PWBrushStyle *)v14;
  }
  if ( m_brushStyle != nullptr )
  {
    sub_1024C465C(a1: m_brushStyle, a2, a3: &v15, a4: &v13);
    v11 = v13;
    *(_QWORD *)(a2 + 56) = v15;
    *(_QWORD *)(a2 + 64) = v11;
    if ( (*(_BYTE *)(v14 + 129) & 2) != 0 )
      *(_DWORD *)a4 = 1;
  }
  sub_10001022C(a1: (char *)&v14 + 8);
  return result;
}
