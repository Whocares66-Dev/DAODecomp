#include <windows.h>

class ScriptBackend {
public:
    float ForScript_GetCreatureGoreLevel();
};

class Creature {
public:
    char pad0[0x7b0];
    ScriptBackend* scriptBackend;
};

class CClientExoApp {
public:
    Creature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETCREATUREGORELEVEL(int, int);
};

// FUNCTION: 0x0065D5D0
int ScriptCommand::GETCREATUREGORELEVEL(int, int)
{
    unsigned int id;
    float gore;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    gore = 0.0f;
    Creature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0 && c->scriptBackend != 0)
        gore = c->scriptBackend->ForScript_GetCreatureGoreLevel();
    return g_pVirtualMachine->StackPushFloat(gore) != 0 ? 0 : -638;
}
