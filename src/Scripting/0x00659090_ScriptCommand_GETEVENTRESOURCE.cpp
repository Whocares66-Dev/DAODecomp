#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "ECBase/ECString.h"



extern ECBase::ECString g_emptyString;

class CScriptEvent {
public:
    virtual ~CScriptEvent();
    void* GetResource(unsigned int index);
};

class ECResMan {
public:
    static bool IsValidResourceName(ECBase::ECString* name, bool strictSingleDot);
};



// FUNCTION: 0x00659090
int ScriptCommand::GETEVENTRESOURCE(int, int)
{
    CScriptEvent* ev;
    int idx;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&ev) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    s = *(ECBase::ECString*)ev->GetResource(idx);
    if (s.size() > 0)
    {
        if (!ECResMan::IsValidResourceName(&s, false))
            s = g_emptyString;
    }
    if (g_pVirtualMachine->StackPushResource(&s) == 0)
        return -638;
    if (ev != 0)
    {
        delete ev;
        ev = 0;
    }
    return 0;
}
