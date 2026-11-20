// std::basic_streambuf<wchar_t>::_Gnavail: number of elements left in the read buffer (0 when there is no buffer).
// The compiler's own code: the VC8 <streambuf> header is what the game used.
#include <streambuf>

// FUNCTION: 0x004E1290 std::basic_streambuf<wchar_t,std::char_traits<wchar_t> >::_Gnavail
template class std::basic_streambuf<wchar_t, std::char_traits<wchar_t> >;
