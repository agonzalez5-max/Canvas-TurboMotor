// label: PWAILIANetwork_v5
// addr: 0x102023d68
// vfunc_source: decompile
__int64 __fastcall sub_102023D68(_QWORD *a1, unsigned int a2, _QWORD *a3)
{
  __int64 v6; // x8
  int v7; // w8
  __int64 result; // x0
  __int64 BlobShape; // x0
  _BYTE v10[20]; // [xsp+Ch] [xbp-34h] BYREF

  a3[1] = *a3;
  v6 = a1[1];
  *(_DWORD *)(v6 + 56) = 0;
  sub_10311C9FC(a1: v6 + 64);
  v7 = (*(__int64 (__fastcall **)(_QWORD *))(*a1 + 32LL))(a1);
  result = 0;
  if ( (a2 & 0x80000000) == 0 && v7 > (int)a2 )
  {
    BlobShape = ailiaGetBlobShape(
                  a1: *(_QWORD *)a1[1],
                  a2: v10,
                  a3: *(unsigned int *)(*(_QWORD *)(a1[1] + 32LL) + 4LL * a2),
                  a4: 1);
    if ( (_DWORD)BlobShape != 0 )
    {
      sub_102023988(a1: a1[1], a2: BlobShape);
      return 0;
    }
    else
    {
      sub_102023CB0(a1: v10, a2: a3);
      return 1;
    }
  }
  return result;
}
