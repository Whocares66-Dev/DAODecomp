#include "AbilityInstance.h"

// From src/Game/0x00759FA0_AbilityInstance_ResetAttributes.cpp
// FUNCTION: 0x00759FA0
void AbilityInstance::ResetAttributes()
{
    sourceItem.Set(-1);
    status.Set(0);
    pendingActivation.Set(0);
}

// From src/Game/0x0075A0E0_AbilityInstance_AbilityInstance.cpp
// FUNCTION: 0x0075A0E0
AbilityInstance::~AbilityInstance()
{
}
