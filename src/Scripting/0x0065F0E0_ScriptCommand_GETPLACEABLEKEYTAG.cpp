#include "CClientExoApp.h"
#include "CCPlaceable.h"
#include "ECBase/ECString.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x0065F0E0
int ScriptCommand::GETPLACEABLEKEYTAG(int, int)
{
    ECBase::ECString s;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(id);
    if (p != 0)
        s = p->keyName;
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}
