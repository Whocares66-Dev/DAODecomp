#include <windows.h>
#include "ECBase/ECString.h"



class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(ECBase::ECString* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int FINDSUBSTRING(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00650550
int ScriptCommand::FINDSUBSTRING(int, int)
{
    ECBase::ECString haystack;
    ECBase::ECString needle;
    int pos;
    if (g_pVirtualMachine->StackPopString(&haystack) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&needle) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&pos) == 0)
        return -639;
    int r = haystack.find(needle, pos);
    if (g_pVirtualMachine->StackPushInteger(r) == 0)
        return -638;
    return 0;
}
