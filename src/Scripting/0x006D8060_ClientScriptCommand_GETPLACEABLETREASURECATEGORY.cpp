#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    int GetPlaceableById(int id);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int GETPLACEABLETREASURECATEGORY(int commandId, int argumentCount);
};

// FUNCTION: 0x006D8060
int ClientScriptCommand::GETPLACEABLETREASURECATEGORY(int commandId, int argumentCount)
{
    int value = 0;
    void* obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    int placeable = g_clientExoApp->GetPlaceableById((int)obj);
    if (placeable != 0)
        value = *(int*)(placeable + 0x6c0);
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : -0x27e;
}
