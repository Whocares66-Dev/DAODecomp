#include <windows.h>

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CCreature {
public:
    int pad0[0x4b0 / 4];
    SmartData::Attribute attr4B0;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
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
    int GETCREATURERANK(int commandId, int argumentCount);
};

// FUNCTION: 0x006D9570
int ClientScriptCommand::GETCREATURERANK(int commandId, int argumentCount)
{
    int obj = -1;
    int value = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    CCreature* c = g_clientExoApp->GetCreatureById((unsigned int)obj);
    if (c != 0)
        value = c->attr4B0.Get();
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : -0x27e;
}
