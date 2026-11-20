#include <vector>
namespace CCModule { struct AreaListEntry { int d[11]; bool operator==(const AreaListEntry& o) const { return d[0] == o.d[0]; } bool operator<(const AreaListEntry& o) const { return d[0] < o.d[0]; } }; }
// FUNCTION: 0x00603960 std::vector<CCModule::AreaListEntry>::_Ucopy
template class std::vector<CCModule::AreaListEntry>;
