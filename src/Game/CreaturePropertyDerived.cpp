#include "CreaturePropertyDerived.h"

namespace Math
{
float __cdecl Clamp(float value, float maximum, float minimum);
}

// From src/Game/0x00795A60_CreaturePropertyDerived_CreaturePropertyDerived.cpp
// FUNCTION: 0x00795A60
CreaturePropertyDerived::CreaturePropertyDerived(void *container, int engineLink)
    : CreatureProperty(), DerivedFunctionality(container, engineLink)
{
}

// From src/Game/0x0079C910_CreaturePropertyDerived_Clone.cpp
// FUNCTION: 0x0079C910
void *CreaturePropertyDerived::Clone(void *stats)
{
    return new CreaturePropertyDerived(this, stats);
}

// From src/Game/0x0079C970_CreaturePropertyDerived_GetTotal.cpp
// FUNCTION: 0x0079C970
float CreaturePropertyDerived::GetTotal()
{
    struct Range
    {
        float lo;
        float hi;
    };
    Range r;
    r.lo = this->minimum;
    r.hi = this->maximum;
    return Math::Clamp(DerivedFunctionality::Evaluate(), r.hi, r.lo);
}

// the exe folds this trivial body with Stub::ReturnMinusOne (0x004E13D0)
int CreaturePropertyDerived::GetSaveStructType()
{
    return -1;
}

// the exe folds this trivial body with Stub::ReturnFour (0x00A11120)
int CreaturePropertyDerived::vf00()
{
    return 4;
}
