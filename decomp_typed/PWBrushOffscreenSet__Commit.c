// PWBrushOffscreenSet__Commit @ 0x1024ac928
__int64 __fastcall PWBrushOffscreenSet__Commit(PWBrushOffscreenSet *this)
{
  __int64 *v2; // x21
  __int128 v3; // q0
  __int128 v4; // q0
  __int128 v5; // q0
  __int128 v6; // q0
  __int128 v7; // q0
  __int128 v8; // q0
  __int128 v9; // q0
  __int128 v10; // q0
  __int128 v11; // q0
  __int64 result; // x0
  __int128 v18; // [xsp+0h] [xbp-30h] BYREF

  v2 = &this->slots[44];
  v3 = *(_OWORD *)this->slots;
  *(_OWORD *)this->slots = 0u;
  *((_QWORD *)&v18 + 1) = *((_QWORD *)&v3 + 1);
  sub_10001022C(a1: (char *)&v18 + 8);
  v4 = *(_OWORD *)&this->slots[2];
  *(_OWORD *)&this->slots[2] = 0u;
  *((_QWORD *)&v18 + 1) = *((_QWORD *)&v4 + 1);
  sub_10001022C(a1: (char *)&v18 + 8);
  v5 = *(_OWORD *)&this->slots[4];
  *(_OWORD *)&this->slots[4] = 0u;
  *((_QWORD *)&v18 + 1) = *((_QWORD *)&v5 + 1);
  sub_10001022C(a1: (char *)&v18 + 8);
  v6 = *(_OWORD *)&this->slots[6];
  *(_OWORD *)&this->slots[6] = 0u;
  *((_QWORD *)&v18 + 1) = *((_QWORD *)&v6 + 1);
  sub_10001022C(a1: (char *)&v18 + 8);
  v7 = *(_OWORD *)&this->slots[8];
  *(_OWORD *)&this->slots[8] = 0u;
  *((_QWORD *)&v18 + 1) = *((_QWORD *)&v7 + 1);
  sub_10001022C(a1: (char *)&v18 + 8);
  v8 = *((_OWORD *)v2 + 1);
  *((_OWORD *)v2 + 1) = 0u;
  *((_QWORD *)&v18 + 1) = *((_QWORD *)&v8 + 1);
  sub_10001022C(a1: (char *)&v18 + 8);
  v9 = *((_OWORD *)v2 + 2);
  *((_OWORD *)v2 + 2) = 0u;
  *((_QWORD *)&v18 + 1) = *((_QWORD *)&v9 + 1);
  sub_10001022C(a1: (char *)&v18 + 8);
  v10 = *(_OWORD *)&this->f1C0;
  *(_OWORD *)&this->f1C0 = 0u;
  *((_QWORD *)&v18 + 1) = *((_QWORD *)&v10 + 1);
  sub_10001022C(a1: (char *)&v18 + 8);
  v11 = *(_OWORD *)v2;
  *(_OWORD *)v2 = 0u;
  *((_QWORD *)&v18 + 1) = *((_QWORD *)&v11 + 1);
  sub_10001022C(a1: (char *)&v18 + 8);
  __asm { FMOV V0.2D, #1.0 }
  *(_OWORD *)&this->scale_x = _Q0;
  return result;
}
