#include "CClientExoApp.h"
#include "CGameObject.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00659470
int ScriptCommand::GETOBJECTTYPE(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int t = 0;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0) {
        unsigned char ty = obj->typeId;
        t = 1 << (ty - 1);
    }
    if (g_pVirtualMachine->StackPushInteger(t) != 0)
        return 0;
    return -638;
}
