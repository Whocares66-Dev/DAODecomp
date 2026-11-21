#include <vector>
struct Elem12 { int d[3]; ~Elem12(); bool operator==(const Elem12& o) const { return d[0]==o.d[0]; } bool operator<(const Elem12& o) const { return d[0]<o.d[0]; } };
// FUNCTION: 0x00825550 std::vector<Elem12>::_Insert_n
template class std::vector<Elem12>;
