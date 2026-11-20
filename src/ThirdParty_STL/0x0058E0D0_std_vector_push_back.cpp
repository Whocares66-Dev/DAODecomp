#include <vector>
struct Elem36 { int d[9]; bool operator==(const Elem36& o) const { return d[0] == o.d[0]; } bool operator<(const Elem36& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x0058E0D0 std::vector<Elem36>::push_back
template class std::vector<Elem36>;
