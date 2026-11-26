#include "Math/Vector4f.h"
#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)

namespace Graphics {
template <class T>
class TemplateShaderParam : public MaterialParam {
public:
    TemplateShaderParam(const void* name, int usage);
    virtual ~TemplateShaderParam();
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver);
    virtual void vf18();
    virtual void SetValue(const void* data, unsigned int size, void* block);
    static void* Create(const void* name);
    int unk24;
    int unk28;
    int unk2C;
    T value;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
};
}

namespace Math {
class Vector4f;
}

namespace Graphics {


template<class T>
class TemplateShaderParamRef : public MaterialParam {
public:
    void GetMemoryFootprint(int* bytes, int* other);
};
}

__declspec(noinline) void Graphics::MaterialParam::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
}

namespace Graphics {
class MaterialTextureParam {
public:
    int pad0[10];
    unsigned short unk28;
    void SetSamplerIndex(unsigned short index);
};
}

// From src/Rendering/0x00510120_Graphics_TemplateShaderParam_Create.cpp
// FUNCTION: 0x00510120
template <>
void* Graphics::TemplateShaderParam<Math::Vector4f>::Create(const void* name)
{
    return new Graphics::TemplateShaderParam<Math::Vector4f>(name, 0);
}

// From src/Rendering/0x00510410_Graphics_TemplateShaderParamRef_GetMemoryFootprint.cpp
// FUNCTION: 0x00510410
template<>
void Graphics::TemplateShaderParamRef<Math::Vector4f>::GetMemoryFootprint(int* bytes, int* other)
{
    int* b = bytes;
    int* o = other;
    *b = 0;
    *o = 0;
    MaterialParam::GetMemoryFootprint((int*)&bytes, (int*)&other);
    *b = *b + (unsigned int)bytes + 0x60;
    *o = *o + (unsigned int)other;
}

// From src/Rendering/0x005105C0_Graphics_MaterialTextureParam_SetSamplerIndex.cpp
// FUNCTION: 0x005105C0
void Graphics::MaterialTextureParam::SetSamplerIndex(unsigned short index)
{
    unk28 = index;
}
