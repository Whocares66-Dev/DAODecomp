#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)

namespace Graphics {
template <class T>
class TemplateShaderParam : public MaterialParam {
public:
    TemplateShaderParam(void* name, int kind);
    virtual ~TemplateShaderParam();
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver);
    virtual void vf18();
    virtual void SetValue(const void* data, unsigned int size, void* block);
    static void* Create(const void* name);
    int unk24;
    int unk28;
    int unk2C;
};
}

namespace Graphics {


template<class T>
class TemplateShaderParamRef : public MaterialParam {
public:
    void GetMemoryFootprint(int* bytes, int* other);
};

template<>
class TemplateShaderParamRef<float> : public MaterialParam {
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
    char pad0[0x28];
    unsigned short unk28;
    unsigned short GetSamplerIndex();
};
}

// From src/Rendering/0x005100B0_Graphics_TemplateShaderParam_Create.cpp
// FUNCTION: 0x005100B0
template <>
void* Graphics::TemplateShaderParam<float>::Create(const void* name)
{
    return new Graphics::TemplateShaderParam<float>((void*)name, 0);
}

// From src/Rendering/0x005103C0_Graphics_TemplateShaderParamRef_GetMemoryFootprint.cpp
// FUNCTION: 0x005103C0
void Graphics::TemplateShaderParamRef<float>::GetMemoryFootprint(int* bytes, int* other)
{
    int* b = bytes;
    int* o = other;
    *b = 0;
    *o = 0;
    MaterialParam::GetMemoryFootprint((int*)&bytes, (int*)&other);
    *b = *b + (unsigned int)bytes + 0x34;
    *o = *o + (unsigned int)other;
}

// From src/Rendering/0x005105B0_Graphics_MaterialTextureParam_GetSamplerIndex.cpp
// FUNCTION: 0x005105B0
unsigned short Graphics::MaterialTextureParam::GetSamplerIndex()
{
    return unk28;
}
