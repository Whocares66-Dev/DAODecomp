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

struct Elem60 { int d[15];   bool operator==(const Elem60& o) const { return d[0] == o.d[0]; } bool operator<(const Elem60& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x007DE5B0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,Elem60>>::_Insert
template class std::map<std::wstring,Elem60 >; template class std::_Tree<std::_Tmap_traits<std::wstring,Elem60,std::less<std::wstring >,std::allocator<std::pair<const std::wstring,Elem60 > >,false > >;
