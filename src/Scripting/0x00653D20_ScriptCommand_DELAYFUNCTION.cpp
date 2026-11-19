#include <windows.h>

namespace EC {
class WorldTimer {
public:
    int SecondsToDays(float seconds);
    int SecondsToDayMilliseconds(float seconds);
};
}

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CVirtualMachine {
public:
    int StackPopFloat(float* value);
    int StackPopCommand(int* value);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
    char pad0[0xd4];
    EC::WorldTimer* worldTimer;
    char pad1[0x1ac - 0xd8];
    AIMaster* aiMaster;
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int DELAYFUNCTION(int, int);
    int unk0;
    int unk4;
    int id;
};

// FUNCTION: 0x00653D20
int ScriptCommand::DELAYFUNCTION(int, int)
{
    float f;
    int cmd = 0;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopCommand(&cmd) == 0)
        return -639;
    if (g_clientExoApp->GetGameObjectById(id) != 0) {
        EC::WorldTimer* wt = g_clientExoApp->worldTimer;
        int days = wt->SecondsToDays(f);
        EC::WorldTimer* wt2 = g_clientExoApp->worldTimer;
        int ms = wt2->SecondsToDayMilliseconds(f);
        g_clientExoApp->aiMaster->AddEventDeltaTime(days, ms, id, id, 1, cmd);
    }
    return 0;
}
