#include <windows.h>

struct CCreature {
    char pad0[0x790];
    unsigned int field790;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(int id);
};

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushObject(int value);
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
    int GETCREATUREBODYBAG(int commandId, int argumentCount);
};

// FUNCTION: 0x006D7E60
int ClientScriptCommand::GETCREATUREBODYBAG(int commandId, int argumentCount)
{
    void* obj;
    unsigned int id = 0xffffffff;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    CCreature* c = g_clientExoApp->GetCreatureById((int)obj);
    if (c != 0)
        id = c->field790;
    int r = g_VirtualMachine->StackPushObject((int)id);
    return r != 0 ? 0 : -0x27e;
}
