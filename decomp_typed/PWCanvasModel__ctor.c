// PWCanvasModel__ctor @ 0x10290fb78
__int64 __fastcall PWCanvasModel__ctor(PWCanvasModel *this, __int64 a2, void *a3, __int64 a4)
{
  _QWORD *v6; // x0
  __int128 v7; // q1
  _BYTE v9[48]; // [xsp+8h] [xbp-C8h] BYREF
  __int128 v10; // [xsp+38h] [xbp-98h]
  _DWORD v11[8]; // [xsp+48h] [xbp-88h]
  __int128 v12; // [xsp+68h] [xbp-68h] BYREF
  __int64 v13; // [xsp+78h] [xbp-58h]
  __int128 v14; // [xsp+80h] [xbp-50h] BYREF
  __int64 v15; // [xsp+90h] [xbp-40h]
  __int128 *v16; // [xsp+98h] [xbp-38h] BYREF

  v6 = (_QWORD *)sub_103399F98(a1: this, a2: a4);
  *v6 = off_104A5ABC0;
  v6[34] = 0;
  v6[35] = 0;
  sub_1028FC6F4(a1: v6 + 36);
  this->f08[59] = 0;
  *(_OWORD *)&this->f08[55] = 0u;
  *(_OWORD *)&this->f08[57] = 0u;
  *(_OWORD *)&this->f08[53] = 0u;
  sub_10218A0DC(a1: &this->f08[60]);
  *(_OWORD *)&this->f08[74] = 0u;
  *(_OWORD *)&this->f08[76] = 0u;
  *(_OWORD *)&this->f08[70] = 0u;
  *(_OWORD *)&this->f08[72] = 0u;
  *(_OWORD *)&this->f08[68] = 0u;
  sub_10218A0DC(a1: &this->f08[78]);
  this->f08[88] = 0;
  *(_OWORD *)&this->f08[86] = 0u;
  *(_OWORD *)&this->f08[97] = 0u;
  *(_OWORD *)&this->f08[99] = 0u;
  *(_OWORD *)&this->f08[90] = 0u;
  *(_OWORD *)&this->f08[92] = 0u;
  sub_102218D08(a1: &this->f08[101]);
  sub_102218D08(a1: (char *)&this->f08[101] + 4);
  sub_102218D08(a1: &this->f08[102]);
  *(_OWORD *)&this->f08[117] = 0u;
  *(_OWORD *)&this->f08[119] = 0u;
  *(_OWORD *)&this->f08[113] = 0u;
  *(_OWORD *)&this->f08[115] = 0u;
  *(_OWORD *)&this->f08[109] = 0u;
  *(_OWORD *)&this->f08[111] = 0u;
  *(_OWORD *)&this->f08[105] = 0u;
  *(_OWORD *)&this->f08[107] = 0u;
  *(_OWORD *)&this->f08[103] = 0u;
  *(_OWORD *)&this->f08[129] = 0u;
  *(_OWORD *)&this->f08[131] = 0u;
  this->f08[133] = 0;
  *(_OWORD *)&this->f08[140] = 0u;
  *(_OWORD *)&this->f08[145] = 0u;
  *(_OWORD *)&this->f08[123] = 0u;
  *(_OWORD *)&this->f08[125] = 0u;
  *(_OWORD *)&this->f08[137] = 0u;
  *(_OWORD *)&this->f08[135] = 0u;
  sub_100023BE4(a1: &this->f08[33]);
  this->f08[90] = *(_QWORD *)a3;
  sub_10005A220(a1: &this->f08[91], a2: (char *)a3 + 8);
  sub_1028FC6F4(a1: v9);
  sub_10311C958(a1: &this->f08[35], a2: v9);
  v7 = *(_OWORD *)v11;
  *(_OWORD *)&this->f08[41] = v10;
  *(_OWORD *)&this->f08[43] = v7;
  *(_OWORD *)((char *)&this->f08[44] + 4) = *(_OWORD *)&v11[3];
  sub_1029639E4(a1: &this->f08[47]);
  *(_OWORD *)&this->f08[47] = v12;
  this->f08[49] = v13;
  v13 = 0;
  v12 = 0u;
  sub_1029639E4(a1: &this->f08[50]);
  *(_OWORD *)&this->f08[50] = v14;
  this->f08[52] = v15;
  v15 = 0;
  v14 = 0u;
  v16 = &v14;
  sub_100B4B810(a1: &v16);
  v16 = &v12;
  sub_100B4B810(a1: &v16);
  indexstoredb_llvm::yaml::Input::SequenceHNode::~SequenceHNode(this: (indexstoredb_llvm::yaml::Input::SequenceHNode *)v9);
  this->f08[89] = (__int64)&_mh_execute_header;
  *(_OWORD *)&this->f08[94] = xmmword_10430B190;
  LODWORD(this->f08[96]) = 0;
  LODWORD(this->f08[139]) = 0;
  this->f08[121] = 0;
  LODWORD(this->f08[122]) = 0;
  *(_OWORD *)&this->f08[127] = 0u;
  this->f08[142] = 0;
  this->f08[144] = 0;
  this->f08[143] = 0;
  return (__int64)this;
}
