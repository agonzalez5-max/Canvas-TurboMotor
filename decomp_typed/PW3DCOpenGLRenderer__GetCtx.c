// PW3DCOpenGLRenderer__GetCtx @ 0x1020129f8
__int64 __fastcall PW3DCOpenGLRenderer__GetCtx(PW3DCOpenGLRenderer *this)
{
  __int64 result; // x0

  result = (__int64)this->m_glCtx;
  if ( result != 0 )
    return sub_1020133A4();
  return result;
}
