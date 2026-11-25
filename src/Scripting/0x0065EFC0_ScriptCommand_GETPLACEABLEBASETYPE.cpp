#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    char* GetPlaceableById(int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLACEABLEBASETYPE(int, int);
};

// FUNCTION: 0x0065EFC0
int ScriptCommand::GETPLACEABLEBASETYPE(int, int)
{
    int obj;
    int base = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    char* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        base = *(unsigned char*)(p + 0x638);
    return g_pVirtualMachine->StackPushInteger(base) ? 0 : -638;
}
