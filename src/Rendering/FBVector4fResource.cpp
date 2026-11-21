#include "../../include/Renderer/FBVector4fResource.h"

namespace Math {
class VectorUA4f {
public:
    VectorUA4f(float x, float y, float z, float w);
    VectorUA4f(const VectorUA4f& src);
    float v[4];
};
}

inline void* operator new(unsigned, int* p) { return p; }

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

int __cdecl swscanf(const wchar_t* buffer, const wchar_t* format, ...);

// From src/Rendering/0x0045E110_Renderer_FBVector4fResource_FBVector4fResource.cpp
// FUNCTION: 0x0045E110
Renderer::FBVector4fResource::FBVector4fResource(const std::wstring& name)
    : FrameBufferResource(name, 4)
{
    int tmp[4];
    ((Math::VectorUA4f*)vecRaw)->Math::VectorUA4f::VectorUA4f(*new (tmp) Math::VectorUA4f(0.0f, 0.0f, 0.0f, 0.0f));
}

// From src/Rendering/0x0045EE20_Renderer_FBVector4fResource_SetAttribute.cpp
// FUNCTION: 0x0045EE20
void Renderer::FBVector4fResource::SetAttribute(wchar_t* name, wchar_t* value)
{
    if (_wcsicmp(name, L"value") == 0) {
        int r = swscanf(value, L"%f %f %f %f", &vecRaw[0], &vecRaw[1], &vecRaw[2], &vecRaw[3]);
        dirty = r == 4;
        return;
    }
    if (_wcsicmp(name, L"expose") == 0) {
        if (_wcsicmp(value, L"true") == 0) {
            exposed = 1;
            exposeMode = 0;
            return;
        }
        exposed = 0;
        return;
    }
    if (_wcsicmp(name, L"animatable") == 0) {
        animatable = _wcsicmp(value, L"true") == 0;
    }
}
