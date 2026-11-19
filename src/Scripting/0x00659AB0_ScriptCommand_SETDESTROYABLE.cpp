#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

class CGameObject {
public:
    char pad0[0x2bc];
    bool destroyable;
};

class CClientExoApp {
public:
    CGameObject* GetObjectById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETDESTROYABLE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00659AB0
int ScriptCommand::SETDESTROYABLE(int, int)
{
    unsigned int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CGameObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        o->destroyable = flag != 0;
    return 0;
}
