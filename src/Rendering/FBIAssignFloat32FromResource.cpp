#include "../../include/Renderer/FBIAssignFloat32FromResource.h"
// The filter header has a shorter instruction declaration used only through pointers.
#define FrameBufferInstruction FrameBufferFilterInstruction
#include "Renderer/FrameBufferFilter.h"  // verified class header (tools/adopt.py)
#undef FrameBufferInstruction

#pragma strict_gs_check(on)

// From src/Rendering/0x0045F3A0_Renderer_FBIAssignFloat32FromResource_FBIAssignFloat32FromResource.cpp
// FUNCTION: 0x0045F3A0
Renderer::FBIAssignFloat32FromResource::FBIAssignFloat32FromResource(void* resource, void* filter, const wchar_t* param)
{
    if (filter != 0 && resource != 0 && param != 0) {
        std::wstring name(param);
        field10 = (FBFloat32Resource*)resource;
        field0C = ((FrameBufferFilter*)filter)->GetFloatParameter(&name);
        if (field0C == 0) {
            field0C = ((FrameBufferFilter*)filter)->SetFloatParameter(&name, field10->GetValue());
        }
        if (field0C != 0) {
            field4 = 1;
        }
    }
}

// From src/Rendering/0x0045F490_Renderer_FBIAssignFloat32FromResource_Execute.cpp
// FUNCTION: 0x0045F490
void Renderer::FBIAssignFloat32FromResource::Execute()
{
    if (field4 != 0) {
        *field0C = field10->GetValue();
    }
}






