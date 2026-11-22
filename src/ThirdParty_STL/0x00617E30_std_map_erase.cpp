#include <map>
struct LodMapTraits { int d[4]; bool operator<(const LodMapTraits& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x00617E30 std::_Tree<std::_Tmap_traits<int,LodMapTraits>>::erase
template class std::map<int,LodMapTraits>; template class std::_Tree<std::_Tmap_traits<int,LodMapTraits,std::less<int>,std::allocator<std::pair<const int,LodMapTraits> >,false> >;
