#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushInteger(int value);
};

class CClientCreature {
public:
    char pad0[0xc60];
    int* unkC60;
};

class CClientExoApp {
public:
    CClientCreature* GetCreatureById(int id);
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
    int SETWAITTIMEOUT(int id, int nArgs);
    int GETCOMBATSTATE(int commandId, int argumentCount);
};

// FUNCTION: 0x006D4D90
int ClientScriptCommand::GETCOMBATSTATE(int commandId, int argumentCount)
{
    int value;
    int obj = -1;
    value = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    CClientCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        value = *c->unkC60;
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : -0x27e;
}
