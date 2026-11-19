#include <windows.h>

class ScriptBackend {
public:
    bool ForScript_IsFollowerLocked(int obj);
};

class CCPlayer {
public:
    char pad0[0x58];
    ScriptBackend* backend;
};

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
};

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ISFOLLOWERLOCKED(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065EAD0
int ScriptCommand::ISFOLLOWERLOCKED(int, int)
{
    int obj = -1;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0 && p->backend != 0) {
        result = p->backend->ForScript_IsFollowerLocked(obj);
    }
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : -638;
}
