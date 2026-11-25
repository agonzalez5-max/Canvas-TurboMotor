// PWBrushDraw__SetupAndDraw @ 0x1024a06b4
__int64 __fastcall PWBrushDraw__SetupAndDraw(PWBrushDraw *this, __int64 a2, __int64 a3)
{
  __int64 result; // x0
  __int64 v7; // x8
  PWBrushOffscreenSet *m_offscreenSet; // x0
  __int64 v9; // x8
  __int64 v10; // [xsp+0h] [xbp-40h] BYREF
  _QWORD v11[2]; // [xsp+8h] [xbp-38h] BYREF
  __int64 v12; // [xsp+18h] [xbp-28h] BYREF

  this->m_flag256 = *(_DWORD *)(a3 + 64);
  PWBrushDraw__Setup(this);
  result = (__int64)this->m_offscreenSet;
  if ( result != 0 )
  {
    v7 = *(_QWORD *)(a3 + 8);
    v11[1] = *(_QWORD *)a3;
    v12 = v7;
    if ( v7 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v7 + 8), 1u, memory_order_relaxed);
    sub_1024AC87C(a1: result);
    sub_10001022C(a1: &v12);
    m_offscreenSet = this->m_offscreenSet;
    v9 = *(_QWORD *)(a3 + 24);
    v10 = *(_QWORD *)(a3 + 16);
    v11[0] = v9;
    if ( v9 != 0 )
      atomic_fetch_add_explicit((atomic_uint *volatile)(v9 + 8), 1u, memory_order_relaxed);
    PWBrushOffscreenSet__SetA(this: m_offscreenSet, a2: (__int64)&v10, a3: *(_QWORD *)(a3 + 40));
    sub_10001022C(a1: v11);
    PWBrushDraw__DrawCore(
      this,
      (void *)a2,
      a3: (void *)(a3 + 48),
      a4: (void *)(a3 + 32),
      a5: 1,
      a6: *(double *)(a3 + 72));
    return PWBrushOffscreenSet__Commit(this: this->m_offscreenSet);
  }
  return result;
}
