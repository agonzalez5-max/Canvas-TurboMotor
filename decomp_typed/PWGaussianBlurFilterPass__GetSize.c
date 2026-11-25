// PWGaussianBlurFilterPass__GetSize @ 0x102acfadc
__int64 __fastcall PWGaussianBlurFilterPass__GetSize(PWGaussianBlurFilterPass *this)
{
  __int64 result; // x0

  result = sub_10252C5DC(a1: &this->f08[5]);
  if ( (_DWORD)result != 0 )
    result = sub_10252B5F8(a1: &this->f08[5]);
  this->f08[0] = 0;
  LODWORD(this->f08[1]) = 0;
  this->f08[3] = this->f08[2];
  return result;
}
