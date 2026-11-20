#include <map>
struct PartyStoredItem { int d[3]; bool operator==(const PartyStoredItem& o) const { return d[0] == o.d[0]; } bool operator<(const PartyStoredItem& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x006314D0 std::_Tree<std::_Tmap_traits<unsigned int,PartyStoredItem>>::find
template class std::_Tree<std::_Tmap_traits<unsigned int,PartyStoredItem,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,PartyStoredItem> >,false> >;
