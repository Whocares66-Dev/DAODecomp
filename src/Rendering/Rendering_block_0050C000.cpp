#include "WideStringStream.h"
#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)

namespace Graphics {


class MaterialTextureParam {
public:
    int pad0[9];
    Texture* unk24;
    unsigned short unk28;
    bool Apply(void* vs, void* ps, void* unknown, void* driver);
};
}

namespace Math {
class Matrix4x4f;
}

namespace Graphics {
template <class T>
class TemplateShaderParam : public MaterialParam {
public:
    TemplateShaderParam(const void* name, int usage);
    virtual ~TemplateShaderParam();
    virtual void GetMemoryFootprint(int* own, int* children);
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver);
    virtual void vf18();
    virtual void SetValue(const void* data, unsigned int size, void* block);
    char pad24[0x4c];
    int unk70;
    int unk74;
};
}

// From src/Rendering/0x0050F440_ResetWideStringStream.cpp
// FUNCTION: 0x0050F440
WideStringStream* WideStringStream::ResetWideStringStream(ECBase::ECString text)
{
    stream.clear();
    std::wostream& os = stream;
    text.WriteTo(os);
    return this;
}

// From src/Rendering/0x0050F7E0_Graphics_MaterialTextureParam_Apply.cpp
// FUNCTION: 0x0050F7E0
bool Graphics::MaterialTextureParam::Apply(void* vs, void* ps, void* unknown, void* driver)
{
    if (unk24 != 0) {
        unk24->BindToStage(unk28, driver);
        return true;
    }
    return false;
}

// From src/Rendering/0x0050FBE0_Graphics_TemplateShaderParam_TemplateShaderParam.cpp
// FUNCTION: 0x0050FBE0
template <>
Graphics::TemplateShaderParam<Math::Matrix4x4f>::TemplateShaderParam(const void* name, int usage)
    : MaterialParam(usage)
{
    unk70 = 0;
    unk74 = 0;
    SetName((void*)name);
}
