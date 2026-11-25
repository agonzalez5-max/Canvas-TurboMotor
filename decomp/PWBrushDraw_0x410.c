// label: PWBrushDraw_0x410
// addr: 0x1024a0410
// vfunc_source: decompile
double __fastcall sub_1024A0410(__int64 a1)
{
  __int128 v2; // q0
  __int128 v4; // [xsp+0h] [xbp-20h] BYREF

  sub_1024C0B50();
  v2 = *(_OWORD *)(a1 + 64);
  *(_OWORD *)(a1 + 64) = 0u;
  *((_QWORD *)&v4 + 1) = *((_QWORD *)&v2 + 1);
  sub_100015A60(a1: (char *)&v4 + 8);
  *(_OWORD *)(a1 + 80) = 0u;
  return 0.0;
}
