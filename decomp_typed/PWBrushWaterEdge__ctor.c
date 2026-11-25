// PWBrushWaterEdge__ctor @ 0x1024d3498
__int64 __fastcall PWBrushWaterEdge__ctor(PWBrushWaterEdge *this)
{
  __int128 v2; // q0
  __int128 v3; // q1
  __int128 v5; // [xsp+0h] [xbp-40h] BYREF
  __int128 v6; // [xsp+10h] [xbp-30h] BYREF

  this->vptr = off_104A497A0;
  this->f08[0] = 0;
  this->f08[3] = 0;
  LODWORD(this->f08[4]) = 0;
  this->f08[1] = 0;
  LODWORD(this->f08[2]) = 0;
  *(_OWORD *)&this->f08[5] = 0u;
  *(_OWORD *)&this->f08[7] = 0u;
  *(_OWORD *)&this->f08[9] = 0u;
  LODWORD(this->f08[11]) = 0;
  *(_OWORD *)&this->f08[14] = 0u;
  *(_OWORD *)&this->f08[16] = 0u;
  *(_OWORD *)&this->f08[18] = 0u;
  *(_OWORD *)&this->f08[20] = 0u;
  *(_OWORD *)&this->f08[22] = 0u;
  *(_OWORD *)&this->f08[24] = 0u;
  *(_OWORD *)&this->f08[26] = 0u;
  *(_OWORD *)&this->f08[28] = 0u;
  *(_OWORD *)&this->f08[30] = 0u;
  *(_OWORD *)&this->f08[12] = 0u;
  *(_OWORD *)&this->f08[32] = 0u;
  *(_OWORD *)&this->f08[34] = 0u;
  *(_OWORD *)&this->f08[36] = 0u;
  *(_OWORD *)&this->f08[38] = 0u;
  *(_OWORD *)&this->f08[40] = 0u;
  *(_OWORD *)&this->f08[42] = 0u;
  *(_OWORD *)&this->f08[44] = 0u;
  sub_1024D35C0(a1: &v5);
  v2 = v5;
  v5 = 0u;
  v3 = *(_OWORD *)&this->f08[44];
  *(_OWORD *)&this->f08[44] = v2;
  v6 = v3;
  sub_10001022C(a1: (char *)&v6 + 8);
  sub_10001022C(a1: (char *)&v5 + 8);
  return (__int64)this;
}
