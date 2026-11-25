#include "CVirtualMachine.h"
#include "CCItem.h"
#include <windows.h>


class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETITEMIRREMOVABLE(int, int);
};

// FUNCTION: 0x006654B0
int ScriptCommand::SETITEMIRREMOVABLE(int, int)
{
    int objectId;
    int value;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCItem* item = (CCItem*)g_clientExoApp->GetItemById(objectId);
    if (item != 0)
        item->SetIrremovable(value != 0);
    return 0;
}
