// Candidate for 0x006AB440 CCCreature::GetOrCreateSubActionProgress.

#include "SubActionProgress.h"  // verified class header (tools/adopt.py)


class CCCreature {
public:
    int pad0[0xB64 / 4];
    SubActionProgress* subActionProgress;  // 0xB64
    SubActionProgress* GetOrCreateSubActionProgress();
};

// FUNCTION: 0x006AB440
SubActionProgress* CCCreature::GetOrCreateSubActionProgress()
{
    if (subActionProgress == 0)
    {
        subActionProgress = new SubActionProgress();
    }
    return subActionProgress;
}
