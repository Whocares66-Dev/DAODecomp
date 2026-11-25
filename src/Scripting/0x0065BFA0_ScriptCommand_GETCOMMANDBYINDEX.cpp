#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCObject {
public:
    int GetCommandByIndex(unsigned short param_1);
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0065BFA0
int ScriptCommand::GETCOMMANDBYINDEX(int, int)
{
    int objId;
    int b = 0;
    int idx = 0;
    CCObject* obj;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    obj = g_clientExoApp->GetObjectById(objId);
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (obj != 0)
        b = obj->GetCommandByIndex((unsigned short)idx);
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void *)b) != 0)
        return 0;
    return -638;
}
