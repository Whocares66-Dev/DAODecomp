#include "CCCreature.h"
#include "CCCombatData.h"
#include "CClientExoApp.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>




extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0065A140
int ScriptCommand::GETTHREATVALUEBYOBJECTID(int, int)
{
    int a;
    int b;
    float f;
    a = -1;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    b = -1;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    f = 0.0f;
    CCCreature* creature = g_clientExoApp->GetCreatureById(a);
    if (creature != 0) {
        CCCombatData* combat = creature->combatData;
        f = combat->threatTable.ForScript_GetThreatValueByObjectID(b);
    }
    int ok = g_pVirtualMachine->StackPushFloat(f);
    return ok != 0 ? 0 : -638;
}
