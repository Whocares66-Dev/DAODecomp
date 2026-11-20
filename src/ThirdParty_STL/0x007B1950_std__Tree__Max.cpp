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

struct Pair8 { int d[2];   bool operator==(const Pair8& o) const { return d[0] == o.d[0]; } bool operator<(const Pair8& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x007B1950 std::_Tree<std::_Tmap_traits<unsigned int,Pair8>>::_Max
template class std::_Tree<std::_Tmap_traits<unsigned int,Pair8,std::less<unsigned int >,std::allocator<std::pair<const unsigned int,Pair8 > >,false > >;
