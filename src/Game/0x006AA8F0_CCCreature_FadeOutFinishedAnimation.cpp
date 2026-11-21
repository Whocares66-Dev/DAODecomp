// Candidate for 0x006AA8F0 CCCreature::FadeOutFinishedAnimation.

#include "AnimationEvent.h"  // verified class header (tools/adopt.py)


class CCCombatData {
public:
    bool WeaponsDrawn();
};

class CCObject {
public:
    bool FadeOutFinishedAnimation(void* event);
};

class CCCreature : public CCObject {
public:
    int pad0[0xC60 / 4];
    CCCombatData* combatData;  // 0xC60
    bool IsInCombat();
    void SetCombatTrees(int value);
    void FadeOutFinishedAnimation(void* event);
};

// FUNCTION: 0x006AA8F0
void CCCreature::FadeOutFinishedAnimation(void* event)
{
    if (((AnimationEvent*)event)->GetAnimationId() == 0x6d)
    {
        if (!IsInCombat())
        {
            if (!combatData->WeaponsDrawn())
            {
                SetCombatTrees(0);
            }
        }
    }
    CCObject::FadeOutFinishedAnimation(event);
}
