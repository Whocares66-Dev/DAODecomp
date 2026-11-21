#include <map>
#include <string>
typedef std::map<std::wstring, std::wstring> Map;
// FUNCTION: 0x00481F50 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,std::basic_string<wchar_t>>>::insert
Map::iterator use(Map& m, const Map::value_type& v) { return m.insert(v).first; }
