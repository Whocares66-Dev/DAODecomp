#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

#include "CCObject.h"
#include "CClientExoApp.h"


extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0065C040
int ScriptCommand::REMOVECOMMANDBYINDEX(int, int)
{
    int index;
    int objectId;
    index = 0;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return -638;
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0)
        obj->ForScript_RemoveCommandByIndex((unsigned short)index);
    return 0;
}
