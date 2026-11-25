#include "CVirtualMachine.h"
#include <windows.h>
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

class ScriptCommand {
public:
    int PRINTOBJECT(int, int);
};

// FUNCTION: 0x0064E1A0
int ScriptCommand::PRINTOBJECT(int, int)
{
    void* obj;
    int value;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return -639;
    int m = g_pVirtualMachine->StackPopInteger(&value) != 0 ? -1 : 0;
    int t = m & 0x27f;
    _ReadWriteBarrier();
    return t + (int)0xFFFFFD81;
}
