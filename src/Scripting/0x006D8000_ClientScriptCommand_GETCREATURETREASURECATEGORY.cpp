#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    char pad0[0xbd0];
    void* GetCreatureById(int id);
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
    int GETCREATURETREASURECATEGORY(int commandId, int argumentCount);
};

// FUNCTION: 0x006D8000
int ClientScriptCommand::GETCREATURETREASURECATEGORY(int commandId, int argumentCount)
{
    void* obj;
    int value = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    int creature = (int)g_clientExoApp->GetCreatureById((int)obj);
    if (creature != 0)
        value = *(int*)(creature + 0xbd0);
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : -0x27e;
}
