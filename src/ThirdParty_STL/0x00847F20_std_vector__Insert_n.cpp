#include <vector>
struct Elem24 { int d[6]; bool operator==(const Elem24& o) const { return d[0] == o.d[0]; } bool operator<(const Elem24& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x00847F20 std::vector<Elem24>::_Insert_n
template class std::vector<Elem24>;
