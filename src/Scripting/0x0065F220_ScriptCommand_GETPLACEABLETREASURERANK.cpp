#include "CVirtualMachine.h"
#include <windows.h>

struct CPlaceable {
    char pad0[0x6bc];
    int treasureRank;
};



class CClientExoApp {
public:
    CPlaceable* GetPlaceableById(int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLACEABLETREASURERANK(int, int);
};

// FUNCTION: 0x0065F220
int ScriptCommand::GETPLACEABLETREASURERANK(int, int)
{
    int obj;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CPlaceable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        value = p->treasureRank;
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
