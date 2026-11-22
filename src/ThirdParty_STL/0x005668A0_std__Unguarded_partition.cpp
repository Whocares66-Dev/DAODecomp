#include <algorithm>
struct Elem12 { unsigned data[3]; };
struct Predicate { bool operator()(const Elem12& a, const Elem12& b) const { return a.data[1] < b.data[1]; } };
// FUNCTION: 0x005668A0 std::_Unguarded_partition
template std::pair<Elem12*, Elem12*> std::_Unguarded_partition(Elem12*, Elem12*, Predicate);
