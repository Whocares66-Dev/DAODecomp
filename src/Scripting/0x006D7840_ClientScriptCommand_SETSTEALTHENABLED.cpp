#include <windows.h>

class CCCreature {
public:
    void SetStealthEnabled(int enabled);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopInteger(int* out);
};

extern CVirtualMachine* g_VirtualMachine;

class GameObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual CCCreature* GetCreature();
};

class ClientScriptCommand {
public:
    int SETSTEALTHENABLED(int commandId, int argumentCount);
};

// FUNCTION: 0x006D7840
int ClientScriptCommand::SETSTEALTHENABLED(int commandId, int argumentCount)
{
    int value = 0;
    unsigned int id;
    if (g_VirtualMachine->StackPopObject(&id) == 0)
        return -0x27f;
    if (argumentCount > 1) {
        if (g_VirtualMachine->StackPopInteger(&value) == 0)
            return -0x27f;
    }
    GameObject* obj = (GameObject*)g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        CCCreature* c = obj->GetCreature();
        if (c != 0 && commandId == 0x77)
            c->SetStealthEnabled(value);
    }
    return 0;
}
