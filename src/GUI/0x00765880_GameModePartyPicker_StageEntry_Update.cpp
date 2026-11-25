// Candidate for 0x00765880 GameModePartyPicker::StageEntry::Update. Check: python tools/daocheck.py <this file>

#include "CCObject.h"
#include "CCCreature.h"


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

    void EndEffect(char immediate);
    void Update(float dt);
};
}

using GameModePartyPicker::StageEntry;

// FUNCTION: 0x00765880
void StageEntry::Update(float dt)
{
    clone->DispatchAnimationEvents(false);
    clone->UpdateLookAt(dt);
    clone->UpdateCoarseSelectionActor();
    clone->UpdateMovement(dt);
    if (clone->field_0xCF4 != 0) {
        clone->field_0xCF4 = 0;
        EndEffect(0);
    }
}
