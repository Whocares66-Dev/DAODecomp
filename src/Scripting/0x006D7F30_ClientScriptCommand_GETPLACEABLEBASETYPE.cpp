#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    void* GetPlaceableById(int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D7F30
int ClientScriptCommand::GETPLACEABLEBASETYPE(int commandId, int argumentCount)
{
    void* obj;
    unsigned int result = 0;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return -0x27f;
    void* p = g_clientExoApp->GetPlaceableById((int)obj);
    if (p != 0)
        result = *(unsigned char*)((char*)p + 0x638);
    return g_VirtualMachine->StackPushInteger(result) != 0 ? 0 : -0x27e;
}
