#include "ArmyControl.h"

// FUNCTION: 0x006FC450
void ArmyControl::ForScript_SetPlotActionsEnabled(bool value)
{
    *enabled.GetValueAddress() = value;
    enabled.NotifyObservers();
}
