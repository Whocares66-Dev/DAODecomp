#include <algorithm>
struct Elem12 { int a; unsigned int b; int c; bool operator<(const Elem12& x) const { return b < x.b; } };
// FUNCTION: 0x00565B30 std::_Med3
 template void std::_Med3(Elem12*, Elem12*, Elem12*);
