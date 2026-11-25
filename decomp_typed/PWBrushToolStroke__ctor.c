// PWBrushToolStroke__ctor @ 0x1028eb960
__int64 __fastcall PWBrushToolStroke__ctor(PWBrushToolStroke *this)
{
  PWBrushDraw **p_m_draw; // x20
  PWBrushDraw *v3; // x21

  this->vptr = off_104A59E38;
  this->m_draw = nullptr;
  p_m_draw = &this->m_draw;
  this->m_drawCtrl = nullptr;
  this->f18[4] = 0;
  this->f18[5] = 0;
  this->f18[8] = 0;
  this->f18[9] = 0;
  LODWORD(this->fC0[11]) = 0;
  v3 = (PWBrushDraw *)operator new(__sz: 0x270u);
  j_PWBrushDraw__ctor(this: v3);
  sub_1028EBA30(a1: p_m_draw, a2: v3);
  this->f68[0] = 0;
  this->f68[1] = 0;
  this->f18[0] = 0;
  this->f18[1] = 0;
  *(_OWORD *)((char *)&this->fC0[11] + 4) = 0u;
  *(_OWORD *)((char *)&this->fC0[13] + 4) = 0u;
  *(_OWORD *)((char *)&this->fC0[15] + 4) = 0u;
  *(_OWORD *)((char *)&this->f140[1] + 4) = 0u;
  __asm { FMOV V0.2D, #1.0 }
  *(_OWORD *)&this->f68[2] = _Q0;
  this->f68[4] = 0;
  this->f68[5] = 0;
  *(_OWORD *)&this->f68[6] = _Q0;
  this->fB0 = 0;
  this->fB8 = 0;
  this->m_progress = 1.0;
  return (__int64)this;
}
