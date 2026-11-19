#include <windows.h>

struct CPlaceable {
    char pad0[0x6bc];
    int treasureRank;
};

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    CPlaceable* GetPlaceableById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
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
