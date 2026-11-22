#include <windows.h>
// Complete the omitted default constructor without changing the string layout.
#define capacity capacity; wstring()
#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)
#undef capacity

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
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
    std::wstring name;
    int enabled;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&enabled) == 0)
        return -639;
    if (g_currentFrameBufferEffects != 0) {
        Renderer::FrameBufferEffect* fx = g_currentFrameBufferEffects->Find((ECBase::ECString*)&name);
        if (fx != 0)
            fx->SetEnabled(enabled != 0);
    }
    return 0;
}
