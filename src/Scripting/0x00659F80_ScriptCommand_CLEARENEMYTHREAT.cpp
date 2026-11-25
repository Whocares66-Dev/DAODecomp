#include "CCCreature.h"
#include "CCCombatData.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"
#include <windows.h>

// FUNCTION: 0x00659F80
int ScriptCommand::CLEARENEMYTHREAT(int, int)
{
    int a = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return 0xfffffd81;
    int b = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return 0xfffffd81;
    CCCreature* c = g_clientExoApp->GetCreatureById(a);
    if (c != 0)
        c->combatData->threatTable.ForScript_ClearEnemyThreat(b);
    return 0;
}