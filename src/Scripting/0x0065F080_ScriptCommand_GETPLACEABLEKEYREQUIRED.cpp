#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

struct Placeable {
    char pad0[0x5e4];
    int unk5e4;
};

class CClientExoApp {
public:
    Placeable* GetPlaceableById(int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLACEABLEKEYREQUIRED(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065F080
int ScriptCommand::GETPLACEABLEKEYREQUIRED(int, int)
{
    int obj;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    Placeable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        result = p->unk5e4;
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : -638;
}
