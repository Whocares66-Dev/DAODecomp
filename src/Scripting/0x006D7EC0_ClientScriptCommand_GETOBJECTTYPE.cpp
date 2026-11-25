#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D7EC0
int ClientScriptCommand::GETOBJECTTYPE(int commandId, int argumentCount)
{
    int obj = -1;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    int result = 0;
    unsigned int p = g_clientExoApp->GetGameObjectById(obj);
    if (p != 0) {
        unsigned char sh = *(unsigned char*)(p + 0x14);
        result = 1 << (sh - 1);
    }
    return g_VirtualMachine->StackPushInteger(result) != 0 ? 0 : -0x27e;
}
