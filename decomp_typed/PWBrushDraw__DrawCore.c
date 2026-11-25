// PWBrushDraw__DrawCore @ 0x1024a0874
void __fastcall PWBrushDraw__DrawCore(PWBrushDraw *this, void *a2, void *a3, void *a4, __int64 a5, double a6)
{
  PWBrushOffscreenSet *m_offscreenSet; // x0
  __int64 v13; // x1
  __int64 v14; // x0
  double v15; // d0
  int v16; // w8
  PWBrushStyle *m_brushStyle; // x0
  int m_flag208; // w23
  _BOOL8 v19; // x22
  _BOOL8 v20; // x22
  __int64 v21; // x22
  __n128 v22; // q0
  __int64 v23; // x0
  __int64 v24; // x1
  __int64 v25; // [xsp+0h] [xbp-C0h] BYREF
  __int64 v26; // [xsp+8h] [xbp-B8h] BYREF
  __int128 v27; // [xsp+10h] [xbp-B0h] BYREF
  __int64 v28; // [xsp+20h] [xbp-A0h] BYREF
  __int64 v29; // [xsp+28h] [xbp-98h] BYREF
  __int128 v30; // [xsp+30h] [xbp-90h] BYREF
  __int128 a2a; // [xsp+40h] [xbp-80h] BYREF
  _QWORD v32[2]; // [xsp+50h] [xbp-70h] BYREF
  __int64 v33; // [xsp+60h] [xbp-60h] BYREF
  __int64 v34; // [xsp+68h] [xbp-58h] BYREF

  if ( a2 != nullptr )
  {
    m_offscreenSet = this->m_offscreenSet;
    if ( m_offscreenSet != nullptr )
    {
      *(_QWORD *)&this->origin_x = *(_QWORD *)a4;
      this->m_f212 = 0;
      sub_1024AC2DC(result: m_offscreenSet, a2: 0, a3: &v33);
      if ( v33 == 0
        || (v32[0] = sub_10368A964(a1: v33),
            v32[1] = v13,
            a2a = *(_OWORD *)a3,
            (unsigned int)sub_10221B560(a1: &a2a, a2: v32) == 0)
        || (PWBrushOffscreenSet__SetRect(this: this->m_offscreenSet, a2: &a2a),
            *(_OWORD *)&this->base_08 = a2a,
            sub_10221B278(a1: &this->base_08, a2: (unsigned int)this->origin_x, a3: (unsigned int)this->origin_y),
            v30 = *((_OWORD *)a2 + 5),
            (unsigned int)sub_10221B560(a1: &this->base_08, a2: &v30) == 0) )
      {
LABEL_31:
        sub_10001022C(a1: &v34);
        return;
      }
      (*(void (__fastcall **)(__int64 *__return_ptr, void *))(*(_QWORD *)a2 + 152LL))(a1: &v28, a2);
      if ( v28 == 0 )
      {
LABEL_16:
        PWBrushDraw__ExecuteDraw(this, a2, a3: *(_QWORD *)a4, a4: 0, a5: 0, a6: 0, a7: 1, a8: 0);
        m_brushStyle = this->m_brushStyle;
        if ( m_brushStyle != nullptr )
        {
          m_flag208 = this->m_flag208;
          sub_1024C1BE0(a1: &v27, a2: m_brushStyle);
          v19 = v27 != 0;
          sub_10001022C(a1: (char *)&v27 + 8);
          sub_1024ACA3C(
            a1: this->m_offscreenSet,
            a2: (unsigned int)this->m_f196,
            a3: v19,
            a4: LODWORD(this->m_f200),
            a5: (unsigned int)this->m_flag192,
            a6: m_flag208 & 0x100,
            a7: 0);
          sub_1024AC310(a1: &v27, a2: this->m_offscreenSet, a3: 0);
          v20 = v27 == 0;
          sub_10001022C(a1: (char *)&v27 + 8);
          if ( (unsigned int)sub_1024A1A74(a1: this, a2: v20, a3: 0) != 0 )
          {
            if ( this->m_f212 != 0
              && ((v21 = this->m_f304[0]) == 0
               || (sub_1024AC43C(result: (__int64)this->m_offscreenSet, a2: 0, a3: &v25),
                   sub_10250F3B8(a1: v21, a2: &v25, a3: a2a, a4: *((_QWORD *)&a2a + 1)),
                   v22 = sub_10001022C(a1: &v26),
                   sub_10250F45C(a1: this->m_f304[0], a2: 0, a3: v22),
                   this->m_f212 != 0)) )
            {
              (*(void (__fastcall **)(void *, PWBrushDraw *))(*(_QWORD *)a2 + 216LL))(a1: a2, a2: this);
              v27 = *(_OWORD *)&this->base_08;
              sub_10221B278(a1: &v27, a2: (unsigned int)-this->origin_x, a3: (unsigned int)-this->origin_y);
            }
            else
            {
              (*(void (__fastcall **)(void *, PWBrushDraw *))(*(_QWORD *)a2 + 208LL))(a1: a2, a2: this);
              v23 = this->m_f320[0];
              if ( v23 != 0 )
              {
                *(_QWORD *)&v27 = sub_1024A77C8(a1: v23, a2: 0);
                *((_QWORD *)&v27 + 1) = v24;
              }
              sub_10221B324(a1: &v27, a2: (unsigned int)this->m_dim_w);
            }
            sub_1024A262C(a1: this, a2: &v27);
            if ( (this->m_flag208 & 1) != 0 )
              sub_1024A7D44(a1: this->m_f320[0], a2: &v27);
            sub_1024A1E04(a1: this, a2: &v27);
            sub_1024A2004(a1: this, a2: v27, a3: *((_QWORD *)&v27 + 1), a4: a5);
            if ( this->m_f576[0] != 0 )
              sub_1024A02A8();
          }
          else
          {
            sub_1024A2004(a1: this, a2: a2a, a3: *((_QWORD *)&a2a + 1), a4: a5);
          }
        }
        sub_10001022C(a1: &v29);
        goto LABEL_31;
      }
      v14 = sub_1024C2828();
      v15 = sub_1025F6F64(a1: v14);
      if ( a6 <= 0.00000001 || a6 >= 0.99999999 || (v15 = v15 / a6) <= 1.0 )
      {
        v16 = 1;
        if ( v15 > 0.00000001 && v15 < 0.99999999 )
        {
          v16 = (int)(1.0 / v15 + dbl_1042E4500[1.0 / v15 < 0.0]);
LABEL_15:
          this->m_scale_x = v15;
          this->m_dim_w = v16;
          this->m_scale_y = 1.0;
          this->m_dim_h = 1;
          sub_1024AC918(a1: this->m_offscreenSet);
          goto LABEL_16;
        }
      }
      else
      {
        v16 = 1;
      }
      v15 = 1.0;
      goto LABEL_15;
    }
  }
}
