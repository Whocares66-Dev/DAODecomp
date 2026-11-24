#include <windows.h>
#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(ECBase::ECString* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern Renderer::FrameBufferEffects* g_currentFrameBufferEffects;

class ScriptCommand {
public:
    int FB_SETEFFECTENABLED(int, int);
};

#pragma strict_gs_check(on)
// FUNCTION: 0x006519B0
int ScriptCommand::FB_SETEFFECTENABLED(int, int)
{
    ECBase::ECString name;
    int enabled;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&enabled) == 0)
        return -639;
    if (g_currentFrameBufferEffects != 0) {
        Renderer::FrameBufferEffect* fx = g_currentFrameBufferEffects->Find(&name);
        if (fx != 0)
            fx->SetEnabled(enabled != 0);
    }
    return 0;
}
