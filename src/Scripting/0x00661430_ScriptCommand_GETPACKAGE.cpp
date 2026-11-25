#include "CClientExoApp.h"
#include "CCCreature.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x00661430
int ScriptCommand::GETPACKAGE(int, int)
{
    int value = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
        value = creature->package;
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}
