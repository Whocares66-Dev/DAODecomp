#include "CClientExoApp.h"
#include "ScriptCommand.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCCombatData.h"
#include "CVirtualMachine.h"
#include <windows.h>


extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x00655000
int ScriptCommand::GetAreaOrAttackTarget(int param_1, int)
{
    int id = 0xffffffff;
    int value = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        if (param_1 == 0xdf)
            value = obj->areaId;
        CCCreature* c = obj->GetCreature();
        if (c != 0 && param_1 == 0x20a && c->combatData != 0)
            value = c->combatData->attackTargetId;
    }
    return g_pVirtualMachine->StackPushObject(value) ? 0 : -638;
}
