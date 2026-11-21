#include <map>
#include <string>
typedef std::map<std::wstring, bool> Map;
typedef std::pair<Map::iterator, bool> Result;
// FUNCTION: 0x0088F280 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,bool>>::insert
Result (Map::*insert_one)(const Map::value_type&) = &Map::insert;
