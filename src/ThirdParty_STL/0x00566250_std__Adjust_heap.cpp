#include <algorithm>
struct Elem12 { unsigned int a, key, c; };
struct Pred { bool operator()(const Elem12& x, const Elem12& y) const { return x.key < y.key; } };
// FUNCTION: 0x00566250 std::_Adjust_heap
template void std::_Adjust_heap(Elem12*, int, int, Elem12, Pred);
