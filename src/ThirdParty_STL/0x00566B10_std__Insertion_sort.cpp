#include <algorithm>
struct Elem12 { int a; unsigned int key; int c; };
struct Pred { bool operator()(const Elem12& a, const Elem12& b) const { return a.key < b.key; } };
// FUNCTION: 0x00566B10 std::_Insertion_sort<Elem12*>
template void std::_Insertion_sort(Elem12*, Elem12*, Pred);
