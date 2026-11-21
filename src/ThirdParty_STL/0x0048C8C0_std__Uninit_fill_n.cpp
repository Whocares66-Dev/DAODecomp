#include <vector>
namespace Online { struct DatedRecord { int d[37]; bool operator==(const DatedRecord& o) const { return d[0] == o.d[0]; } bool operator<(const DatedRecord& o) const { return d[0] < o.d[0]; } }; }
// FUNCTION: 0x0048C8C0 std::vector<Online::DatedRecord>::_Ufill
template class std::vector<Online::DatedRecord>;
