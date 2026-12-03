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
} // HACK(0x007B0EC0): no return (C4716/C4715 off), the result is what EAX holds, as in the exe
