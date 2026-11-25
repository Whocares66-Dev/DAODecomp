#include "CVirtualMachine.h"
#include "CCItem.h"
#include <windows.h>


class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETITEMSTAT(int, int);
};

// FUNCTION: 0x00665670
int ScriptCommand::GETITEMSTAT(int, int)
{
    int id = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int stat = 0;
    if (g_pVirtualMachine->StackPopInteger(&stat) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(id);
    float result = 0.0f;
    if (item != 0)
        result = item->GetStat(stat);
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : -638;
}
