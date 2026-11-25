#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

#include "CCObject.h"
#include "CClientExoApp.h"

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0065BF50
int ScriptCommand::CLEARCURRENTCOMMAND(int, int)
{
    int id;
    CCObject* obj;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        obj->ClearCurrentCommand(-2, 0, 1, 0);
    return 0;
}
