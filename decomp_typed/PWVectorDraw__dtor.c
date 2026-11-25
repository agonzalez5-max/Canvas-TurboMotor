// PWVectorDraw__dtor @ 0x102770150
__int64 __fastcall PWVectorDraw__dtor(PWVectorDraw *this)
{
  __int64 *p_f30; // [xsp+8h] [xbp-18h] BYREF

  this->vptr = off_104A52D48;
  p_f30 = &this->f30;
  sub_10057EC6C(a1: &p_f30);
  return (__int64)this;
}
