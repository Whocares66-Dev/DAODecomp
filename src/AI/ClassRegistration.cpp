#include "PartyTactics.h"

// The original override leaves EAX unspecified on fallthrough.
#pragma warning(disable : 4715 4716)

// FUNCTION: 0x007B0EC0
int PartyTactics::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        PartyTactics::RegisterMessageHandlers();
    }
}
