#include "PartyTactics.h"

// The original override leaves EAX unspecified on fallthrough.

// FUNCTION: 0x007B0EC0
void PartyTactics::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        PartyTactics::RegisterMessageHandlers();
    }
}
