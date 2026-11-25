// label: PWAILIANetwork_v7
// addr: 0x102023f4c
// vfunc_source: decompile
__int64 __fastcall sub_102023F4C(_QWORD *a1, __int64 *a2, __int128 *a3)
{
  __int64 v6; // x8
  __int64 v7; // x22
  __int64 v8; // x8
  __int64 v9; // x9
  _QWORD *v10; // x10
  __int64 v11; // x22
  unsigned __int64 v12; // x23
  __int64 v13; // x0
  __int64 v14; // x1
  __int64 v15; // x0
  __int64 v16; // x21
  __int64 v17; // x23
  unsigned __int64 v18; // x22
  __int64 v19; // x21
  __int64 v20; // x23
  __int64 v21; // x22
  int *v22; // x8
  unsigned int v23; // w25
  int v24; // t1
  std::vector<unsigned int> *v25; // x22
  __int64 BlobData; // x1
  __int128 v27; // q1
  __int64 v28; // x8
  void *__p; // [xsp+8h] [xbp-78h] BYREF
  int *v31; // [xsp+10h] [xbp-70h]
  __int64 v32; // [xsp+18h] [xbp-68h]
  __int128 v33; // [xsp+20h] [xbp-60h] BYREF
  __int64 v34; // [xsp+30h] [xbp-50h]

  v6 = a1[1];
  *(_DWORD *)(v6 + 56) = 0;
  sub_10311C9FC(a1: v6 + 64);
  v7 = 0;
  v9 = *a2;
  v8 = a2[1];
  v10 = (_QWORD *)a1[1];
  if ( 0xAAAAAAAAAAAAAAABLL * ((v8 - *a2) >> 3) != (__int64)(v10[2] - v10[1]) >> 2 )
    return v7;
  if ( v8 != v9 )
  {
    v11 = 0;
    v12 = 0;
    while ( 1 )
    {
      if ( ((*(_QWORD *)(v9 + v11 + 8) - *(_QWORD *)(v9 + v11)) & 0x3FFFFFFFCLL) != 0 )
      {
        v13 = ailiaSetInputBlobData(a1: *(_QWORD *)a1[1]);
        if ( (_DWORD)v13 != 0 )
        {
          v14 = v13;
          v15 = a1[1];
LABEL_25:
          sub_102023988(a1: v15, a2: v14);
          return 0;
        }
        v9 = *a2;
        v8 = a2[1];
      }
      ++v12;
      v11 += 24;
      if ( v12 >= 0xAAAAAAAAAAAAAAABLL * ((v8 - v9) >> 3) )
      {
        v10 = (_QWORD *)a1[1];
        break;
      }
    }
  }
  v14 = ailiaUpdate(a1: *v10);
  v15 = a1[1];
  if ( (_DWORD)v14 != 0 )
    goto LABEL_25;
  v17 = *(_QWORD *)(v15 + 32);
  v16 = *(_QWORD *)(v15 + 40);
  v18 = (v16 - v17) >> 2;
  sub_1009849A4(a1: &v33, a2: v18);
  if ( v16 == v17 )
  {
LABEL_23:
    v27 = *a3;
    *a3 = v33;
    v33 = v27;
    v28 = *((_QWORD *)a3 + 2);
    *((_QWORD *)a3 + 2) = v34;
    v34 = v28;
    v7 = 1;
  }
  else
  {
    v19 = 0;
    if ( v18 <= 1 )
      v20 = 1;
    else
      v20 = v18;
    while ( 1 )
    {
      v21 = v33;
      __p = nullptr;
      v31 = nullptr;
      v32 = 0;
      if ( (*(unsigned int (__fastcall **)(_QWORD *, __int64, void **))(*a1 + 40LL))(a1, a2: v19, a3: &__p) == 0 )
        break;
      v22 = (int *)__p;
      v23 = 1;
      while ( v22 != v31 )
      {
        v24 = *v22++;
        v23 *= v24;
      }
      v25 = (std::vector<unsigned int> *)(v21 + 24 * v19);
      std::vector<unsigned int>::resize(this: v25, __sz: v23);
      if ( v23 != 0 )
      {
        BlobData = ailiaGetBlobData(
                     a1: *(_QWORD *)a1[1],
                     a2: v25->__begin_,
                     a3: 4 * v23,
                     a4: *(unsigned int *)(*(_QWORD *)(a1[1] + 32LL) + 4 * v19));
        if ( (_DWORD)BlobData != 0 )
        {
          sub_102023988(a1: a1[1], a2: BlobData);
          break;
        }
      }
      if ( __p != nullptr )
      {
        v31 = (int *)__p;
        operator delete(__p);
      }
      if ( ++v19 == v20 )
        goto LABEL_23;
    }
    if ( __p != nullptr )
    {
      v31 = (int *)__p;
      operator delete(__p);
    }
    v7 = 0;
  }
  __p = &v33;
  `std::vector<std::string>::__destroy_vector::operator()[abi:v160006]`(a1: &__p);
  return v7;
}
