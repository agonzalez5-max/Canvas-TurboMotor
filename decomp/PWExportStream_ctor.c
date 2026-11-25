// label: PWExportStream_ctor
// addr: 0x103110bf4
// vfunc_source: decompile
__int64 __fastcall sub_103110BF4(__int64 a1, _QWORD *a2)
{
  __int64 v4; // x21
  int v5; // w0
  int v6; // w8
  void *exception; // x20
  __int16 v9; // [xsp+0h] [xbp-40h] BYREF
  const char *v10; // [xsp+8h] [xbp-38h]
  int v11; // [xsp+10h] [xbp-30h]
  const char *v12; // [xsp+18h] [xbp-28h]

  *(_QWORD *)a1 = off_104A88DC0;
  *(_QWORD *)(a1 + 8) = 0;
  v4 = a1 + 8;
  *(_QWORD *)(a1 + 16) = 0;
  sub_10310DCE0(a1: a1 + 24);
  if ( *a2 == 0 || (unsigned int)sub_10311C144() == 0 )
  {
    exception = __cxa_allocate_exception(thrown_size: 0x60u);
    v9 = 2;
    v10 = "";
    v11 = 0;
    v12 = "";
    sub_103110B84(a1: exception, a2: &v9);
    __cxa_throw(
      a1: exception,
      lptinfo: (type_info *)&`typeinfo for'Planeswalker::PWException,
      a3: (void (__fastcall *)(void *))sub_10001B018);
  }
  sub_100023BE4(a1: v4);
  v5 = sub_10311C13C(a1: *a2);
  if ( v5 <= 16 )
    v6 = 16;
  else
    v6 = v5;
  *(_DWORD *)(a1 + 64) = v6;
  *(_QWORD *)(a1 + 80) = 0;
  *(_QWORD *)(a1 + 88) = 0;
  *(_QWORD *)(a1 + 72) = 0;
  return a1;
}
