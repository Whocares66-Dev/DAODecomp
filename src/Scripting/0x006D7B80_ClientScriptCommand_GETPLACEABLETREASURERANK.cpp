#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushInteger(int value);
};

class Placeable {
public:
    int pad0[0x6bc / 4];
    int unk6BC;
};

class CClientExoApp {
public:
    Placeable* GetPlaceableById(int id);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int GETPLACEABLETREASURERANK(int commandId, int argumentCount);
};

// FUNCTION: 0x006D7B80
int ClientScriptCommand::GETPLACEABLETREASURERANK(int commandId, int argumentCount)
{
    int value = 0;
    void* obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    Placeable* p = g_clientExoApp->GetPlaceableById((int)obj);
    if (p != 0)
        value = p->unk6BC;
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : -0x27e;
}
