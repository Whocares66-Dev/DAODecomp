#include <vector>
struct AbilityHeader { int d[8]; bool operator==(const AbilityHeader& o) const { return d[0] == o.d[0]; } bool operator<(const AbilityHeader& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x006AE4E0 std::vector<AbilityHeader>::_Ucopy
template class std::vector<AbilityHeader>;
