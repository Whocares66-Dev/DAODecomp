#include "CCObject.h"
#include "CCCreatureStats.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
class CCCreatureStats;






// FUNCTION: 0x006AB380
bool CCCreature::HandleMessage_SwitchWeaponSetMessage(void* message)
{
    int type = GetCurrentCommandType();
    if (type == 1 || type == 0x19)
    {
        ForScript_ClearAllCommands(1, 0);
    }
    ForScript_SwitchWeaponSet(-1);
    CCCreatureStats* s = stats.Get();
    s->UpdateQuickbarUsable();
    return true;
}
