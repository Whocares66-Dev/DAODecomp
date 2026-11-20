#include <map>
#include <string>
struct Value { int a, b; Value(const Value&); Value(); bool operator==(const Value& o) const { return a == o.a; } bool operator<(const Value& o) const { return a < o.a; } };
// FUNCTION: 0x00810170 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,Value>>::_Buynode
template class std::_Tree<std::_Tmap_traits<std::wstring,Value,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,Value> >,false> >;
