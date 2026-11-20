#include <vector>
namespace GameModePartyPicker { struct StageEntry { int d[13]; ~StageEntry(); bool operator==(const StageEntry& o) const { return d[0] == o.d[0]; } bool operator<(const StageEntry& o) const { return d[0] < o.d[0]; } }; }
// FUNCTION: 0x007697B0 std::vector<GameModePartyPicker::StageEntry>::erase
template class std::vector<GameModePartyPicker::StageEntry>;

