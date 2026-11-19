#include <windows.h>

struct CObject {
    char pad0[0x3c4];
    int teamId;
};

class CClientExoApp {
public:
    CObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
extern int g_invalidTeamId;

class ScriptCommand {
public:
    int GETTEAMID(int, int);
};

// FUNCTION: 0x0065BCD0
int ScriptCommand::GETTEAMID(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int team = g_invalidTeamId;
    CObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        team = obj->teamId;
    return g_pVirtualMachine->StackPushInteger(team) ? 0 : -638;
}
