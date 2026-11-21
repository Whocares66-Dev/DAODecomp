#include <algorithm>
#include <functional>
namespace GameModePartyPicker {
struct StageEntry { int data[13]; bool operator<(const StageEntry& other) const { return data[3] < other.data[3]; } };
}
// FUNCTION: 0x00769F60 std::_Sort<GameModePartyPicker::StageEntry *,int,std::less<GameModePartyPicker::StageEntry>>
template void std::_Sort(GameModePartyPicker::StageEntry*, GameModePartyPicker::StageEntry*, int, std::less<GameModePartyPicker::StageEntry>);
