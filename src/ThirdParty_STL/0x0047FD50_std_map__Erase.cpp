#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string(); }
#include <map>
// FUNCTION: 0x0047FD50 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,std::basic_string<wchar_t>>>::_Erase
template class std::map<std::wstring, std::wstring>; template class std::_Tree<std::_Tmap_traits<std::wstring, std::wstring, std::less<std::wstring>, std::allocator<std::pair<const std::wstring, std::wstring> >, false> >;
