#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "CommandPool.h"
#include "CSCommandHandler.h"
#include "Command.h"

// FUNCTION: 0x0066E0E0
int ScriptCommand::ADDCOMMAND(int, int paramCount)
{
    int value = 0;
    Command* local_14 = 0;
    int local_10 = -1;
    CSCommandHandler* pCVar1 = g_clientExoApp->aiMaster->commandHandler;
    int local_c;
    int local_8;
    int local_4;

    if (g_pVirtualMachine->StackPopObject(&local_c) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)&local_14) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopInteger(&local_4) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopInteger(&local_8) == 0)
        return -0x27f;
    if (paramCount > 4) {
        if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
            return -0x27f;
    }
    CCObject* obj = g_clientExoApp->GetObjectById(local_c);
    if (obj == 0 || local_14 == 0) {
        if (pCVar1 != 0 && local_14 != 0) {
            pCVar1->pool.Release(&local_14);
        }
    } else {
        local_14->isStatic = local_8;
        value = obj->AddCommand(local_14, local_4, local_10);
    }
    return (g_pVirtualMachine->StackPushInteger(value) != 0) ? 0 : -0x27e;
}
