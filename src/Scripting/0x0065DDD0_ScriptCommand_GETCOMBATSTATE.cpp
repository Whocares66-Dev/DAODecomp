#include <windows.h>

class CreatureStub {
public:
    char pad0[0xc60];
    int* unkC60;
};

class CClientExoApp {
public:
    CreatureStub* GetCreatureById(int id);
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
    int GETCOMBATSTATE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065DDD0
int ScriptCommand::GETCOMBATSTATE(int, int)
{
    int state = 0;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CreatureStub* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        state = *c->unkC60;
    if (g_pVirtualMachine->StackPushInteger(state) != 0)
        return 0;
    return -638;
}
