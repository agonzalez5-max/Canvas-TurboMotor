// label: PWBrushTrackingTool_ctor
// addr: 0x1028eec00
// vfunc_source: decompile
__int64 __fastcall sub_1028EEC00(__int64 a1)
{
  __int64 v2; // x0

  v2 = sub_102888390(a1, a2: 0);
  *(_QWORD *)v2 = off_104A59F58;
  *(_OWORD *)(v2 + 840) = 0u;
  *(_OWORD *)(v2 + 856) = 0u;
  sub_1020CD770(a1: v2 + 872);
  sub_1021B03A0(a1: a1 + 976);
  sub_1028EE220(a1: a1 + 1008);
  *(_OWORD *)(a1 + 1056) = 0u;
  qword_104CB31C8 = a1;
  *(_DWORD *)(a1 + 44) = 0;
  *(_DWORD *)(a1 + 48) = 0;
  *(_QWORD *)(a1 + 92) = 0x3E800000010LL;
  *(_DWORD *)(a1 + 1072) = 0;
  *(_DWORD *)(a1 + 1080) = 0;
  return a1;
}
