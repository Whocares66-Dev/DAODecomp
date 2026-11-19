#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopFloat(float* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptBackend {
public:
    void ForScript_InitHeartbeat(float interval);
};

class ScriptCommand {
public:
    int INITHEARTBEAT(int, int);
};

// FUNCTION: 0x00666380
int ScriptCommand::INITHEARTBEAT(int, int)
{
    int obj;
    obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    ScriptBackend* backend = (ScriptBackend*)g_clientExoApp->GetCreatureById((unsigned int)obj);
    float interval = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&interval) == 0)
        return -639;
    if (backend != 0)
        backend->ForScript_InitHeartbeat(interval);
    return 0;
}
