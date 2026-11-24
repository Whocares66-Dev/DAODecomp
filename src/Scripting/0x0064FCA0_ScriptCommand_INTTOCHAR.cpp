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
    int INTTOCHAR(int, int);
};

// FUNCTION: 0x0064FCA0
int ScriptCommand::INTTOCHAR(int, int)
{
    char v[4];
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopInteger((int*)v) == 0)
        return -639;
    ((ECBase::ECString*)&s)->IntToWide(v[0]);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}
