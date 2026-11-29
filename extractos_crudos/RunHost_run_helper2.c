// label: RunHost_run_helper2
// addr: 0x102a57780
// vfunc_source: decompile
__int64 __fastcall boost::detail::function::void_function_obj_invoker<boost::_bi::bind_t<boost::_bi::unspecified,boost::_mfi::mf<void (Motor::ExtensionFilterModule::*)(void),void,Motor::ExtensionFilterModule>,boost::_bi::list<boost::_bi::value<Motor::ExtensionFilterModule*>>>,void>::invoke(
        boost::detail::function::void_function_obj_invoker<boost::_bi::bind_t<boost::_bi::unspecified, boost::_mfi::mf<void (Motor::ExtensionFilterModule::*)(void), void, Motor::ExtensionFilterModule>, boost::_bi::list<boost::_bi::value<Motor::ExtensionFilterModule*>>>, void> *this,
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
