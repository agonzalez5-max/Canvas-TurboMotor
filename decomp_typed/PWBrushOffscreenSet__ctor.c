// PWBrushOffscreenSet__ctor @ 0x1024ac140
__int64 __fastcall PWBrushOffscreenSet__ctor(PWBrushOffscreenSet *this)
{
  this->vptr = off_104A49380;
  __asm { FMOV V0.2D, #1.0 }
  *(_OWORD *)&this->scale_x = _Q0;
  *(_OWORD *)&this->slots[2] = 0u;
  *(_OWORD *)&this->slots[4] = 0u;
  *(_OWORD *)&this->slots[6] = 0u;
  *(_OWORD *)&this->slots[8] = 0u;
  *(_OWORD *)&this->slots[10] = 0u;
  *(_OWORD *)&this->slots[12] = 0u;
  *(_OWORD *)&this->slots[14] = 0u;
  *(_OWORD *)&this->slots[16] = 0u;
  *(_OWORD *)&this->slots[18] = 0u;
  *(_OWORD *)&this->slots[20] = 0u;
  *(_OWORD *)&this->slots[22] = 0u;
  *(_OWORD *)&this->slots[24] = 0u;
  *(_OWORD *)&this->slots[26] = 0u;
  *(_OWORD *)&this->slots[28] = 0u;
  *(_OWORD *)&this->slots[30] = 0u;
  this->f1A0 = 0;
  this->f1A8 = 0;
  this->f198 = 0;
  this->f1C8 = 0;
  this->f1D0 = 0;
  this->f1C0 = 0;
  *(_OWORD *)this->slots = 0u;
  *(_OWORD *)&this->slots[32] = 0u;
  *(_OWORD *)&this->slots[34] = 0u;
  *(_OWORD *)&this->slots[36] = 0u;
  *(_OWORD *)&this->slots[38] = 0u;
  *(_OWORD *)&this->slots[40] = 0u;
  *(_OWORD *)&this->slots[42] = 0u;
  *(_OWORD *)&this->slots[44] = 0u;
  *(_OWORD *)&this->slots[46] = 0u;
  *(_OWORD *)&this->slots[48] = 0u;
  return (__int64)this;
}
