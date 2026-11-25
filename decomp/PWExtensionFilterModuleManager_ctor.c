// label: PWExtensionFilterModuleManager_ctor
// addr: 0x102a58038
// vfunc_source: decompile
_QWORD *__fastcall sub_102A58038(__int64 a1)
{
  _QWORD *result; // x0

  if ( qword_104D70CE0 != 0 )
    (*(void (__fastcall **)(__int64))(*(_QWORD *)qword_104D70CE0 + 8LL))(a1: qword_104D70CE0);
  qword_104D70CE0 = 0;
  result = operator new(__sz: 0x28u);
  *result = off_104A61948;
  result[1] = a1;
  result[4] = 0;
  result[3] = 0;
  result[2] = result + 3;
  qword_104D70CE0 = (__int64)result;
  return result;
}
