#include <map>
#include <string>
struct Range { float min, max; };
typedef std::map<std::wstring, Range> Map;
typedef std::pair<Map::iterator, bool> Result;
// FUNCTION: 0x006F87B0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,Range>>::insert
Result (Map::*insert_one)(const Map::value_type&) = &Map::insert;
