#include <map>
struct LodMapTraits { int d[4]; bool operator==(const LodMapTraits& o) const { return d[0] == o.d[0]; } bool operator<(const LodMapTraits& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x00617270 std::_Tree<LodMapTraits>::_Lrotate
template class std::map<int, LodMapTraits>;
