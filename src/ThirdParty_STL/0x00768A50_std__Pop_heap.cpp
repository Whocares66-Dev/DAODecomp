#include <vector>
#include <algorithm>
#include <functional>

namespace GameModePartyPicker {
class StageEntry {
public:
    unsigned int creature;
    void* clone;
    int state;
    int sortKey;
    bool isLeader;
    int addAnimation;
    int removeAnimation;
    int addSound;
    int removeSound;
    int slot;
    int stature;
    int vfx;
    int vfxHandle;

    ~StageEntry();
};
bool __stdcall operator<(StageEntry a, StageEntry b);
}

using GameModePartyPicker::StageEntry;

// FUNCTION: 0x00768A50 std::_Pop_heap_0<GameModePartyPicker::StageEntry *,GameModePartyPicker::StageEntry,std::less<GameModePartyPicker::StageEntry>>
template void std::_Pop_heap_0(StageEntry*, StageEntry*, std::less<StageEntry>, StageEntry*);
