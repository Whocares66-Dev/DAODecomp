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

// FUNCTION: 0x00514FF0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,float>>::_Tidy
template class std::map<std::wstring,float >; template class std::_Tree<std::_Tmap_traits<std::wstring,float,std::less<std::wstring >,std::allocator<std::pair<const std::wstring,float > >,false > >;
