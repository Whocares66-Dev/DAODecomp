#include "CClientExoApp.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

#include "CCCreature.h"
#include "CCCombatData.h"


extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x00659D30
int ScriptCommand::SetAttackOrAimLoopDuration(int a, int)
{
    int obj = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    float fv = 65505.0f;
    if (g_pVirtualMachine->StackPopFloat(&fv) == 0)
        return -639;
    int v = (int)(fv * 1000.0);
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0) {
        switch (a) {
        case 0x161:
            c->combatData->attackDuration = v;
            break;
        case 0x18a:
            c->combatData->aimLoopDuration = v;
            break;
        }
    }
    return 0;
}
