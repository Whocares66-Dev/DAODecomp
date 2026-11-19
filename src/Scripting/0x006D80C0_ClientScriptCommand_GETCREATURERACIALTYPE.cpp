#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class CClientExoApp {
public:
    class CGameObject* GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class CGameObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual int vslot10();
};

class CCCreature : public CGameObject {
public:
    int GetRacialType();
};

class ClientScriptCommand {
public:
    int GETCREATURERACIALTYPE(int commandId, int argumentCount);
};

// FUNCTION: 0x006D80C0
int ClientScriptCommand::GETCREATURERACIALTYPE(int commandId, int argumentCount)
{
    void* obj;
    int racial = -1;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    CGameObject* go = g_clientExoApp->GetGameObjectById((int)obj);
    if (go != 0) {
        CCCreature* c = (CCCreature*)go->vslot10();
        if (c != 0)
            racial = c->GetRacialType();
    }
    int pushed = g_VirtualMachine->StackPushInteger(racial);
    return pushed != 0 ? 0 : -0x27e;
}
