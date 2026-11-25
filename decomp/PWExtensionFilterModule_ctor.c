// label: PWExtensionFilterModule_ctor
// addr: 0x102a53528
// vfunc_source: decompile
__int64 __fastcall sub_102A53528(__int64 a1)
{
  __int64 v2; // x21
  __int64 v3; // x0
  _BYTE v5[8]; // [xsp+8h] [xbp-38h] BYREF

  *(_QWORD *)a1 = off_104A617E8;
  *(_QWORD *)(a1 + 8) = 0;
  v2 = a1 + 8;
  *(_QWORD *)(a1 + 16) = 0;
  sub_10311C38C(a1: a1 + 24);
  sub_10311C38C(a1: a1 + 80);
  *(_QWORD *)(a1 + 144) = 0;
  *(_QWORD *)(a1 + 152) = 0;
  *(_QWORD *)(a1 + 160) = 0;
  *(_OWORD *)(a1 + 176) = 0u;
  *(_OWORD *)(a1 + 192) = 0u;
  sub_100023BE4(a1: v2);
  *(_WORD *)(a1 + 72) = 0;
  *(_WORD *)(a1 + 128) = 0;
  *(_DWORD *)(a1 + 168) = 0;
  *(_QWORD *)(a1 + 132) = 0;
  *(_QWORD *)(a1 + 208) = 0;
  *(_QWORD *)(a1 + 216) = 0;
  v3 = *(_QWORD *)(a1 + 8);
  if ( v3 != 0 && (unsigned int)sub_102A68A20(a1: v3, a2: v5) != 0 )
    sub_102A53638(a1);
  return a1;
}
