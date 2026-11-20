#include <vector>
struct Elem8 { int a, b; bool operator==(const Elem8& x) const { return a==x.a && b==x.b; } bool operator<(const Elem8& x) const { return a<x.a; } };
// FUNCTION: 0x005CD480 std::vector<Elem8>::erase
template class std::vector<Elem8>;
