// label: PWBrushDraw_dtor_0x5d8
// addr: 0x1024a05d8
// vfunc_source: decompile
__int64 __fastcall sub_1024A05D8(std::__thread_struct *a1)
{
  std::__thread_struct *v2; // x20
  __n128 v3; // q0
  std::__thread_struct *v5; // [xsp+8h] [xbp-18h] BYREF

  a1->__p_ = (std::__thread_struct_imp *)off_104A48C70;
  v2 = a1 + 10;
  v5 = a1 + 74;
  sub_10057EC6C(a1: &v5);
  sub_10001022C(a1: &a1[73]);
  sub_100015A60(a1: &a1[69]);
  sub_100015A60(a1: &a1[57]);
  std::__thread_struct::~__thread_struct(this: a1 + 46);
  std::__thread_struct::~__thread_struct(this: a1 + 45);
  sub_10001022C(a1: &a1[43]);
  sub_10001022C(a1: &a1[41]);
  sub_10001022C(a1: &a1[39]);
  sub_10001022C(a1: &a1[37]);
  sub_10001022C(a1: &a1[30]);
  sub_10001022C(a1: &a1[12]);
  v3 = sub_10001022C(a1: v2);
  return sub_102770150(a1, a2: v3);
}
