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

struct Elem8 { int d[3];   bool operator==(const Elem8& o) const { return d[0] == o.d[0]; } bool operator<(const Elem8& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00599BA0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,Elem8>>::_Buynode
template class std::map<std::wstring,Elem8 >; template class std::_Tree<std::_Tmap_traits<std::wstring,Elem8,std::less<std::wstring >,std::allocator<std::pair<const std::wstring,Elem8 > >,false > >;

