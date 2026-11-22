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

struct Value8 { int a, b; };
// FUNCTION: 0x006F85A0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,Value8>>::_Insert
template class std::map<std::wstring,Value8 >; template class std::_Tree<std::_Tmap_traits<std::wstring,Value8,std::less<std::wstring >,std::allocator<std::pair<const std::wstring,Value8 > >,false > >;

