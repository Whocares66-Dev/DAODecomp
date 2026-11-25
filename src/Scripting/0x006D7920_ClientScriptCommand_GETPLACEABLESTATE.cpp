#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    void* GetPlaceableById(int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D7920
int ClientScriptCommand::GETPLACEABLESTATE(int commandId, int argumentCount)
{
    void* obj;
    int result = -1;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return -0x27f;
    void* p = g_clientExoApp->GetPlaceableById((int)obj);
    if (p != 0)
        result = *(unsigned short*)((char*)p + 0x658);
    return g_VirtualMachine->StackPushInteger(result) != 0 ? 0 : -0x27e;
}
