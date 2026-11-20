#include <vector>
#include <algorithm>
struct Elem8 { int a, b; __forceinline Elem8& operator=(const Elem8& rhs) { const volatile Elem8& src = rhs; int x = src.a, y = src.b; a = x; b = y; return *this; } };
// FUNCTION: 0x0068F1C0 std::fill
template void std::fill<std::vector<Elem8>::iterator, Elem8>(std::vector<Elem8>::iterator, std::vector<Elem8>::iterator, const Elem8&);

