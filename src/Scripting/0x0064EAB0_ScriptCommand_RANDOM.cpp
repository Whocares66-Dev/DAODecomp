#include <windows.h>
#include "RandomGenerator.h"  // verified class header (tools/adopt.py)



namespace EngineServices {
    void* __cdecl GetRandomGenerator();
}

class CVirtualMachine {
public:
    int StackPopInteger(int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int RANDOM(int, int);
    int SETCONTROLLABLE(int, int);
    int SETROAMRADIUS(int, int);
    int GETITEMMATERIALPROGRESSION(int, int);
    int GETPREVIOUSCOMMAND(int, int);
    int GETBASEITEMTYPE(int, int);
    int GETCURRENTCOMMAND(int, int);
    int CLEARAMBIENTDIALOGS(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0064EAB0
int ScriptCommand::RANDOM(int, int)
{
    int range;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopInteger(&range) == 0)
        return -0x27f;
    if (range != 0) {
        RandomGenerator* gen = (RandomGenerator*)EngineServices::GetRandomGenerator();
        result = gen->Next();
        result = result % range;
        if (range < 0)
            result = -result;
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -0x27e;
}
