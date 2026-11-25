// label: PWDoCommand_ctor
// addr: 0x103202ee4
// vfunc_source: decompile
__int64 __fastcall sub_103202EE4(__int64 a1)
{
  *(_QWORD *)a1 = &off_104A93EC8;
  *(_DWORD *)(a1 + 8) = sub_10214DC18(a1: &unk_104CED6E0);
  sub_10311C38C(a1: a1 + 16);
  *(_QWORD *)(a1 + 64) = &_mh_execute_header;
  *(_DWORD *)(a1 + 72) = 0;
  return a1;
}
