// Candidate for 0x006A0040 CCCreature::ResumeLookAt.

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

class GdaTables {
public:
    static unsigned char GetAnimDisableLookAt(unsigned int currentAnimId);
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    int effects[sizeof(SEffectsHolder) / sizeof(int)];  // 0x070, abstract base subobject storage
    LookAt* GetLookAt();
    void ResumeLookAt();
};

// FUNCTION: 0x006A0040
void CCCreature::ResumeLookAt()
{
    AnimBase* anim = reinterpret_cast<AnimBase*>(reinterpret_cast<SEffectsHolder*>(effects)->GetAnimation());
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
