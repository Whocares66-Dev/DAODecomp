#include <vector>
#include <string>
template<> void std::vector<std::wstring>::_Destroy(std::wstring*, std::wstring*);
// FUNCTION: 0x0069C7D0 std::vector<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >,std::allocator<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > > >::operator=
template class std::vector<std::wstring>;
