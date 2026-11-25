// Candidate for 0x006957A0 CCCreature::AnimationStepLength.
#include "CCCreature.h"
#include "AnimBase.h"
#define DAO_ANIMBASE_CLASS_DECLARED
#include "AnimBase/ClipEventsEntry.h"
#undef DAO_ANIMBASE_CLASS_DECLARED
#include "GdaTables.h"

// the body inline in AnimationStepLength (a helper of this file)
__forceinline void MeasureStep(CCCreature* creature, unsigned int animId, int& total)
{
    if (creature->IsAnimationLooping(animId))
    {
        total = creature->animBase->GetNodeLengthById(animId);
        return;
    }
    AnimBase::ClipEventsEntry* node = creature->animBase->FindNodeByAnimationId(animId);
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
            total += creature->animBase->GetNodeLengthById(animId);
            animId = GdaTables::GetAnimTransitionTo(animId);
            ++counter;
            if (creature->IsAnimationLooping(animId))
                return;
        } while (counter < 5);
        return;
    }
    else if (stepKind == 1)
    {
        total = creature->animBase->GetNodeLengthById(animId);
        self = creature->GetCreature();
        if (self != 0)
        {
            id = self->GetDeathblowAttackAnimationId();
            total += creature->animBase->GetNodeLengthById(id);
        }
        return;
    }
    else
    {
        total = creature->animBase->GetNodeLengthById(animId);
        self = creature->GetCreature();
        if (self != 0)
        {
            id = self->GetKillerDeathAnimation();
            total += creature->animBase->GetNodeLengthById(id);
        }

    }
}

// FUNCTION: 0x006957A0
int CCCreature::AnimationStepLength(unsigned int animId)
{
    int total = 0;
    if (animBase)
        MeasureStep(this, animId, total);
    return total;
}
