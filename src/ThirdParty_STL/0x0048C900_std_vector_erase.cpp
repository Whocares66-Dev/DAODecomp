#include <vector>
#include <string>
namespace Online { struct DatedRecord { int d[37]; ~DatedRecord(); bool operator==(const DatedRecord& o) const { return d[0] == o.d[0]; } bool operator<(const DatedRecord& o) const { return d[0] < o.d[0]; } }; }
// FUNCTION: 0x0048C900 std::vector<Online::DatedRecord>::erase
template class std::vector<Online::DatedRecord>;
