#include <windows.h>

class ScriptBackend {
public:
    float ForScript_GetThreatValueByObjectID(int objectId);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPushFloat(float value);
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETTHREATVALUEBYOBJECTID(int, int);
};

// FUNCTION: 0x0065A140
int ScriptCommand::GETTHREATVALUEBYOBJECTID(int, int)
{
    int a;
    int b;
    float f;
    a = -1;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    b = -1;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    f = 0.0f;
    int creature = g_clientExoApp->GetCreatureById(a);
    if (creature != 0) {
        int holder = *(int*)(creature + 0xc60);
        f = ((ScriptBackend*)(holder + 0xc))->ForScript_GetThreatValueByObjectID(b);
    }
    int ok = g_pVirtualMachine->StackPushFloat(f);
    return ok != 0 ? 0 : -638;
}
