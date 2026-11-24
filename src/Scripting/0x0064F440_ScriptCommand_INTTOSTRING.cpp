#include "ECBase/ECString.h"
#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushString(ECBase::ECString* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int INTTOSTRING(int, int);
};

// FUNCTION: 0x0064F440
int ScriptCommand::INTTOSTRING(int, int)
{
    int v;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    ((ECBase::ECString*)&s)->IntToWide(v);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}
