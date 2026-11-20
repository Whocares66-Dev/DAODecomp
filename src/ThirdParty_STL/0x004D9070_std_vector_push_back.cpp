#include <vector>
namespace ECBase { template<class T> struct ECDynArray { int d[4]; bool operator==(const ECDynArray& o) const { return d[0] == o.d[0]; } bool operator<(const ECDynArray& o) const { return d[0] < o.d[0]; } }; }
// FUNCTION: 0x004D9070 std::vector<ECBase::ECDynArray<int> >::push_back
template class std::vector<ECBase::ECDynArray<int> >;
