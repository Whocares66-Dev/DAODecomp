#include <map>
#include <string>
struct Value { int a, b, c; };
// FUNCTION: 0x00599F30 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,Value>>::_Insert
template class std::map<std::wstring,Value>; template class std::_Tree<std::_Tmap_traits<std::wstring,Value,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,Value> >,false> >;
