// PWExportStream__ctor @ 0x103110bf4
__int64 __fastcall PWExportStream__ctor(PWExportStream *this, void *a2)
{
  __int64 *f08; // x21
  int v5; // w0
  int v6; // w8
  void *exception; // x20
  __int16 v9; // [xsp+0h] [xbp-40h] BYREF
  const char *v10; // [xsp+8h] [xbp-38h]
  int v11; // [xsp+10h] [xbp-30h]
  const char *v12; // [xsp+18h] [xbp-28h]

  this->vptr = off_104A88DC0;
  this->f08[0] = 0;
  f08 = this->f08;
  this->f08[1] = 0;
  sub_10310DCE0(a1: &this->f08[2]);
  if ( *(_QWORD *)a2 == 0 || (unsigned int)sub_10311C144() == 0 )
  {
    exception = __cxa_allocate_exception(thrown_size: 0x60u);
    v9 = 2;
    v10 = "";
    v11 = 0;
    v12 = "";
    sub_103110B84(a1: exception, a2: &v9);
    __cxa_throw(
      a1: exception,
      lptinfo: (type_info *)&`typeinfo for'Planeswalker::PWException,
      a3: (void (__fastcall *)(void *))sub_10001B018);
  }
  sub_100023BE4(a1: f08);
  v5 = sub_10311C13C(a1: *(_QWORD *)a2);
  if ( v5 <= 16 )
    v6 = 16;
  else
    v6 = v5;
  *((_DWORD *)this + 16) = v6;
  *((_QWORD *)this + 10) = 0;
  *((_QWORD *)this + 11) = 0;
  *((_QWORD *)this + 9) = 0;
  return (__int64)this;
}
