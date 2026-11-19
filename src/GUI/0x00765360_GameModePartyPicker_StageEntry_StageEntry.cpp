// Candidate for 0x00765360 GameModePartyPicker::StageEntry::StageEntry.

class CCCreature;

namespace GameModePartyPicker {
class StageEntry {
public:
    unsigned int creature;
    CCCreature* clone;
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

    StageEntry();
};
}

using GameModePartyPicker::StageEntry;

// FUNCTION: 0x00765360
StageEntry::StageEntry()
{
    creature = 0;
    clone = 0;
    state = 0;
    isLeader = false;
    removeAnimation = 1;
    addAnimation = 1;
    slot = -1;
    stature = 1;
    vfx = 0;
    vfxHandle = -1;
}
