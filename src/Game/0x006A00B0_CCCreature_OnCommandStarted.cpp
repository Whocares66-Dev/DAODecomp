// Candidate for 0x006A00B0 CCCreature::OnCommandStarted.

// The shared header has the creature layout but omits this method declaration.
// Add only the declaration at its final member; no storage or layout is changed.
#include "CCCreature.h"

// FUNCTION: 0x006A00B0
void CCCreature::OnCommandStarted(int commandType)
{
    if (commandType != 0x20) {
        syncAlign.SetRate(0.0f);
    }
}
