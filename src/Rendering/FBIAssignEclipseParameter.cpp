// The original translation unit of the object 0x0045D4E0..0x0045D6F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/FBIAssignEclipseParameter.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FBIAssignVector4fFromResource.h"

// From
// src/Rendering/0x0045D4E0_Renderer_FBIAssignEclipseParameter_FBIAssignEclipseParameter.cpp
// FUNCTION: 0x0045D4E0
Renderer::FBIAssignEclipseParameter::FBIAssignEclipseParameter(EclipseSource *resource, FrameBufferFilter *filter,
                                                               wchar_t *param)
    : FrameBufferInstruction(2)
{
    if (filter != 0 && resource != 0 && param != 0 && resource->ready != 0)
    {
        ECBase::ECString name(param);
        this->source = resource;
        this->target = filter->GetFloatParameter(&name);
        if (this->target == 0)
        {
            this->target = filter->SetFloatParameter(&name, 0.0f);
        }
        if (this->target != 0)
        {
            this->enabled = 1;
        }
    }
}

// From src/Rendering/0x0045D5D0_Renderer_FBIAssignEclipseParameter_Execute.cpp
// FUNCTION: 0x0045D5D0
void Renderer::FBIAssignEclipseParameter::Execute()
{
    if (this->enabled != 0)
    {
        *this->target = this->source->value;
    }
}

// From
// src/Rendering/0x0045D5F0_Renderer_FBIAssignVector4fFromResource_FBIAssignVector4fFromResource.cpp
// FUNCTION: 0x0045D5F0
Renderer::FBIAssignVector4fFromResource::FBIAssignVector4fFromResource(void *resource, void *filter, wchar_t *param)
    : FrameBufferInstruction(4)
{
    if (filter != 0 && resource != 0 && param != 0)
    {
        ECBase::ECString name(param);
        this->srcBase = (char *)resource;
        Renderer::FrameBufferFilter *f = (Renderer::FrameBufferFilter *)filter;
        this->dest = (Math::VectorUA4f *)f->GetVector4Parameter(&name);
        if (this->dest == 0)
        {
            float *init = (float *)(this->srcBase + 0x2c);
            this->dest = (Math::VectorUA4f *)f->SetVector4Parameter(&name, init);
        }
        if (this->dest != 0)
        {
            this->enabled = 1;
        }
    }
}

// From
// src/Rendering/0x0045D6D0_Renderer_FBIAssignVector4fFromResource_Execute.cpp
// FUNCTION: 0x0045D6D0
void Renderer::FBIAssignVector4fFromResource::Execute()
{
    if (this->enabled != 0)
    {
        this->dest->VectorUA4f::VectorUA4f(this->srcBase + 0x2c);
    }
}
