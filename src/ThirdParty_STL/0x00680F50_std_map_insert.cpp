#include <map>
#include <string>
typedef std::map<std::wstring, unsigned int> Map;
typedef std::pair<Map::iterator, bool> Result;
// FUNCTION: 0x00680F50 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,unsigned int>>::insert
Result (Map::*insert_one)(const Map::value_type&) = &Map::insert;
