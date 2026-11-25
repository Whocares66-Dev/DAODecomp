#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCArea.h"
#include "ScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x0065D0C0
int ScriptCommand::ACTIVATE_SOUND_BY_TAG(int, int)
{
    ECBase::ECString tag;
    int flag;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCCreature* obj = g_clientExoApp->GetControlledCreature();
    if (obj != 0)
    {
        CCArea* area = obj->GetArea();
        if (area != 0)
            area->ActivateSoundByTag(tag, flag != 0);
    }
    return 0;
}
