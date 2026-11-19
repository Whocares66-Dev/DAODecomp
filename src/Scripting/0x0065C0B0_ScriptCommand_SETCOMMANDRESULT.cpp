#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* object);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class GameObject {
public:
    char pad0[0x3d4];
    int commandResult;
};

class CClientExoApp {
public:
    GameObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETCOMMANDRESULT(int, int);
};

// FUNCTION: 0x0065C0B0
int ScriptCommand::SETCOMMANDRESULT(int, int)
{
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    GameObject* o = g_clientExoApp->GetObjectById((unsigned int)obj);
    if (o != 0)
        o->commandResult = value;
    return 0;
}
