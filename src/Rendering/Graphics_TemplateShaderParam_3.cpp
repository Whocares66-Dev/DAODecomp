#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)

namespace Graphics {
template <class T>
class TemplateShaderParam : public MaterialParam {
public:
    TemplateShaderParam(void* name, int kind);
    virtual ~TemplateShaderParam();
    virtual void GetMemoryFootprint(int* own, int* children);
    virtual void vf18();
    virtual void SetValue(const void* data, unsigned int size, void* block);
    int unk24;
    int unk28;
    int unk2C;
};
}

namespace Math {
struct Color4f { float c[4]; };
}

namespace Graphics {


__declspec(noinline) void MaterialParam::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x24;
}

template <class T>
class TemplateShaderParam;

template <>
class TemplateShaderParam<Math::Color4f> : public MaterialParam {
public:
    void GetMemoryFootprint(int* bytes, int* other);
};
}

// From src/Rendering/0x0050FA80_Graphics_TemplateShaderParam_TemplateShaderParam.cpp
// FUNCTION: 0x0050FA80
template <>
Graphics::TemplateShaderParam<float>::TemplateShaderParam(void* name, int kind) : MaterialParam(kind)
{
    unk28 = 0;
    unk2C = 0;
    SetName(name);
}

// From src/Rendering/0x0050FE60_Graphics_TemplateShaderParam_GetMemoryFootprint.cpp
// FUNCTION: 0x0050FE60
void Graphics::TemplateShaderParam<Math::Color4f>::GetMemoryFootprint(int* bytes, int* other)
{
    int* pb = bytes;
    int* po = other;
    *pb = 0;
    *po = 0;
    MaterialParam::GetMemoryFootprint((int*)&bytes, (int*)&other);
    *pb = *pb + (unsigned int)bytes + 0x3c;
    *po = *po + (unsigned int)other;
}
