// Candidate for 0x007653E0 GameModePartyPicker::StageEntry::~StageEntry.

class VfxManager {
public:
    void Remove(int handle, int flag);
    static VfxManager* __cdecl Get();
};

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
}

using GameModePartyPicker::StageEntry;

// FUNCTION: 0x007653E0
StageEntry::~StageEntry()
{
    if (vfxHandle != -1) {
        VfxManager::Get()->Remove(vfxHandle, 1);
    }
}
