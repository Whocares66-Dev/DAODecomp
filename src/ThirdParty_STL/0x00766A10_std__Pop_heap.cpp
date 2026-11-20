#include <algorithm>
namespace GameModePartyPicker {
class StageEntry {
public:
    unsigned int creature;
    void* clone;
    int state, sortKey;
    bool isLeader;
    int addAnimation, removeAnimation, addSound, removeSound, slot, stature, vfx, vfxHandle;
    ~StageEntry();
    bool operator<(const StageEntry&) const;
};
}
using GameModePartyPicker::StageEntry;
// FUNCTION: 0x00766A10 std::_Pop_heap<GameModePartyPicker::StageEntry *,GameModePartyPicker::StageEntry>
template void std::_Pop_heap(StageEntry*, StageEntry*, StageEntry*, StageEntry, bool (*)(const StageEntry&, const StageEntry&), int*);
