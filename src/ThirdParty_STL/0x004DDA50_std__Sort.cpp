#include <algorithm>
struct Elem12 { int a, b, c; };
typedef bool (*Elem12Less)(const Elem12&, const Elem12&);
// FUNCTION: 0x004DDA50 std::_Sort
template void std::_Sort(Elem12*, Elem12*, int, Elem12Less);
