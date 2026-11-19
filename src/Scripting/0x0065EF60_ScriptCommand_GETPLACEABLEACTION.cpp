#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void** value);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    void* GetPlaceableById(void* id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLACEABLEACTION(int, int);
};

// FUNCTION: 0x0065EF60
int ScriptCommand::GETPLACEABLEACTION(int, int)
{
    void* obj;
    unsigned int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    void* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        value = *(unsigned short*)((char*)p + 0x68c);
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
