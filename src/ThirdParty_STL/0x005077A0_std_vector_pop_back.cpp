#include <xutility>
#define inline __forceinline
#include <xmemory>
#undef inline
#include <vector>
#include <string>
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();
// FUNCTION: 0x005077A0 std::vector<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >,std::allocator<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > > >::pop_back
template void std::vector<std::wstring>::pop_back();

