#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

template<> std::basic_string<wchar_t>::~basic_string();

// FUNCTION: 0x004814A0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,std::basic_string<wchar_t>>>::erase
template class std::map<std::wstring,std::wstring >; template class std::_Tree<std::_Tmap_traits<std::wstring,std::wstring,std::less<std::wstring >,std::allocator<std::pair<const std::wstring,std::wstring > >,false > >;

