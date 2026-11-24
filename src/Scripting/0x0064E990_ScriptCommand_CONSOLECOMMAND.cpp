#include <windows.h>
#include "ECBase/ECString.h"


class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(ECBase::ECString* value);
    int StackPushString(ECBase::ECString* s);
};

extern CVirtualMachine* g_pVirtualMachine;

namespace Console {
class Console {
public:
    static void* Get();
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual ECBase::ECString* vf10(ECBase::ECString* out, int flag);
};
}

class ScriptCommand {
public:
    int CONSOLECOMMAND(int, int);
};

// FUNCTION: 0x0064E990
int ScriptCommand::CONSOLECOMMAND(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    Console::Console* c = (Console::Console*)Console::Console::Get();
    ECBase::ECString* t = c->vf10(&a, 0);
    b = *t;
    if (g_pVirtualMachine->StackPushString(&b) == 0)
        return -638;
    return 0;
}
