// label: RunHost_run_helper2
// addr: 0x102a57780
// vfunc_source: decompile
__int64 __fastcall boost::detail::function::void_function_obj_invoker<boost::_bi::bind_t<boost::_bi::unspecified,boost::_mfi::mf<void (Planeswalker::PWExtensionFilterModule::*)(void),void,Planeswalker::PWExtensionFilterModule>,boost::_bi::list<boost::_bi::value<Planeswalker::PWExtensionFilterModule*>>>,void>::invoke(
        boost::detail::function::void_function_obj_invoker<boost::_bi::bind_t<boost::_bi::unspecified, boost::_mfi::mf<void (Planeswalker::PWExtensionFilterModule::*)(void), void, Planeswalker::PWExtensionFilterModule>, boost::_bi::list<boost::_bi::value<Planeswalker::PWExtensionFilterModule*>>>, void> *this,
        function_buffer *a2)
{
  __int64 v2; // x9
  __int64 (__fastcall *v3)(_QWORD *); // x1
  _QWORD *v4; // x0

  v2 = *((_QWORD *)this + 1);
  v3 = *(__int64 (__fastcall **)(_QWORD *))this;
  v4 = (_QWORD *)(*((_QWORD *)this + 2) + (v2 >> 1));
  if ( (v2 & 1) != 0 )
    v3 = *(__int64 (__fastcall **)(_QWORD *))(*v4 + (unsigned int)v3);
  return v3(a1: v4);
}
