#include "../../include/Renderer/FBIAssignVector4fFromResource.h"

// The filter header carries an independent instruction layout. Keep the
// consolidated class's instruction base unchanged.
#define FrameBufferInstruction FrameBufferFilterInstruction
#include "Renderer/FrameBufferFilter.h"
#undef FrameBufferInstruction

#pragma strict_gs_check(on)

// From src/Rendering/0x0045D5F0_Renderer_FBIAssignVector4fFromResource_FBIAssignVector4fFromResource.cpp
// FUNCTION: 0x0045D5F0
Renderer::FBIAssignVector4fFromResource::FBIAssignVector4fFromResource(void* resource, void* filter, wchar_t* param)
{
    if (filter != 0 && resource != 0 && param != 0) {
        std::wstring name(param);
        this->srcBase = (char*)resource;
        Renderer::FrameBufferFilter* f = (Renderer::FrameBufferFilter*)filter;
        this->dest = (Math::VectorUA4f*)f->GetVector4Parameter(&name);
        if (this->dest == 0) {
            float* init = (float*)(this->srcBase + 0x2c);
            this->dest = (Math::VectorUA4f*)f->SetVector4Parameter(&name, init);
        }
        if (this->dest != 0) {
            this->enabled = 1;
        }
    }
}

// From src/Rendering/0x0045D6D0_Renderer_FBIAssignVector4fFromResource_Execute.cpp
// FUNCTION: 0x0045D6D0
void Renderer::FBIAssignVector4fFromResource::Execute()
{
    if (this->enabled != 0) {
        this->dest->VectorUA4f::VectorUA4f(this->srcBase + 0x2c);
    }
}
