#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    int* GetPlaceableById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLACEABLEAUTOREMOVEKEY(int, int);
};

// FUNCTION: 0x0065F020
int ScriptCommand::GETPLACEABLEAUTOREMOVEKEY(int, int)
{
    int id;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int* p = g_clientExoApp->GetPlaceableById(id);
    if (p != 0)
        result = *(int*)((char*)p + 0x5e8);
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}
