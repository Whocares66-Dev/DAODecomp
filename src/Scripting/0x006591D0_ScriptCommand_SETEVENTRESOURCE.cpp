#include "ScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CScriptEvent {
public:
    virtual ~CScriptEvent();
    void ForScript_SetEventResource(unsigned int index, ECBase::ECString* value);
};



// FUNCTION: 0x006591D0
int ScriptCommand::SETEVENTRESOURCE(int, int)
{
    CScriptEvent* backend;
    int idx;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&backend) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopResource(&s) == 0)
        return -639;
    backend->ForScript_SetEventResource(idx, &s);
    if (g_pVirtualMachine->StackPushEngineStructure(0, backend) == 0)
        return -638;
    if (backend != 0)
    {
        delete backend;
        backend = 0;
    }
    return 0;
}
