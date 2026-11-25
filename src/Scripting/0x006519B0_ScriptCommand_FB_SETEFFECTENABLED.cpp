#include "CVirtualMachine.h"
#include <windows.h>
#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)
extern Renderer::FrameBufferEffects* g_currentFrameBufferEffects;

class ScriptCommand {
public:
    int FB_SETEFFECTENABLED(int, int);
};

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
