#include <map>
#include <string>
struct Value { int data[4]; };
typedef std::map<std::wstring, Value> Map;
typedef std::pair<Map::iterator, bool> Result;
// FUNCTION: 0x006F5EA0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,Value>>::insert
Result (Map::*insert_one)(const Map::value_type&) = &Map::insert;
