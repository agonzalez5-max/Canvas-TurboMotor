// label: PWBrushDraw_0x548
// addr: 0x1024a0548
// vfunc_source: decompile
void __fastcall __noreturn sub_1024A0548(
        _Unwind_Exception *a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7,
        __int64 a8,
        __int64 a9,
        __int64 a10)
{
  std::__thread_struct *v10; // x19
  __int64 v11; // x20
  __int64 v12; // x8
  __n128 v14; // q0

  v12 = v11;
  a10 = v12;
  sub_10057EC6C(a1: &a10);
  sub_10001022C(a1: &v10[73]);
  sub_100015A60(a1: &v10[69]);
  sub_100015A60(a1: &v10[57]);
  std::__thread_struct::~__thread_struct(this: v10 + 46);
  std::__thread_struct::~__thread_struct(this: v10 + 45);
  sub_10001022C(a1: &v10[43]);
  sub_10001022C(a1: &v10[41]);
  sub_10001022C(a1: &v10[39]);
  sub_10001022C(a1: &v10[37]);
  sub_10001022C(a1: &v10[30]);
  sub_10001022C(a1: &v10[12]);
  v14 = sub_10001022C(a1: &v10[10]);
  sub_102770150(a1: v10, a2: v14);
  _Unwind_Resume(exception_object: a1);
}
