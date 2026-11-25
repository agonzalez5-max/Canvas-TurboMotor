// PWUndoModel__ctor @ 0x103399f98
__int64 __fastcall PWUndoModel__ctor(PWUndoModel *this, int a2)
{
  __int64 v4; // x0

  v4 = PWModel__ctor((PWModel *)this);
  *(_QWORD *)v4 = off_104AA9A50;
  *(_QWORD *)(v4 + 96) = 0;
  *(_QWORD *)(v4 + 104) = 0;
  *(_OWORD *)(v4 + 120) = 0u;
  *(_OWORD *)(v4 + 136) = 0u;
  *(_OWORD *)(v4 + 152) = 0u;
  sub_1021B03A0(a1: v4 + 168);
  sub_10218A0DC(a1: &this->m_undoLimit);
  LODWORD(this->f28[9]) = a2;
  this->f98[3] = 200;
  return (__int64)this;
}
