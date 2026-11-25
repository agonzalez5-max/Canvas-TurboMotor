// PWElement__ctor @ 0x103671574
__int64 __fastcall PWElement__ctor(PWElement *this, void *a2, void *a3, int a4)
{
  this->vptr = off_104AB6428;
  *(_OWORD *)&this->m_name[1] = 0u;
  *(_OWORD *)&this->m_ref = 0u;
  this->m_name2[0] = (__int64)this->m_name2;
  this->m_name2[1] = (__int64)this->m_name2;
  this->m_childrenHead = 0;
  this->m_ref = *(_QWORD *)a3;
  sub_10005A220(a1: this->m_name, a2: (char *)a3 + 8);
  this->m_kind = a4;
  *(_QWORD *)&this->m_pad = 0xFFFFFFFFLL;
  this->m_childrenTail = 0;
  if ( *(_QWORD *)a2 != 0 )
  {
    this->m_name[1] = *(_QWORD *)a2;
    sub_10005A220(a1: &this->m_ref2, a2: (char *)a2 + 8);
    if ( a4 == 0 )
      this->m_kind = sub_103674668(a1: *(_QWORD *)a2);
  }
  return (__int64)this;
}
