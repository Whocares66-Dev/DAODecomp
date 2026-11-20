#include <algorithm>
struct Elem12 { unsigned int a, b, c; bool operator<(const Elem12& rhs) const { return b < rhs.b; } };
// FUNCTION: 0x00565CF0 std::_Push_heap
template void std::_Push_heap(Elem12*, int, int, Elem12);
