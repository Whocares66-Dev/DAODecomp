#include <vector>
struct Elem12 { int d[3]; bool operator==(const Elem12& o) const { return d[0] == o.d[0]; } bool operator<(const Elem12& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x007B0CE0 std::vector<std::vector<Elem12> >::_Ufill
template class std::vector<std::vector<Elem12> >;
