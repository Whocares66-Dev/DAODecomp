#include <algorithm>
struct CCWayPoint;
struct Pred { bool operator()(CCWayPoint* a, CCWayPoint* b) const { return a < b; } };
// FUNCTION: 0x0076AD50 std::_Sort
template void std::_Sort(CCWayPoint**, CCWayPoint**, int, Pred);
