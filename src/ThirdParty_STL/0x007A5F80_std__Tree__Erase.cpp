#include <set>
struct Elem12 { int a, b, c; bool operator<(const Elem12& other) const { return a < other.a; } };
// FUNCTION: 0x007A5F80 std::_Tree<Elem12>::_Erase
template class std::set<Elem12>;
