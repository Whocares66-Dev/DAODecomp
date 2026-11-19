#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void unk3C(int value);
    int GETOBJECTTYPE(int commandId, int argumentCount);
};

// FUNCTION: 0x006D7EC0
int ClientScriptCommand::GETOBJECTTYPE(int commandId, int argumentCount)
{
    int obj = -1;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    int result = 0;
    unsigned int p = g_clientExoApp->GetGameObjectById(obj);
    if (p != 0) {
        unsigned char sh = *(unsigned char*)(p + 0x14);
        result = 1 << (sh - 1);
    }
    return g_VirtualMachine->StackPushInteger(result) != 0 ? 0 : -0x27e;
}
