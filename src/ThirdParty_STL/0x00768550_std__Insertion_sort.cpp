namespace GameModePartyPicker {
class StageEntry {
public:
    unsigned int creature; void* clone; int state; int sortKey; bool isLeader;
    int addAnimation, removeAnimation, addSound, removeSound, slot, stature, vfx, vfxHandle;
    ~StageEntry();
};
}
using GameModePartyPicker::StageEntry;
namespace GameModePartyPicker { inline bool __stdcall operator<(StageEntry a, StageEntry b) { return a.sortKey < b.sortKey; } }
#include <algorithm>
#include <functional>
// FUNCTION: 0x00768550 std::_Insertion_sort<GameModePartyPicker::StageEntry *,std::less<GameModePartyPicker::StageEntry>>
template void std::_Insertion_sort(StageEntry*, StageEntry*, std::less<StageEntry>);

