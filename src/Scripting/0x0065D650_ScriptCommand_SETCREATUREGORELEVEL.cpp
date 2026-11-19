#include <windows.h>

class ScriptBackend;
class CAppearance;

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopFloat(float* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CAppearance {
public:
    void SetGore(float gore);
};

class CCCreature {
public:
    char pad0[0x7b0];
    CAppearance* appearance;
    bool ApplyGoreLevel(ScriptBackend* backend);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETCREATUREGORELEVEL(int, int);
};

// FUNCTION: 0x0065D650
int ScriptCommand::SETCREATUREGORELEVEL(int, int)
{
    unsigned int obj;
    float gore;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&gore) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0 && c->appearance != 0) {
        c->appearance->SetGore(gore);
        c->ApplyGoreLevel((ScriptBackend*)c->appearance);
    }
    return 0;
}
