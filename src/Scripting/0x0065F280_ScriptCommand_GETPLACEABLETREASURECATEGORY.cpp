#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    char* GetPlaceableById(int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLACEABLETREASURECATEGORY(int, int);
};

// FUNCTION: 0x0065F280
int ScriptCommand::GETPLACEABLETREASURECATEGORY(int, int)
{
    int obj;
    int category = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    char* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        category = *(int*)(p + 0x6c0);
    return g_pVirtualMachine->StackPushInteger(category) != 0 ? 0 : -638;
}
