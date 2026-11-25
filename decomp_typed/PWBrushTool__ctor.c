// PWBrushTool__ctor @ 0x102888390
__int64 __fastcall PWBrushTool__ctor(PWBrushTool *this, int a2)
{
  __int64 v4; // x0
  __int64 v5; // x0

  v4 = sub_102E33F9C();
  *(_QWORD *)v4 = off_104A59310;
  *(_QWORD *)(v4 + 424) = 0;
  *(_OWORD *)(v4 + 104) = 0u;
  *(_OWORD *)(v4 + 120) = 0u;
  *(_OWORD *)(v4 + 136) = 0u;
  *(_OWORD *)(v4 + 152) = 0u;
  *(_OWORD *)(v4 + 168) = 0u;
  *(_OWORD *)(v4 + 184) = 0u;
  *(_OWORD *)(v4 + 200) = 0u;
  *(_OWORD *)(v4 + 216) = 0u;
  *(_OWORD *)(v4 + 240) = 0u;
  *(_OWORD *)(v4 + 256) = 0u;
  *(_OWORD *)(v4 + 272) = 0u;
  *(_OWORD *)(v4 + 448) = 0u;
  *(_OWORD *)(v4 + 464) = 0u;
  *(_OWORD *)(v4 + 480) = 0u;
  *(_QWORD *)(v4 + 520) = 0;
  *(_QWORD *)(v4 + 504) = 0;
  *(_QWORD *)(v4 + 512) = 0;
  *(_DWORD *)(v4 + 528) = 0;
  *(_OWORD *)(v4 + 584) = 0u;
  *(_OWORD *)(v4 + 600) = 0u;
  *(_OWORD *)(v4 + 552) = 0u;
  *(_OWORD *)(v4 + 568) = 0u;
  *(_OWORD *)(v4 + 536) = 0u;
  v5 = sub_102C70420(a1: v4 + 616);
  this->f160[38] = 0;
  *(_OWORD *)&this->f160[36] = 0u;
  sub_10053B10C(a1: v5);
  *(_OWORD *)((char *)&this->f160[58] + 4) = 0u;
  *(_OWORD *)&this->f160[55] = 0u;
  *(_OWORD *)&this->f160[57] = 0u;
  *(_OWORD *)&this->f160[51] = 0u;
  *(_OWORD *)&this->f160[53] = 0u;
  *(_OWORD *)&this->f160[47] = 0u;
  *(_OWORD *)&this->f160[49] = 0u;
  *(_OWORD *)&this->f160[43] = 0u;
  *(_OWORD *)&this->f160[45] = 0u;
  *(_OWORD *)&this->f160[41] = 0u;
  HIDWORD(this->f08[3]) = 1;
  HIDWORD(this->f08[5]) = 1;
  LODWORD(this->f08[11]) = 0;
  LODWORD(this->f08[28]) = a2;
  *(_OWORD *)&this->f08[35] = 0u;
  *(_OWORD *)&this->f08[37] = 0u;
  *(_OWORD *)&this->f08[39] = 0u;
  *(_OWORD *)&this->f08[41] = 0u;
  *(_OWORD *)this->f160 = 0u;
  this->f160[2] = 0;
  this->f160[3] = 0x3FF0000000000000LL;
  *(_OWORD *)&this->f160[4] = 0u;
  *(_OWORD *)&this->f160[6] = 0u;
  HIDWORD(this->f08[7]) = 7;
  LODWORD(this->f160[8]) = 0;
  LODWORD(this->f160[18]) = 0;
  this->f160[10] = 0;
  this->f160[11] = 0;
  this->f08[10] = 0x200000001LL;
  return (__int64)this;
}
