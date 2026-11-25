#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

#include "Stub.h"

struct ECObject {
    char pad0[0x20];
    int field20;
};

namespace ECMemory {
}



// FUNCTION: 0x00650F90
int ScriptCommand::GETAREAFROMLOCATION(int, int)
{
    void* obj = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, &obj) == 0)
        return -639;
    int v = ((ECObject*)obj)->field20;
    if (g_pVirtualMachine->StackPushObject(v) == 0)
        return -638;
    if (obj == 0)
        return 0;
    Stub* s = (Stub*)obj;
    s->NoOp();
    ::operator delete(s);
    return 0;
}
