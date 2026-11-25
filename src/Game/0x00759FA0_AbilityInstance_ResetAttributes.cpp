#include "AbilityInstance.h"

// FUNCTION: 0x00759FA0
void AbilityInstance::ResetAttributes()
{
    sourceItem.Set(-1);
    status.Set(0);
    pendingActivation.Set(0);
}
