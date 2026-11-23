#include "../../include/Renderer/FBIAssignFloat32ToResource.h"

// From src/Rendering/0x0045D3C0_Renderer_FBIAssignFloat32ToResource_FBIAssignFloat32ToResource.cpp
// FUNCTION: 0x0045D3C0
Renderer::FBIAssignFloat32ToResource::FBIAssignFloat32ToResource(FBFloat32Resource* resource, float value)
    : FrameBufferInstruction(3)
{
    if (resource->type4 != 3) {
        this->enabled = 0;
        return;
    }
    this->target = resource;
    this->value = value;
    this->enabled = 1;
}

// From src/Rendering/0x0045F380_Renderer_FBIAssignFloat32ToResource_Execute.cpp
// FUNCTION: 0x0045F380
void Renderer::FBIAssignFloat32ToResource::Execute()
{
    if (this->enabled != 0) {
        float v = this->value;
        this->target->SetValue(v);
    }
}
