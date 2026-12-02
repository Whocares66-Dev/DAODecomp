#include "Renderer/FBIAssignFloat32ToResource.h"

// From src/Rendering/0x0045F380_Renderer_FBIAssignFloat32ToResource_Execute.cpp
// FUNCTION: 0x0045F380
void Renderer::FBIAssignFloat32ToResource::Execute()
{
    if (this->enabled != 0)
    {
        float v = this->value;
        this->target->SetValue(v);
    }
}
