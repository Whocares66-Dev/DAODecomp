#include <vector>
struct Elem { int d[8]; bool operator==(const Elem& o) const { return d[0] == o.d[0]; } bool operator<(const Elem& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x005F1B90 std::vector<Elem>::_Ucopy
template class std::vector<Elem>;
