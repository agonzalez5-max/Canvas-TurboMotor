// PWDoCommand__ctor @ 0x103202ee4
__int64 __fastcall PWDoCommand__ctor(PWDoCommand *this)
{
  this->vptr = &off_104A93EC8;
  this->m_typeId = sub_10214DC18(a1: &unk_104CED6E0);
  sub_10311C38C(a1: this->f10);
  this->m_execHeader = (__int64)&_mh_execute_header;
  this->m_f48 = 0;
  return (__int64)this;
}
