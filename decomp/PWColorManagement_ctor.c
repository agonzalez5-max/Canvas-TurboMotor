// label: PWColorManagement_ctor
// addr: 0x1020a34f0
// vfunc_source: decompile
__int64 __fastcall sub_1020A34F0(__int64 a1)
{
  __int64 v2; // x20
  __int64 v3; // x0
  void *v4; // x0
  _QWORD v6[520]; // [xsp-1040h] [xbp-1060h] BYREF

  *(_QWORD *)a1 = off_104A29C40;
  v2 = a1 + 72;
  sub_10311C38C(a1: a1 + 16);
  v3 = sub_10311C38C(a1: v2);
  *(_OWORD *)(a1 + 4608) = 0u;
  *(_OWORD *)(a1 + 4640) = 0u;
  *(_OWORD *)(a1 + 4656) = 0u;
  *(_OWORD *)(a1 + 4672) = 0u;
  *(_OWORD *)(a1 + 4688) = 0u;
  *(_OWORD *)(a1 + 4704) = 0u;
  *(_QWORD *)(a1 + 8) = 0x100000002LL;
  *(_QWORD *)(a1 + 4624) = &_mh_execute_header;
  *(_DWORD *)(a1 + 124) = 0;
  *(_DWORD *)(a1 + 4632) = 1;
  sub_1020A181C(a1: v6, a2: v3);
  v4 = memcpy(__dst: (void *)(a1 + 128), __src: v6, __n: 0x1040u);
  sub_1020A1654(a1: v6, a2: v4);
  memcpy(__dst: (void *)(a1 + 4288), __src: v6, __n: 0x140u);
  return a1;
}
