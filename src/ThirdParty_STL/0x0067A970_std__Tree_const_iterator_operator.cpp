#include <map>
struct LodMapTraits { int d[1]; bool operator==(const LodMapTraits& o) const { return d[0] == o.d[0]; } bool operator<(const LodMapTraits& o) const { return d[0] < o.d[0]; } };

typedef std::map<int, LodMapTraits>::const_iterator LodCIt;

// FUNCTION: 0x0067A970 std::_Tree<std::_Tmap_traits<int,LodMapTraits>>::const_iterator::_Inc
void (LodCIt::*g_IncLod)() = &LodCIt::_Inc;

