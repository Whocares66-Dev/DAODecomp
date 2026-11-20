#include <vector>
struct Elem16 { int d[4]; ~Elem16(); bool operator==(const Elem16& o) const { return d[0] == o.d[0]; } bool operator<(const Elem16& o) const { return d[0] < o.d[0]; } };

// FUNCTION: 0x008244B0 std::vector<Elem16>::erase
template class std::vector<Elem16>;
