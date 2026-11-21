#include <map>
#include <string>
struct RefHandle { int value[2]; };
typedef std::map<std::wstring, RefHandle> Map;
typedef std::pair<Map::iterator, bool> Result;
// FUNCTION: 0x00810640 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,RefHandle>>::insert
Result (Map::*insert_one)(const Map::value_type&) = &Map::insert;
