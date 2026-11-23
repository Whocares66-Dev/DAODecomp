#include "../../include/Renderer/FBIAssignFloat32.h"

namespace std {
struct wstring {
    wchar_t buf[8];
    int pad[3];
    wstring(const wchar_t* s);
    ~wstring();
};
}

#define std FrameBufferFilterStd
#define ECBase FrameBufferFilterECBase
#define Graphics FrameBufferFilterGraphics
#include "Renderer/FrameBufferFilter.h"
#undef Graphics
#undef ECBase
#undef std

// From src/Rendering/0x0045D400_Renderer_FBIAssignFloat32_FBIAssignFloat32.cpp
// FUNCTION: 0x0045D400
Renderer::FBIAssignFloat32::FBIAssignFloat32(Renderer::FrameBufferFilter* filter, const wchar_t* param, float v)
    : FrameBufferInstruction(0)
{
    if (filter != 0) {
        std::wstring name(param);
        value = v;
        target = filter->GetFloatParameter(&name);
        if (target == 0) {
            target = filter->SetFloatParameter(&name, value);
        }
        if (target != 0) {
            enabled = 1;
        }
    }
}

// From src/Rendering/0x0045D4D0_Renderer_FBIAssignFloat32_Execute.cpp
// FUNCTION: 0x0045D4D0
void Renderer::FBIAssignFloat32::Execute()
{
    if (this->enabled != 0) {
        *this->target = this->value;
    }
}
