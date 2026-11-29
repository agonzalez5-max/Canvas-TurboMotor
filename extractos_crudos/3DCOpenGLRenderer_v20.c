// label: 3DCOpenGLRenderer_v20
// addr: 0x102012c84
// vfunc_source: decompile
void __fastcall sub_102012C84(
        __int64 a1,
        Motor::3DDMeshDataT<boost::shared_ptr<Motor::3DIVertexBuffer>> *a2)
{
  _QWORD *DrawElemArray; // x0
  int v5; // w8

  sub_102012CE0(a1, this: a2);
  DrawElemArray = (_QWORD *)Motor::3DDMeshDataT<boost::shared_ptr<Motor::3DIVertexBuffer>>::GetDrawElemArray(this: a2);
  v5 = *(_DWORD *)(a1 + 40) - 1171354717 * ((DrawElemArray[1] - *DrawElemArray) >> 6);
  *(_DWORD *)(a1 + 40) = v5;
  if ( v5 >= 2001 )
  {
    j_j__glFlush();
    *(_DWORD *)(a1 + 40) = 0;
  }
}
