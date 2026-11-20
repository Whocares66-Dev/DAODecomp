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

struct Elem28 { int d[7];   bool operator==(const Elem28& o) const { return d[0] == o.d[0]; } bool operator<(const Elem28& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x005D0E40 std::_Tree<std::_Tmap_traits<Elem28,Elem28>>::_Insert
template class std::map<Elem28,Elem28 >; template class std::_Tree<std::_Tmap_traits<Elem28,Elem28,std::less<Elem28 >,std::allocator<std::pair<const Elem28,Elem28 > >,false > >;
