#include <algorithm>
struct Elem12 { int a, b, c; };
typedef bool (*Elem12Less)(const Elem12&, const Elem12&);

// FUNCTION: 0x004D9C50 std::_Sort_heap
template void std::_Sort_heap<Elem12*, Elem12Less>(Elem12*, Elem12*, Elem12Less);
