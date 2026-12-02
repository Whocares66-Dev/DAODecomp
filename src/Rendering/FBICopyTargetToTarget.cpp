#include "Renderer/FBICopyTargetToTarget.h"
#include "Graphics/GraphicsDriver.h"

namespace Graphics
{
GraphicsDriver *__cdecl GetCurrentDriver();
}

// From
// src/Rendering/0x0045D6F0_Renderer_FBICopyTargetToTarget_FBICopyTargetToTarget.cpp
// FUNCTION: 0x0045D6F0
Renderer::FBICopyTargetToTarget::FBICopyTargetToTarget(RenderTargetObj *s, RenderTargetObj *d, int f)
    : FrameBufferInstruction(7)
{
    if (s != 0 && d != 0 && s->ready && d->ready)
    {
        this->dst = d;
        this->src = s;
        this->param = f;
        this->enabled = true;
    }
}

// From src/Rendering/0x0045D740_Renderer_FBICopyTargetToTarget_Execute.cpp
// FUNCTION: 0x0045D740
void Renderer::FBICopyTargetToTarget::Execute()
{
    if (this->enabled)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
        drv->StretchRect((void *)this->src->handle, (void *)this->dst->handle, 0, 0, this->param);
    }
}
