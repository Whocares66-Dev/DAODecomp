// The original translation unit of the object 0x0045D6F0..0x0045D7E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/FBICopyTargetToTarget.h"
#include "Graphics/GraphicsDriver.h"
#include "Renderer/FBICopyBackbufferToTarget.h"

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

// From
// src/Rendering/0x0045D780_Renderer_FBICopyBackbufferToTarget_FBICopyBackbufferToTarget.cpp
// FUNCTION: 0x0045D780
Renderer::FBICopyBackbufferToTarget::FBICopyBackbufferToTarget(void *target) : FrameBufferInstruction(8)
{
    if (target != 0)
    {
        this->target = target;
        enabled = 1;
    }
}

// From src/Rendering/0x0045D7B0_Renderer_FBICopyBackbufferToTarget_Execute.cpp
// FUNCTION: 0x0045D7B0
void Renderer::FBICopyBackbufferToTarget::Execute()
{
    if (this->enabled != 0)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
        drv->CopyBackBufferToSurface((void *)static_cast<RenderTargetObj *>(this->target)->handle, 0);
    }
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Renderer::FBICopyTargetToTarget::Refresh()
{
}
