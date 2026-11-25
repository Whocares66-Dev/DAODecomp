#include "CClientExoApp.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "ECBase/ECString.h"





extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00653DE0
int ScriptCommand::EXECUTESCRIPT(int, int)
{
    ECBase::ECString name;
    int objectId;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    ECBase::ECString copy(name);
    CGameObject* found = g_clientExoApp->GetGameObjectById(objectId);
    if (found != 0)
        g_pVirtualMachine->RunScript(&copy, objectId, true, -1);
    else
        g_pVirtualMachine->RunScript(&copy, -1, false, -1);
    return 0;
}
