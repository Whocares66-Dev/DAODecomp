#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushString(ECBase::ECString* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int INTTOHEXSTRING(int, int);
};

#pragma inline_depth(1)
#pragma strict_gs_check(on)
// FUNCTION: 0x0064FBC0
int ScriptCommand::INTTOHEXSTRING(int, int)
{
    ECBase::ECString s;
    int v;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    ECBase::ECString::Format(&s, (unsigned short*)L"0x%08x", v);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}
