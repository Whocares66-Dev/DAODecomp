#include <windows.h>

class Stub {
public:
    unsigned char GetByte_0xC();
};

class CClientExoApp {
public:
    void* GetCreatureById(void* id);
};

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushInteger(int value);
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
    int ISHOSTILETOPLAYER(int commandId, int argumentCount);
};

// FUNCTION: 0x006D8BA0
int ClientScriptCommand::ISHOSTILETOPLAYER(int commandId, int argumentCount)
{
    int value = 0;
    void* obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    void* creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0) {
        Stub* s = (Stub*)((char*)creature + 0x4e8);
        value = s->GetByte_0xC();
    }
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : -0x27e;
}
