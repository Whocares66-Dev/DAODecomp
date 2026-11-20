#include <vector>
namespace OnlineFeatures { struct Achievement { int d[73]; bool operator==(const Achievement& o) const { return d[0] == o.d[0]; } bool operator<(const Achievement& o) const { return d[0] < o.d[0]; } }; }
// FUNCTION: 0x008734D0 std::vector<OnlineFeatures::Achievement>::_Ucopy
template class std::vector<OnlineFeatures::Achievement>;
