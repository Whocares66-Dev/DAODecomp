#include <windows.h>

class Appearance {
public:
    char pad0[0x50];
    unsigned char gender;
};

class Creature {
public:
    char pad0[0x7b0];
    Appearance* appearance;
};

class GameObject {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual Creature* GetCreature();
};

class CClientExoApp {
public:
    GameObject* GetGameObjectById(int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETCREATUREGENDER(int, int);
};

// FUNCTION: 0x0065A400
int ScriptCommand::GETCREATUREGENDER(int, int)
{
    int obj;
    int gender = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    GameObject* go = g_clientExoApp->GetGameObjectById(obj);
    if (go != 0) {
        Creature* c = go->GetCreature();
        if (c != 0)
            gender = c->appearance->gender;
    }
    if (g_pVirtualMachine->StackPushInteger(gender) != 0)
        return 0;
    return -638;
}
