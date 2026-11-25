// Candidate for 0x0069F3A0 CCCreature::SnapshotAppearance.

#include "CCCreature.h"
#include "CAppearance.h"

// FUNCTION: 0x0069F3A0
void CCCreature::SnapshotAppearance()
{
    if (appearanceSnapshot != 0)
    {
        delete appearanceSnapshot;
        appearanceSnapshot = 0;
    }
    appearanceSnapshot = new CAppearance();
    appearanceSnapshot->CopyFrom(creatureAppearance);
}
