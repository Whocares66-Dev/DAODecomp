#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern int g_timeBeforeDecay;

class ScriptCommand {
public:
    int SETCREATURES_TIME_BEFORE_DECAY(int, int);
};

// FUNCTION: 0x00665630
int ScriptCommand::SETCREATURES_TIME_BEFORE_DECAY(int param, int)
{
    int value = 0;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    if (param == 0x2be)
        g_timeBeforeDecay = value;
    return 0;
}
