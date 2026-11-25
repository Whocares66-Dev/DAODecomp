#include "CClientExoApp.h"
#include "CCObject.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x0065BE80
int ScriptCommand::GETPREVIOUSCOMMAND(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int prev = 0;
    CCObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        prev = (int)obj->GetPreviousCommand();
    int r = g_pVirtualMachine->StackPushEngineStructure(2, (void*)prev);
    return r != 0 ? 0 : -638;
}
