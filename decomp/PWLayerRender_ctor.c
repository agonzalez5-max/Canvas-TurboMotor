// label: PWLayerRender_ctor
// addr: 0x1025b145c
// vfunc_source: decompile
__int64 __fastcall sub_1025B145C(__int64 a1)
{
  _BYTE v3[9]; // [xsp+7h] [xbp-39h] BYREF

  *(_QWORD *)a1 = off_104A4CB78;
  *(_OWORD *)(a1 + 16) = 0u;
  *(_OWORD *)(a1 + 32) = 0u;
  sub_102218D08(a1: a1 + 48);
  sub_102218D08(a1: a1 + 52);
  sub_102218D08(a1: a1 + 56);
  sub_1025D162C(a1: a1 + 64);
  sub_1025D2444(a1: a1 + 144);
  *(_OWORD *)(a1 + 208) = 0u;
  *(_QWORD *)(a1 + 264) = 0;
  *(_QWORD *)(a1 + 256) = a1 + 264;
  *(_QWORD *)(a1 + 272) = 0;
  *(_OWORD *)(a1 + 192) = 0u;
  *(_OWORD *)(a1 + 217) = 0u;
  *(_DWORD *)(a1 + 8) = 0;
  sub_10221AB44(a1: a1 + 48, a2: 0, a3: 0, a4: 255);
  *(_DWORD *)(a1 + 60) = 128;
  *(_OWORD *)(a1 + 176) = xmmword_10453FD00;
  sub_1025722AC(a1: a1 + 232, a2: v3);
  return a1;
}
