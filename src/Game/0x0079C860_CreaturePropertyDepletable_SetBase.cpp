#include "CreaturePropertyDepletable.h"

__declspec(noinline) void CreaturePropertySimple::SetBase(float value)
{
    base = value;
    if (owner != 0) {
        *((char*)owner + 0x20) = 1;
    }
}

// FUNCTION: 0x0079C860
void CreaturePropertyDepletable::SetBase(float value)
{
    CreaturePropertySimple::SetBase(value);
    SetCurrent(current);
}
