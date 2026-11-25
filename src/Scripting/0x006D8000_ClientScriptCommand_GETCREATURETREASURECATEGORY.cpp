#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    char pad0[0xbd0];
    void* GetCreatureById(int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D8000
int ClientScriptCommand::GETCREATURETREASURECATEGORY(int commandId, int argumentCount)
{
    void* obj;
    int value = 0;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return -0x27f;
    int creature = (int)g_clientExoApp->GetCreatureById((int)obj);
    if (creature != 0)
        value = *(int*)(creature + 0xbd0);
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : -0x27e;
}
