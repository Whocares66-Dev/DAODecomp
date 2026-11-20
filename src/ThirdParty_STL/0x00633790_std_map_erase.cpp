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

struct PartyStoredItem { int d[3];   bool operator==(const PartyStoredItem& o) const { return d[0] == o.d[0]; } bool operator<(const PartyStoredItem& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00633790 std::_Tree<std::_Tmap_traits<unsigned int,PartyStoredItem>>::erase
template class std::map<unsigned int,PartyStoredItem >; template class std::_Tree<std::_Tmap_traits<unsigned int,PartyStoredItem,std::less<unsigned int >,std::allocator<std::pair<const unsigned int,PartyStoredItem > >,false > >;
