#include "CClientExoApp.h"
#include "CCObject.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00659DE0
int ScriptCommand::GETAILEVEL(int, int)
{
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int value = -1;
    CCObject* obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0)
        value = obj->aiLevel;
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}
