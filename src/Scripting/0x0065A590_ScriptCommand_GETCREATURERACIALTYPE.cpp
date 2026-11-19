#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* obj);
    int StackPushInteger(int value);
};

class CCCreature;

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

class GameObjectBase {
public:
    virtual int slot0();
    virtual int slot1();
    virtual int slot2();
    virtual int slot3();
    virtual CCCreature* GetCreature();
};

class CCCreature {
public:
    int GetRacialType();
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETCREATURERACIALTYPE(int, int);
};

// FUNCTION: 0x0065A590
int ScriptCommand::GETCREATURERACIALTYPE(int, int)
{
    int racial = -1;
    unsigned int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    GameObjectBase* go = (GameObjectBase*)g_clientExoApp->GetGameObjectById((int)obj);
    if (go != 0) {
        CCCreature* c = go->GetCreature();
        if (c != 0)
            racial = c->GetRacialType();
    }
    return g_pVirtualMachine->StackPushInteger(racial) != 0 ? 0 : -638;
}
