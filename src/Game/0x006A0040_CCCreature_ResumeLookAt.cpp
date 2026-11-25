// Candidate for 0x006A0040 CCCreature::ResumeLookAt.

#include "CCCreature.h"
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
class AnimBase;
class LookAt;

#include "AnimBase.h"


class LookAt {
public:
    int pad0[0xDC / 4];
    int state;            // 0xDC
    void Enable();
    void ResetToNeutralNoRestart();
};

#include "GdaTables.h"



// FUNCTION: 0x006A0040
void CCCreature::ResumeLookAt()
{
    AnimBase* anim = GetAnimation();
    if (anim != 0)
    {
        if (GdaTables::GetAnimDisableLookAt(anim->currentAnimId))
        {
            LookAt* look = GetLookAt();
            look->ResetToNeutralNoRestart();
            return;
        }
        if (GetLookAt()->state != 1)
        {
            if (GetLookAt()->state != 2)
            {
                LookAt* look = GetLookAt();
                look->Enable();
            }
        }
    }
}
