// label: RunHost_run_helper1
// addr: 0x102a576ec
// vfunc_source: decompile
__int64 __fastcall boost::detail::function::functor_manager<boost::_bi::bind_t<boost::_bi::unspecified,boost::_mfi::mf<void (Planeswalker::PWExtensionFilterModule::*)(void),void,Planeswalker::PWExtensionFilterModule>,boost::_bi::list<boost::_bi::value<Planeswalker::PWExtensionFilterModule*>>>>::manage(
        __int64 result,
        __int64 a2,
        int a3)
{
  __int64 v4; // x20
  __int128 v5; // q0

  v4 = result;
  if ( a3 <= 1 )
  {
    if ( (unsigned int)a3 <= 1 )
    {
      v5 = *(_OWORD *)result;
      *(_QWORD *)(a2 + 16) = *(_QWORD *)(result + 16);
      *(_OWORD *)a2 = v5;
      return result;
    }
    goto LABEL_7;
  }
  if ( a3 == 2 )
    return result;
  if ( a3 != 3 )
  {
LABEL_7:
    *(_QWORD *)a2 = &`typeinfo for'boost::_bi::bind_t<boost::_bi::unspecified,boost::_mfi::mf<void (Planeswalker::PWExtensionFilterModule::*)(void),void,Planeswalker::PWExtensionFilterModule>,boost::_bi::list<boost::_bi::value<Planeswalker::PWExtensionFilterModule*>>>;
    *(_WORD *)(a2 + 8) = 0;
    return result;
  }
  result = `std::type_info::operator==[abi:ne180100]`(
             this: *(std::type_info **)a2,
             a2: (const std::type_info *)&`typeinfo for'boost::_bi::bind_t<boost::_bi::unspecified,boost::_mfi::mf<void (Planeswalker::PWExtensionFilterModule::*)(void),void,Planeswalker::PWExtensionFilterModule>,boost::_bi::list<boost::_bi::value<Planeswalker::PWExtensionFilterModule*>>>);
  if ( (_DWORD)result != 0 )
    *(_QWORD *)a2 = v4;
  else
    *(_QWORD *)a2 = 0;
  return result;
}
