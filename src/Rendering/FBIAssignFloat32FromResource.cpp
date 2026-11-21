#include "../../include/Renderer/FBIAssignFloat32FromResource.h"

namespace std {
class wstring {
public:
    int pad[5];
    wchar_t buf[4];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Renderer {
class FrameBufferFilter {
public:
    float* GetFloatParameter(void* name);
    float* SetFloatParameter(void* name, float initial);
};
}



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

#define enabled field4
#define target field0C
#define resource field10
// From src/Rendering/0x0045F490_Renderer_FBIAssignFloat32FromResource_Execute.cpp
// FUNCTION: 0x0045F490
void Renderer::FBIAssignFloat32FromResource::Execute()
{
    if (this->enabled != 0) {
        *this->target = this->resource->GetValue();
    }
}






