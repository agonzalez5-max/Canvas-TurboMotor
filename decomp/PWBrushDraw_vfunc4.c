// label: PWBrushDraw_vfunc4
// addr: 0x1024a2c08
// vfunc_source: decompile
__int64 __fastcall sub_1024A2C08(__int64 a1, __int64 a2, double *a3)
{
  double v6; // d8
  double v7; // d9
  double v8; // d0
  __int64 v10; // [xsp+0h] [xbp-40h] BYREF
  __int64 v11; // [xsp+8h] [xbp-38h] BYREF

  sub_1024C1BE0(a1: &v10, a2: *(_QWORD *)(a1 + 72));
  if ( v10 != 0 )
  {
    v6 = sub_1024C2654();
    v7 = sub_1024C4720(a1: *(_QWORD *)(a1 + 72), a2, a3: *(double *)(a1 + 104));
    v8 = sub_1024C4720(a1: v10, a2, a3: v6);
    if ( v7 > 0.00000001 )
      *a3 = v8 / v7 * *a3;
  }
  return sub_10001022C(a1: &v11);
}
