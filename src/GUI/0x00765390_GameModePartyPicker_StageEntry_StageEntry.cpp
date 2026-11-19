// Candidate for 0x00765390 GameModePartyPicker::StageEntry::StageEntry.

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
    StageEntry(unsigned int creatureId, CCCreature* clone, int state, bool isHero, int sortKey, int stature, int vfx);
};
}

using GameModePartyPicker::StageEntry;

// FUNCTION: 0x00765390
StageEntry::StageEntry(unsigned int creatureId, CCCreature* c, int s, bool isHero, int key, int st, int v)
{
    creature = creatureId;
    clone = c;
    state = s;
    isLeader = isHero;
    sortKey = key;
    removeAnimation = 1;
    addAnimation = 1;
    slot = -1;
    stature = st;
    vfx = v;
    vfxHandle = -1;
}
