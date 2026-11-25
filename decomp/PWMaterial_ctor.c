// label: PWMaterial_ctor
// addr: 0x1034cf1f4
// vfunc_source: decompile
__int64 __fastcall sub_1034CF1F4(__int64 a1)
{
  __int64 v3; // [xsp+0h] [xbp-50h] BYREF
  __int64 v4; // [xsp+8h] [xbp-48h] BYREF
  __int64 a2; // [xsp+10h] [xbp-40h] BYREF
  __int64 v6; // [xsp+18h] [xbp-38h] BYREF

  a2 = 0;
  v6 = 0;
  v3 = 0;
  v4 = 0;
  PWElement__ctor(this: (PWElement *)a1, &a2, a3: &v3, a4: 0);
  sub_10001022C(a1: &v4);
  sub_10001022C(a1: &v6);
  *(_QWORD *)a1 = off_104AAEEA0;
  std::nested_exception::nested_exception(this: (std::nested_exception *)(a1 + 88));
  *(_QWORD *)(a1 + 128) = 0;
  *(_QWORD *)(a1 + 120) = a1 + 128;
  *(_QWORD *)(a1 + 104) = 0;
  *(_QWORD *)(a1 + 112) = 0;
  *(_QWORD *)(a1 + 136) = 0;
  *(_QWORD *)(a1 + 152) = 0;
  *(_QWORD *)(a1 + 144) = a1 + 152;
  *(_QWORD *)(a1 + 160) = 0;
  *(_QWORD *)(a1 + 232) = 0;
  *(_QWORD *)(a1 + 240) = 0;
  *(_OWORD *)(a1 + 168) = 0u;
  *(_OWORD *)(a1 + 184) = 0u;
  sub_10311C38C(a1: a1 + 248);
  *(_OWORD *)(a1 + 328) = 0u;
  *(_OWORD *)(a1 + 344) = 0u;
  *(_OWORD *)(a1 + 296) = 0u;
  *(_OWORD *)(a1 + 312) = 0u;
  *(_DWORD *)(a1 + 224) = 0x80000000;
  *(_QWORD *)(a1 + 208) = 0;
  *(_QWORD *)(a1 + 216) = 0;
  *(_QWORD *)(a1 + 200) = 0;
  return a1;
}
