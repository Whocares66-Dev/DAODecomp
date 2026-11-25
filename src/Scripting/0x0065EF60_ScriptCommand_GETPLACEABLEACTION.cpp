#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    void* GetPlaceableById(void* id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLACEABLEACTION(int, int);
};

// FUNCTION: 0x0065EF60
int ScriptCommand::GETPLACEABLEACTION(int, int)
{
    void* obj;
    unsigned int value = 0;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return -639;
    void* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        value = *(unsigned short*)((char*)p + 0x68c);
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
