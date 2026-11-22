#include <map>
#include <string>
template<> std::basic_string<wchar_t>::~basic_string();
struct Value { int data[3]; };
// FUNCTION: 0x00575C60 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,Value>>::erase
template class std::_Tree<std::_Tmap_traits<std::wstring,Value,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,Value> >,false> >;
