// Candidate for 0x0040A750 std::basic_ostream<wchar_t,std::char_traits<wchar_t>>::_Osfx.
// Standard-library function: the real <ostream> header, explicitly instantiated.
// Sentry-free suffix: flushes the stream if its flags have unitbuf set.
#include <ostream>

// FUNCTION: 0x0040A750 std::basic_ostream<wchar_t,std::char_traits<wchar_t>>::_Osfx
template class std::basic_ostream<wchar_t, std::char_traits<wchar_t> >;
