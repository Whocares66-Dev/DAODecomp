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

struct RefHandle { int a, b; };

// FUNCTION: 0x00810420 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,RefHandle>>::_Insert
template class std::map<std::wstring,RefHandle >; template class std::_Tree<std::_Tmap_traits<std::wstring,RefHandle,std::less<std::wstring >,std::allocator<std::pair<const std::wstring,RefHandle > >,false > >;

