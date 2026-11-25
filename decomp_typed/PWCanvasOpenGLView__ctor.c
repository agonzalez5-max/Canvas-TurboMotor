// PWCanvasOpenGLView__ctor @ 0x10297b724
__int64 __fastcall PWCanvasOpenGLView__ctor(PWCanvasOpenGLView *this, int a2)
{
  __int64 v4; // x0

  v4 = PWCanvasView__ctor((PWCanvasView *)this);
  *(_QWORD *)v4 = off_104A5B5D0;
  *(_DWORD *)(v4 + 860) = a2;
  *(_OWORD *)(v4 + 864) = 0u;
  *(_DWORD *)(v4 + 880) = 1;
  *(_OWORD *)(v4 + 884) = 0u;
  *(_OWORD *)(v4 + 900) = 0u;
  *(_OWORD *)(v4 + 916) = 0u;
  *(_DWORD *)(v4 + 932) = 0;
  sub_1021C32F4();
  return (__int64)this;
}
