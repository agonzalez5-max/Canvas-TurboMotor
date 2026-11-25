// label: PWAILIANetwork_v6
// addr: 0x102023e1c
// vfunc_source: decompile
__int64 __fastcall sub_102023E1C(_QWORD *a1, unsigned int a2, __int64 a3)
{
  __int64 v6; // x8
  int v7; // w0
  __int64 v8; // x20
  _DWORD *v9; // x9
  _DWORD *v10; // x12
  __int64 v11; // x10
  _QWORD *v12; // x8
  __int64 v13; // x2
  _DWORD *v14; // x13
  __int128 v15; // q0
  __int64 v16; // x0
  __int128 v18; // [xsp+0h] [xbp-40h] BYREF
  int v19; // [xsp+10h] [xbp-30h]

  v6 = a1[1];
  *(_DWORD *)(v6 + 56) = 0;
  sub_10311C9FC(a1: v6 + 64);
  v7 = (*(__int64 (__fastcall **)(_QWORD *))(*a1 + 16LL))(a1);
  v8 = 0;
  if ( (a2 & 0x80000000) == 0 && v7 > (int)a2 )
  {
    v9 = *(_DWORD **)a3;
    v10 = *(_DWORD **)(a3 + 8);
    v11 = (__int64)v10 - *(_QWORD *)a3;
    if ( (unsigned __int64)(v11 >> 2) > 4 )
      return 0;
    v12 = (_QWORD *)a1[1];
    v13 = *(unsigned int *)(v12[1] + 4LL * a2);
    if ( v9 != v10 )
    {
      v14 = *(_DWORD **)a3;
      while ( (*v14 & 0x80000000) == 0 )
      {
        if ( ++v14 == v10 )
        {
          *(_QWORD *)((char *)&v18 + 4) = 0x100000001LL;
          HIDWORD(v18) = 1;
          v19 = (unsigned __int64)v11 >> 2;
          LODWORD(v18) = *v9;
          if ( (unsigned __int64)(v11 >> 2) >= 2 )
          {
            DWORD1(v18) = v9[1];
            if ( v11 != 8 )
            {
              DWORD2(v18) = v9[2];
              if ( v11 == 16 )
                HIDWORD(v18) = v9[3];
            }
          }
          goto LABEL_13;
        }
      }
      return 0;
    }
    *(_QWORD *)&v15 = 0x100000001LL;
    *((_QWORD *)&v15 + 1) = 0x100000001LL;
    v18 = v15;
    v19 = (unsigned __int64)v11 >> 2;
LABEL_13:
    v8 = 1;
    v16 = ailiaSetInputBlobShape(a1: *v12, a2: &v18, a3: v13, a4: 1);
    if ( (_DWORD)v16 != 0 )
    {
      sub_102023988(a1: a1[1], a2: v16);
      return 0;
    }
  }
  return v8;
}
