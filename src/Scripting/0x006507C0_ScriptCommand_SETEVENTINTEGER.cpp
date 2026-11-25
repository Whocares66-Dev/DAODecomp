#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CDataArrays {
public:
    virtual ~CDataArrays();
    void SetInteger(int, int);
};



// FUNCTION: 0x006507C0
int ScriptCommand::SETEVENTINTEGER(int, int)
{
    CDataArrays* cs;
    int a;
    int b;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&cs) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    if (cs != 0)
        cs->SetInteger(a, b);
    if (g_pVirtualMachine->StackPushEngineStructure(0, cs) == 0)
        return -638;
    if (cs != 0)
        delete cs;
    return 0;
}
