// label: PWMaterialManager_ctor
// addr: 0x103540d04
// vfunc_source: decompile
__int64 __fastcall sub_103540D04(__int64 a1, int a2, __int64 a3, __int64 a4, __int64 a5)
{
  std::nested_exception *v10; // x20
  void *exception; // x22
  __int16 v13; // [xsp+8h] [xbp-68h] BYREF
  const char *v14; // [xsp+10h] [xbp-60h]
  int v15; // [xsp+18h] [xbp-58h]
  const char *v16; // [xsp+20h] [xbp-50h]

  *(_QWORD *)a1 = off_104AB0320;
  v10 = (std::nested_exception *)(a1 + 24);
  std::nested_exception::nested_exception(this: (std::nested_exception *)(a1 + 8));
  std::nested_exception::nested_exception(this: v10);
  *(_QWORD *)(a1 + 40) = 0;
  *(_QWORD *)(a1 + 48) = 0;
  *(_QWORD *)(a1 + 64) = 0;
  *(_QWORD *)(a1 + 72) = 0;
  *(_DWORD *)(a1 + 80) = 1;
  sub_10365D104(a1: a1 + 88);
  sub_10365D104(a1: a1 + 224);
  sub_10311C38C(a1: a1 + 360);
  sub_10311C38C(a1: a1 + 408);
  sub_10311C38C(a1: a1 + 456);
  *(_OWORD *)(a1 + 528) = 0u;
  *(_OWORD *)(a1 + 544) = 0u;
  *(_OWORD *)(a1 + 512) = 0u;
  sub_10311C38C(a1: a1 + 560);
  sub_1020CD770(a1: a1 + 608);
  *(_QWORD *)(a1 + 728) = 0;
  *(_OWORD *)(a1 + 712) = 0u;
  if ( (unsigned int)sub_103111740(a1: a3) != 0 )
  {
    exception = __cxa_allocate_exception(thrown_size: 0x60u);
    v13 = 2;
    v14 = "";
    v15 = 0;
    v16 = "";
    sub_103110B84(a1: exception, a2: &v13);
    __cxa_throw(
      a1: exception,
      lptinfo: (type_info *)&`typeinfo for'Planeswalker::PWException,
      a3: (void (__fastcall *)(void *))sub_10001B018);
  }
  *(_DWORD *)(a1 + 84) = a2;
  sub_10311C958(a1: a1 + 360, a2: a3);
  sub_10311C958(a1: a1 + 408, a2: a4);
  sub_10311C958(a1: a1 + 456, a2: a5);
  *(_QWORD *)(a1 + 504) = 0;
  *(_QWORD *)(a1 + 56) = 0;
  return a1;
}
