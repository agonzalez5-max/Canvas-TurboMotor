// label: PWBrushDraw_vfunc7
// addr: 0x1024a36ec
// vfunc_source: decompile
__int64 __fastcall sub_1024A36EC(__int64 a1, double *a2)
{
  double v4; // d8
  double v5; // d9
  int v6; // w22
  char v7; // w21
  double v8; // d10
  double v9; // d11
  double v10; // d0
  double v11; // d9
  double v12; // d12
  int v13; // w8
  unsigned int v14; // w20
  double v15; // d13
  double v16; // d8
  double v17; // d1
  double v18; // d0
  double v19; // d4
  double v20; // d0
  __int64 result; // x0
  double v22; // [xsp+0h] [xbp-80h] BYREF
  double v23; // [xsp+8h] [xbp-78h] BYREF
  double v24; // [xsp+10h] [xbp-70h] BYREF
  double v25; // [xsp+18h] [xbp-68h] BYREF
  double v26[2]; // [xsp+20h] [xbp-60h] BYREF

  v4 = sub_1024C4BBC(a1: *(_QWORD *)(a1 + 72), a2: *(double *)(a1 + 104));
  v5 = sub_1024C4C78(a1: *(_QWORD *)(a1 + 72), a2);
  v6 = *(_DWORD *)(*(_QWORD *)(a1 + 72) + 128LL);
  v24 = 0.0;
  v25 = 0.0;
  if ( (v5 < 0.99999999 || v5 > 1.00000001) && sub_1024C4CC8() > 0.00000001 )
  {
    sub_102217C28(a1: &v25, a2: &v24);
    v7 = 0;
  }
  else
  {
    v7 = 1;
  }
  v8 = *a2;
  v9 = a2[1];
  v10 = v4 * v5;
  if ( (v6 & 0x40) != 0 )
    v11 = v4 * v5;
  else
    v11 = v4;
  if ( (v6 & 0x40) != 0 )
    v12 = v4;
  else
    v12 = v10;
  v13 = 4 * (int)(v4 * 0.5 + dbl_1042E4500[v4 * 0.5 < 0.0]);
  if ( v13 <= 4 )
    v13 = 4;
  if ( v13 >= 80 )
    v14 = 80;
  else
    v14 = v13;
  v15 = 360.0 / (double)v14;
  v16 = 0.0;
  do
  {
    sub_102217C28(a1: &v23, a2: &v22);
    v17 = v12 * v22;
    v18 = v11 * v23;
    if ( (v7 & 1) == 0 )
    {
      v19 = -(v18 * v25);
      v18 = v18 * v24 + v17 * v25;
      v17 = v19 + v17 * v24;
    }
    v20 = v9 + v18 - (double)*(int *)(a1 + 28);
    v26[0] = v8 + v17 - (double)*(int *)(a1 + 24);
    v26[1] = v20;
    result = sub_10096517C(a1: a1 + 48, a2: v26);
    v16 = v15 + v16;
    --v14;
  }
  while ( v14 != 0 );
  return result;
}
