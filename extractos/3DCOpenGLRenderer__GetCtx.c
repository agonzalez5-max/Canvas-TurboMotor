// 3DCOpenGLRenderer__GetCtx @ 0x1020129f8
__int64 __fastcall 3DCOpenGLRenderer__GetCtx(3DCOpenGLRenderer *this)
{
  __int64 result; // x0

  result = (__int64)this->m_glCtx;
  if ( result != 0 )
    return sub_1020133A4();
  return result;
}
