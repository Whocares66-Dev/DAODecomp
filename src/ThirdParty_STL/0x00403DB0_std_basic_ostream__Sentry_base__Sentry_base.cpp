// Candidate for 0x00403DB0 std::basic_ostream<wchar_t,std::char_traits<wchar_t>>::_Sentry_base::~_Sentry_base.
// Standard-library function: the real <ostream> header, explicitly instantiated.
// Destroys the sentry: if the stream has a stream buffer, unlock it.
#include <ostream>

// FUNCTION: 0x00403DB0 std::basic_ostream<wchar_t,std::char_traits<wchar_t>>::_Sentry_base::~_Sentry_base
template class std::basic_ostream<wchar_t, std::char_traits<wchar_t> >::_Sentry_base;
