// std::basic_streambuf<wchar_t>::_Pnavail: number of elements available in the write buffer.
// The compiler's own code: the VC8 <streambuf> header is what the game used.
#include <streambuf>

// FUNCTION: 0x004D3710 std::basic_streambuf<wchar_t,std::char_traits<wchar_t> >::_Pnavail
template class std::basic_streambuf<wchar_t, std::char_traits<wchar_t> >;
