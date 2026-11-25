#include "CVirtualMachine.h"
#include <windows.h>

#include <CCPlaceable.h>

class CClientExoApp {
public:
    CCPlaceable* GetPlaceableById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETPLACEABLESTATE(int, int);
};

// FUNCTION: 0x0065EE60
int ScriptCommand::SETPLACEABLESTATE(int, int)
{
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        p->ForScript_SetPlaceableState(value, 0);
    return 0;
}
