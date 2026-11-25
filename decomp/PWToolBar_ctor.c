// label: PWToolBar_ctor
// addr: 0x10338f878
// vfunc_source: decompile
__int64 sub_10338F878()
{
  char *v0; // x20

  v0 = (char *)operator new(__sz: 0x2E8u);
  PWView__ctor(this: (PWView *)v0);
  *(_QWORD *)v0 = off_104AA8C58;
  *((_OWORD *)v0 + 44) = 0u;
  *(_OWORD *)(v0 + 616) = 0u;
  *(_OWORD *)(v0 + 632) = 0u;
  *(_OWORD *)(v0 + 648) = 0u;
  *(_OWORD *)(v0 + 664) = 0u;
  *(_OWORD *)(v0 + 680) = 0u;
  *((_QWORD *)v0 + 87) = v0 + 704;
  *(_OWORD *)(v0 + 728) = 0u;
  *((_QWORD *)v0 + 90) = v0 + 728;
  return sub_10338F8F8(a1: v0);
}
