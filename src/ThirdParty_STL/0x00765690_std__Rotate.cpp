#include <algorithm>
namespace GameModePartyPicker {
struct StageEntry {
    unsigned int creature; void* clone; int state, sortKey; bool isLeader; int addAnimation, removeAnimation, addSound, removeSound, slot, stature, vfx, vfxHandle;
    ~StageEntry();
};
}
using GameModePartyPicker::StageEntry;
// FUNCTION: 0x00765690 std::_Rotate<GameModePartyPicker::StageEntry *,int,GameModePartyPicker::StageEntry>
template void std::_Rotate(StageEntry*, StageEntry*, StageEntry*, int*, StageEntry*);
