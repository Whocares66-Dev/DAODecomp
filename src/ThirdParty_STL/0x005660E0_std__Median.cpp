#include <algorithm>
struct Elem12 { int data[3]; };
struct Predicate { bool operator()(const Elem12&, const Elem12&) const; };
// FUNCTION: 0x005660E0 std::_Median
template void std::_Median(Elem12*, Elem12*, Elem12*, Predicate);
