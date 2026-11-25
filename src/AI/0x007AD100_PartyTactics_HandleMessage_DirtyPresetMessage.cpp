// Candidate for 0x007AD100 PartyTactics::HandleMessage_DirtyPresetMessage.
#include "PartyTactics.h"

// FUNCTION: 0x007AD100
bool PartyTactics::HandleMessage_DirtyPresetMessage(void* message)
{
    *dirty.GetValueAddress() = true;
    dirty.NotifyObservers();
    return true;
}
