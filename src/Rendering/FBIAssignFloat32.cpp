// The original translation unit of the object 0x0045D3C0..0x0045D4E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/FBIAssignFloat32ToResource.h"
#include "Renderer/FBIAssignFloat32.h"
#include "Renderer/FrameBufferFilter.h"

// From
// src/Rendering/0x0045D3C0_Renderer_FBIAssignFloat32ToResource_FBIAssignFloat32ToResource.cpp
// FUNCTION: 0x0045D3C0
Renderer::FBIAssignFloat32ToResource::FBIAssignFloat32ToResource(FBFloat32Resource *resource, float value)
    : FrameBufferInstruction(3)
{
    if (resource->kind != 3)
    {
        this->enabled = 0;
        return;
    }
    this->target = resource;
    this->value = value;
    this->enabled = 1;
}

// From src/Rendering/0x0045D400_Renderer_FBIAssignFloat32_FBIAssignFloat32.cpp
// FUNCTION: 0x0045D400
Renderer::FBIAssignFloat32::FBIAssignFloat32(Renderer::FrameBufferFilter *filter, const wchar_t *param, float v)
    : FrameBufferInstruction(0)
{
    if (filter != 0)
    {
        ECBase::ECString name(param);
        value = v;
        target = filter->GetFloatParameter(&name);
        if (target == 0)
        {
            target = filter->SetFloatParameter(&name, value);
        }
        if (target != 0)
        {
            enabled = 1;
        }
    }
}

// From src/Rendering/0x0045D4D0_Renderer_FBIAssignFloat32_Execute.cpp
// FUNCTION: 0x0045D4D0
void Renderer::FBIAssignFloat32::Execute()
{
    if (this->enabled != 0)
    {
        *this->target = this->value;
    }
}
