#include "ArmyControl.h"
#include "ArmyInfo.h"

// FUNCTION: 0x006FCF40
void ArmyControl::ForScript_SetPlotActionCooldown(unsigned int id, float cooldown, int eventType, int eventSource, int eventTarget, ECBase::ECString eventString)
{
    ArmyInfo* info = FindArmyInfoById(id);
    float zero = 0.0f;
    if (info != 0 && cooldown >= zero) {
        info->cooldownTotal = cooldown;
        info->cooldownTime.Set(cooldown);
        info->cooldownPercent.Set(1.0f);
        info->eventType = eventType;
        info->eventSource = eventSource;
        info->eventTarget = eventTarget;
        info->eventString = eventString;
    }
}
