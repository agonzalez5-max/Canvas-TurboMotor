// PWCanvasOpenGLView__Draw @ 0x10297de18
__int64 __fastcall PWCanvasOpenGLView__Draw(PWCanvasOpenGLView *this, __int64 a2)
{
  if ( HIDWORD(this->f08[106]) != 0 )
  {
    sub_10297DE68(a1: this, a2: &this->f08[112], a3: a2);
    sub_10297DE68(a1: this, a2: &this->f08[114], a3: a2);
  }
  return sub_10299A20C(a1: this, a2);
}
