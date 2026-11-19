#include <windows.h>

class ScriptBackend {
public:
    float ForScript_GetThreatValueByIndex(unsigned int index);
};

class CreatureThreat {
public:
    char pad0[0xc];
    ScriptBackend backend;
};

class CCreature {
public:
    char pad0[0xc60];
    CreatureThreat* threat;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(unsigned int* value);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETTHREATVALUEBYINDEX(int, int);
};

// FUNCTION: 0x0065A0A0
int ScriptCommand::GETTHREATVALUEBYINDEX(int, int)
{
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    unsigned int idx = 0;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    float result = 0.0f;
    CCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0) {
        CreatureThreat* t = c->threat;
        result = ((ScriptBackend*)((char*)t + 0xc))->ForScript_GetThreatValueByIndex(idx);
    }
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : -638;
}
