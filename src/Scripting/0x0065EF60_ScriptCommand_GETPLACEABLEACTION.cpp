#include "CClientExoApp.h"
#include "CCPlaceable.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x0065EF60
int ScriptCommand::GETPLACEABLEACTION(int, int)
{
    int obj;
    unsigned int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        value = p->action;
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
