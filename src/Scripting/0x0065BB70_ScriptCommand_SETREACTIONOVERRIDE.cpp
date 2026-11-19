#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

class CGameObject {
public:
    int pad0[0x3b8 / 4];
    int reactionOverride;
    int reactionOverrideValue;
};

class CClientExoApp {
public:
    CGameObject* GetObjectById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETREACTIONOVERRIDE(int, int);
};

// FUNCTION: 0x0065BB70
int ScriptCommand::SETREACTIONOVERRIDE(int, int)
{
    unsigned int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CGameObject* p = g_clientExoApp->GetObjectById(obj);
    if (p != 0) {
        p->reactionOverride = 1;
        p->reactionOverrideValue = value;
    }
    return 0;
}
