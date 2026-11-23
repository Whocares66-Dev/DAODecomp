#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPushString(ECBase::ECString* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int OBJECTTOSTRING(int, int);
    int unk0;
    int mode;
};

#pragma strict_gs_check(on)

// FUNCTION: 0x0064F890
int ScriptCommand::OBJECTTOSTRING(int, int)
{
    ECBase::ECString s;
    int v;
    if (g_pVirtualMachine->StackPopObject(&v) == 0)
        return -639;
    ECBase::ECString::Format(&s, (unsigned short*)L"%d", v);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}
