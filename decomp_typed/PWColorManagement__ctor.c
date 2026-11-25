// PWColorManagement__ctor @ 0x1020a34f0
__int64 __fastcall PWColorManagement__ctor(PWColorManagement *this)
{
  __int64 *v2; // x20
  __int64 v3; // x0
  void *v4; // x0
  _QWORD v6[520]; // [xsp-1040h] [xbp-1060h] BYREF

  this->vptr = off_104A29C40;
  v2 = &this->f08[8];
  sub_10311C38C(a1: &this->f08[1]);
  v3 = sub_10311C38C(a1: v2);
  *(_OWORD *)&this->f08[575] = 0u;
  *(_OWORD *)&this->f08[579] = 0u;
  *(_OWORD *)&this->f08[581] = 0u;
  *(_OWORD *)&this->f08[583] = 0u;
  *(_OWORD *)&this->f08[585] = 0u;
  *(_OWORD *)&this->f08[587] = 0u;
  this->f08[0] = 0x100000002LL;
  this->f08[577] = (__int64)&_mh_execute_header;
  HIDWORD(this->f08[14]) = 0;
  LODWORD(this->f08[578]) = 1;
  sub_1020A181C(a1: v6, a2: v3);
  v4 = memcpy(__dst: &this->f08[15], __src: v6, __n: 0x1040u);
  sub_1020A1654(a1: v6, a2: v4);
  memcpy(__dst: &this->f08[535], __src: v6, __n: 0x140u);
  return (__int64)this;
}
