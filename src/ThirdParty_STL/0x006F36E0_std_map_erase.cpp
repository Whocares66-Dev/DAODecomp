#include <vector>
#include <map>
#include <string>
template<> std::basic_string<wchar_t>::~basic_string();
template<> std::vector<std::wstring>::~vector();
// FUNCTION: 0x006F36E0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,std::vector<std::basic_string<wchar_t>>>>::erase
template class std::map<std::wstring,std::vector<std::wstring> >;
template class std::_Tree<std::_Tmap_traits<std::wstring,std::vector<std::wstring>,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,std::vector<std::wstring> > >,false> >;

