#include <windows.h>

struct Placeable {
    char pad0[0x5e0];
    int pickLockLevel;
};

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    Placeable* GetPlaceableById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLACEABLEPICKLOCKLEVEL(int, int);
};

// FUNCTION: 0x0065F1C0
int ScriptCommand::GETPLACEABLEPICKLOCKLEVEL(int, int)
{
    int obj;
    int level = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    Placeable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        level = p->pickLockLevel;
    return g_pVirtualMachine->StackPushInteger(level) != 0 ? 0 : -638;
}
