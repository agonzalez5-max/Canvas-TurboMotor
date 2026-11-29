// 3DCOpenGLRenderer__DrawMesh @ 0x102012c84
void __fastcall 3DCOpenGLRenderer__DrawMesh(3DCOpenGLRenderer *this, void *a2)
{
  _QWORD *DrawElemArray; // x0
  int v5; // w8

  sub_102012CE0(
    a1: (int)this,
    this: (Motor::3DDMeshDataT<boost::shared_ptr<Motor::3DIVertexBuffer>> *)a2);
  DrawElemArray = (_QWORD *)Motor::3DDMeshDataT<boost::shared_ptr<Motor::3DIVertexBuffer>>::GetDrawElemArray(this: (Motor::3DDMeshDataT<boost::shared_ptr<Motor::3DIVertexBuffer>> *)a2);
  v5 = this->m_drawCount - 1171354717 * ((DrawElemArray[1] - *DrawElemArray) >> 6);
  this->m_drawCount = v5;
  if ( v5 >= 2001 )
  {
    j_j__glFlush();
    this->m_drawCount = 0;
  }
}
