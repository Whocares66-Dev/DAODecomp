#include <map>
#include <string>
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
struct Value { int a, b; };
// FUNCTION: 0x005E55B0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,Value>>::erase
template class std::_Tree<std::_Tmap_traits<std::wstring,Value,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,Value> >,false> >;

