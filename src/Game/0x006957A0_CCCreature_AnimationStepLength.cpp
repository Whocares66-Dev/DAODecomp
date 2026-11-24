#include "SmartData/Attribute.h"
#include "CGameObject.h"
#include "AnimBase/ClipEventsEntry.h"  // verified class header (tools/adopt.py)
// Candidate for 0x006957A0 CCCreature::AnimationStepLength.

class CCCreature;

namespace AnimBase {
class AnimBase {
public:
    int GetNodeLengthById(unsigned int animId);
    ClipEventsEntry* FindNodeByAnimationId(unsigned int animId);
};
}

class GdaTables {
public:
    static int __cdecl GetAnimTransitionTo(unsigned int animId);
};

class CCObject : public CGameObject {
public:
    int pad0[(0x154 - 0x18) / 4];
    AnimBase::AnimBase* animBase;
    unsigned char IsAnimationLooping(int animId);
};
class CCCreature : public CCObject {
public:
    virtual int vf10();
    int AnimationStepLength(unsigned int animId);
    __forceinline void MeasureStep(unsigned int animId, int& total);
    int GetDeathblowAttackAnimationId();
    int GetKillerDeathAnimation();
};

__forceinline void CCCreature::MeasureStep(unsigned int animId, int& total)
{
    if (IsAnimationLooping(animId))
    {
        total = animBase->GetNodeLengthById(animId);
        return;
    }
    AnimBase::ClipEventsEntry* node = animBase->FindNodeByAnimationId(animId);
    int stepKind = 0;
    if (node != 0)
    {
        if (node->GetEventTimeMs(0x1f) != -1)
            stepKind = 1;
        else if (node->GetEventTimeMs(0x20) != -1)
            stepKind = 2;
    }
    int length;
    int id;
    CCCreature* self;
    if (stepKind == 0)
    {
        int counter = 0;
        do
        {
            total += animBase->GetNodeLengthById(animId);
            animId = GdaTables::GetAnimTransitionTo(animId);
            ++counter;
            if (IsAnimationLooping(animId))
                return;
        } while (counter < 5);
        return;
    }
    else if (stepKind == 1)
    {
        total = animBase->GetNodeLengthById(animId);
        self = (CCCreature*)vf10();
        if (self != 0)
        {
            id = self->GetDeathblowAttackAnimationId();
            total += animBase->GetNodeLengthById(id);
        }
        return;
    }
    else
    {
        total = animBase->GetNodeLengthById(animId);
        self = (CCCreature*)vf10();
        if (self != 0)
        {
            id = self->GetKillerDeathAnimation();
            total += animBase->GetNodeLengthById(id);
        }

    }
}

// FUNCTION: 0x006957A0
int CCCreature::AnimationStepLength(unsigned int animId)
{
    int total = 0;
    if (animBase)
        MeasureStep(animId, total);
    return total;
}
