#include <algorithm>
#include <functional>
namespace GameModePartyPicker {
struct StageEntry { int pad[13]; bool operator<(const StageEntry& other) const { return pad[0] < other.pad[0]; } };
}
// FUNCTION: 0x007696F0 std::_Sort_heap<GameModePartyPicker::StageEntry *,std::less<GameModePartyPicker::StageEntry>>
template void std::_Sort_heap<GameModePartyPicker::StageEntry*, std::less<GameModePartyPicker::StageEntry>>(GameModePartyPicker::StageEntry*, GameModePartyPicker::StageEntry*, std::less<GameModePartyPicker::StageEntry>);
