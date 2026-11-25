// Candidate for 0x007B1080 PartyTactics::Clone.

#include "PartyTactics.h"


// FUNCTION: 0x007B1080
SmartData::SmartObject* PartyTactics::Clone()
{
    return new PartyTactics(*this);
}
