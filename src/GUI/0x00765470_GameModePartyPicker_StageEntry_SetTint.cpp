// Candidate for 0x00765470 GameModePartyPicker::StageEntry::SetTint.

#include "CCCreature.h"
#include "AnimBase.h"
#include "Math/Vector3.h"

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

    void SetTint(float r, float g, float b, float amount);
};
}

using GameModePartyPicker::StageEntry;

// FUNCTION: 0x00765470
void StageEntry::SetTint(float r, float g, float b, float amount)
{
    AnimBase* t = clone->GetAnimation();
    if (t != 0) {
        t->SetTintColor(reinterpret_cast<const Vector3*>(&r), false);  // r, g, b: consecutive stack arguments
        t->SetColorAlpha(amount);
    }
}
