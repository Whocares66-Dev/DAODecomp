#include <map>
struct LodValue { int d[4]; bool operator==(const LodValue& o) const { return d[0] == o.d[0]; } bool operator<(const LodValue& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x006175C0 std::_Tree<std::_Tmap_traits<unsigned int,LodValue>>::equal_range
template class std::map<unsigned int,LodValue>; template class std::_Tree<std::_Tmap_traits<unsigned int,LodValue,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,LodValue> >,false> >;
