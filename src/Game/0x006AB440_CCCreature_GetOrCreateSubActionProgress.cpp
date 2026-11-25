// Candidate for 0x006AB440 CCCreature::GetOrCreateSubActionProgress.

#include "SubActionProgress.h"  // verified class header (tools/adopt.py)


#include "CCCreature.h"


// FUNCTION: 0x006AB440
SubActionProgress* CCCreature::GetOrCreateSubActionProgress()
{
    if (subActionProgress == 0)
    {
        subActionProgress = new SubActionProgress();
    }
    return subActionProgress;
}
