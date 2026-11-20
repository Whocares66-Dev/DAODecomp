#include <algorithm>
struct NxSweepQueryHit { int d[4]; bool operator==(const NxSweepQueryHit& o) const { return d[0] == o.d[0]; } bool operator<(const NxSweepQueryHit& o) const { return d[0] < o.d[0]; } };
namespace std { template<class I, class O> O* _Copy_backward(I* first, I* last, O* dest) { return std::copy_backward(first,last,dest); } }
template NxSweepQueryHit* std::_Copy_backward<NxSweepQueryHit,NxSweepQueryHit>(NxSweepQueryHit*, NxSweepQueryHit*, NxSweepQueryHit*);
// FUNCTION: 0x00822DC0 std::_Copy_backward<NxSweepQueryHit*,NxSweepQueryHit*>
