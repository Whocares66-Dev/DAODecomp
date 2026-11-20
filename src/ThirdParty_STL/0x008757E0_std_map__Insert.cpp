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

struct Elem8 { int d[2];   bool operator==(const Elem8& o) const { return d[0] == o.d[0]; } bool operator<(const Elem8& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x008757E0 std::_Tree<std::_Tmap_traits<Elem8,Elem8>>::_Insert
template class std::map<Elem8,Elem8 >; template class std::_Tree<std::_Tmap_traits<Elem8,Elem8,std::less<Elem8 >,std::allocator<std::pair<const Elem8,Elem8 > >,false > >;
