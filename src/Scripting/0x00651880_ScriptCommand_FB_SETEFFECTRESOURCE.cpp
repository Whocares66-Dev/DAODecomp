#include "Renderer/FBFloat32Resource.h"  // verified class header (tools/adopt.py)
#include <windows.h>
#undef FindResource
// Complete omitted declarations without changing the verified class layouts.
#define Refresh() Refresh(); void* FindResource(void* name)
#define capacity capacity; wstring()
// This header's render-target view is distinct from the resource base above.
#define FrameBufferResource EffectsRenderTargetResource
#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)
#undef FrameBufferResource
#undef capacity
#undef Refresh

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPopFloat(float* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern Renderer::FrameBufferEffects* g_currentFrameBufferEffects;

class ScriptCommand {
public:
    int FB_SETEFFECTRESOURCE(int, int);
    int unk0;
    int mode;
};

#pragma strict_gs_check(on)
// FUNCTION: 0x00651880
int ScriptCommand::FB_SETEFFECTRESOURCE(int, int)
{

    std::wstring name;
    std::wstring res;
    float value;
    if (!g_pVirtualMachine->StackPopString(&name)) return -639;
    if (!g_pVirtualMachine->StackPopString(&res)) return -639;
    if (!g_pVirtualMachine->StackPopFloat(&value)) return -639;
        if (g_currentFrameBufferEffects != 0) {
            Renderer::FrameBufferEffect* e = g_currentFrameBufferEffects->Find((ECBase::ECString*)&name);
            if (e == 0) return 0;
            {
                Renderer::FBFloat32Resource* r = (Renderer::FBFloat32Resource*)e->FindResource(&res);
                if (r != 0 && r->kind == 3)
                    r->SetValue(value);
            }
        }
    return 0;

}
