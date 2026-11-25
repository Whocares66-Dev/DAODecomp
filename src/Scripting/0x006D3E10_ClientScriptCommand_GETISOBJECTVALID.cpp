#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D3E10
int ClientScriptCommand::GETISOBJECTVALID(int id, int nArgs)
{
    void* obj;
    int found = 0;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return -0x27f;
    if (g_clientExoApp->GetGameObjectById((int)obj) != 0)
        found = 1;
    int r = g_VirtualMachine->StackPushInteger(found);
    return r != 0 ? 0 : -0x27e;
}
