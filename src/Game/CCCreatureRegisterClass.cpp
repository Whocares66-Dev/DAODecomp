// CCCreature::RegisterClass, apart from src/Game/CCCreature.cpp: there the
// body of StaticClassInfo (0x0069F930) is in the same unit, so VC8 knows the
// call leaves ecx alone and drops the `mov ecx, esi` the exe has before
// SmartObject::RegisterClass (0x006C13ED).
#include "CCCreature.h"

// The original override leaves EAX unspecified on fallthrough.
#pragma warning(disable : 4715 4716)

// From src/Game/0x006C13E0_CCCreature_RegisterClass.cpp
// FUNCTION: 0x006C13E0
int CCCreature::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        CCCreature::RegisterMessageHandlers();
    }
} // HACK(0x006C13E0): no return (C4716/C4715 off), the result is what EAX holds, as in the exe
