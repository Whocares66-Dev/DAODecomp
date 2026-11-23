#include "VC8StringOperations.h"
#include "../../include/Renderer/FBIAssignEclipseParameter.h"

#define DAO_ECSTRING_NATIVE_STL
#include "Renderer/FrameBufferFilter.h"
#undef DAO_ECSTRING_NATIVE_STL

// From src/Rendering/0x0045D4E0_Renderer_FBIAssignEclipseParameter_FBIAssignEclipseParameter.cpp
// FUNCTION: 0x0045D4E0
Renderer::FBIAssignEclipseParameter::FBIAssignEclipseParameter(EclipseSource* resource, FrameBufferFilter* filter, wchar_t* param)
    : FrameBufferInstruction(2)
{
    if (filter != 0 && resource != 0 && param != 0 && resource->ready != 0) {
        std::wstring name(param);
        this->source = resource;
        this->target = filter->GetFloatParameter(&name);
        if (this->target == 0) {
            this->target = filter->SetFloatParameter(&name, 0.0f);
        }
        if (this->target != 0) {
            this->enabled = 1;
        }
    }
}

// From src/Rendering/0x0045D5D0_Renderer_FBIAssignEclipseParameter_Execute.cpp
// FUNCTION: 0x0045D5D0
void Renderer::FBIAssignEclipseParameter::Execute()
{
    if (this->enabled != 0) {
        *this->target = this->source->value;
    }
}
