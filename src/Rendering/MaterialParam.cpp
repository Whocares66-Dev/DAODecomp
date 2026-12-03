#include "Graphics/MaterialParam.h"
#include "Graphics/MaterialTextureParam.h"
#include "Graphics/MaterialTextureParamRef.h"
#include "Graphics/TemplateShaderParam.h"
#include "Graphics/TemplateShaderParamRef.h"

#include "Graphics/MaterialParameterBlock.h"
#include "Graphics/MaterialParameterNames.h"
#include "Graphics/Texture.h"
#include "Math/Matrix4x4f.h"
#include "Math/Vector4f.h"
#include "Multithreading/SynchSafePointer.h"

namespace Graphics
{

MaterialParam::~MaterialParam()
{
}

template <class T> unsigned int TemplateShaderParam<T>::GetValueSize()
{
    return sizeof(T);
}

template <class T> bool TemplateShaderParam<T>::Apply(void *vs, void *ps, void *unknown, void *driver)
{
    return true;
}

// FUNCTION: 0x0050F7E0
bool MaterialTextureParam::Apply(void *vs, void *ps, void *unknown, void *driver)
{
    if (texture != 0)
    {
        texture->BindToStage(samplerIndex, driver);
        return true;
    }
    return false;
}

// From src/Rendering/0x0050F810_Graphics_MaterialParam_SetName.cpp
// FUNCTION: 0x0050F810
void Graphics::MaterialParam::SetName(void *name)
{
    void *names = Graphics::MaterialParameterNames::Get();
    nameId = ((Graphics::MaterialParameterNames *)names)->GetOrAddId(name);
}

// From src/Rendering/0x0050F830_Graphics_MaterialParam_GetName.cpp
// FUNCTION: 0x0050F830
void *Graphics::MaterialParam::GetName()
{
    void *names = Graphics::MaterialParameterNames::Get();
    return ((Graphics::MaterialParameterNames *)names)->GetName(nameId);
}

// From src/Rendering/0x0050F850_Graphics_MaterialParam_GetMemoryFootprint.cpp
// FUNCTION: 0x0050F850
void Graphics::MaterialParam::GetMemoryFootprint(int *own, int *children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x24;
}

// FUNCTION: 0x0050F870
void MaterialTextureParam::GetMemoryFootprint(int *own, int *children)
{
    int baseOwn;
    int baseChildren;
    *own = 0;
    *children = 0;
    MaterialParam::GetMemoryFootprint(&baseOwn, &baseChildren);
    *own += baseOwn + static_cast<int>(sizeof(MaterialTextureParam));
    *children += baseChildren;
}

// From
// src/Rendering/0x0050F8B0_Graphics_MaterialTextureParamRef_GetMemoryFootprint.cpp
// FUNCTION: 0x0050F8B0
void Graphics::MaterialTextureParamRef::GetMemoryFootprint(int *own, int *children)
{
    int *o = own;
    int *c = children;
    *o = 0;
    *c = 0;
    reinterpret_cast<Graphics::MaterialParam *>(this)->MaterialParam::GetMemoryFootprint((int *)&own, (int *)&children);
    *o += 0x4c + (unsigned int)own;
    *c += (unsigned int)children;
}

// FUNCTION: 0x0050F8F0
void MaterialTextureParam::SetValue(const void *data, unsigned int bytes, void *pass)
{
    typedef Multithreading::SynchSafePointer<Texture> TexturePointer;
    texture = static_cast<TexturePointer *>(const_cast<void *>(data))->Get();
}

// From src/Rendering/0x0050FA20_Graphics_MaterialParam_MaterialParam.cpp
// FUNCTION: 0x0050FA20
Graphics::MaterialParam::MaterialParam(int kind)
{
    unsigned short ff = 0xffff;
    nameId = (short)ff;
    s10 = ff;
    vertexRegister = ff;
    vertexShaderHandle = 0;
    pixelShaderHandle = 0;
    vertexRegisterCount = 0;
    pixelRegisterCount = 0;
    flag1C = 0;
    flag = 0;
    s16 = ff;
    pixelRegister = ff;
    usage = kind;
}

// FUNCTION: 0x0050FA80
template <> TemplateShaderParam<float>::TemplateShaderParam(const void *name, int usage) : MaterialParam(usage)
{
    unkAfterValue0 = 0;
    unkAfterValue4 = 0;
    SetName(const_cast<void *>(name));
}

// From
// src/Rendering/0x0050FAF0_Graphics_TemplateShaderParam_GetMemoryFootprint.cpp
// FUNCTION: 0x0050FAF0
template <> void Graphics::TemplateShaderParam<float>::GetMemoryFootprint(int *own, int *children)
{
    int *pOwn = own;
    int *pChildren = children;
    *own = 0;
    *children = 0;
    ((Graphics::MaterialParam *)this)->Graphics::MaterialParam::GetMemoryFootprint((int *)&own, (int *)&children);
    *pOwn += (unsigned int)own + 0x30;
    *pChildren += (unsigned int)children;
}

// FUNCTION: 0x0050FBB0
template <> TemplateShaderParam<float>::~TemplateShaderParam()
{
}

// FUNCTION: 0x0050FBE0
template <>
TemplateShaderParam<Math::Matrix4x4f>::TemplateShaderParam(const void *name, int usage) : MaterialParam(usage)
{
    unkAfterValue0 = 0;
    unkAfterValue4 = 0;
    SetName(const_cast<void *>(name));
}

// FUNCTION: 0x0050FC50
template <> void TemplateShaderParam<Math::Matrix4x4f>::GetMemoryFootprint(int *own, int *children)
{
    int baseSize;
    int baseChildren;
    *own = 0;
    *children = 0;
    MaterialParam::GetMemoryFootprint(&baseSize, &baseChildren);
    *own += baseSize + 0x80;
    *children += baseChildren;
}

// From src/Rendering/0x0050FCA0_Graphics_TemplateShaderParam_GetValueSize.cpp
// FUNCTION: 0x0050FCA0 Graphics::TemplateShaderParam<Math::Matrix4x4f>::GetValueSize
template unsigned int Graphics::TemplateShaderParam<Math::Matrix4x4f>::GetValueSize();

// FUNCTION: 0x0050FCB0
template <> void TemplateShaderParam<Math::Matrix4x4f>::SetValue(const void *data, unsigned int, void *block)
{
    MaterialParameterBlock *parameters = static_cast<MaterialParameterBlock *>(block);
    if (flag1C != 0)
    {
        Math::Matrix4x4f transposed;
        const_cast<Math::Matrix4x4f *>(static_cast<const Math::Matrix4x4f *>(data))->Transpose(&transposed);
        parameters->WriteParameter(this, &transposed, sizeof(transposed));
        return;
    }
    parameters->WriteParameter(this, const_cast<void *>(data), sizeof(Math::Matrix4x4f));
}

// FUNCTION: 0x0050FD00
template <> TemplateShaderParam<Math::Matrix4x4f>::~TemplateShaderParam()
{
}

// FUNCTION: 0x0050FD10
template <>
TemplateShaderParam<Math::Vector4f>::TemplateShaderParam(const void *name, int usage)
    : MaterialParam(usage), value(0.0f, 0.0f, 0.0f, 1.0f)
{
    unkAfterValue0 = 0;
    unkAfterValue4 = 0;
    SetName(const_cast<void *>(name));
}

// From
// src/Rendering/0x0050FD90_Graphics_TemplateShaderParam_GetMemoryFootprint.cpp
// FUNCTION: 0x0050FD90
template <> void Graphics::TemplateShaderParam<Math::Vector4f>::GetMemoryFootprint(int *own, int *children)
{
    int *pOwn = own;
    int *pChildren = children;
    *own = 0;
    *children = 0;
    ((Graphics::MaterialParam *)this)->Graphics::MaterialParam::GetMemoryFootprint((int *)&own, (int *)&children);
    *pOwn += (unsigned int)own + 0x50;
    *pChildren += (unsigned int)children;
}

// FUNCTION: 0x0050FDD0
template <> TemplateShaderParam<Math::Vector4f>::~TemplateShaderParam()
{
}

// FUNCTION: 0x0050FDE0
template <> TemplateShaderParam<Math::Color4f>::TemplateShaderParam(const void *name, int usage) : MaterialParam(usage)
{
    unkAfterValue0 = 0;
    unkAfterValue4 = 0;
    SetName(const_cast<void *>(name));
}

// FUNCTION: 0x0050FE60
template <> void TemplateShaderParam<Math::Color4f>::GetMemoryFootprint(int *own, int *children)
{
    int baseSize;
    int baseChildren;
    *own = 0;
    *children = 0;
    MaterialParam::GetMemoryFootprint(&baseSize, &baseChildren);
    *own += baseSize + sizeof(*this);
    *children += baseChildren;
}

// FUNCTION: 0x0050FEA0
template <> TemplateShaderParam<Math::Color4f>::~TemplateShaderParam()
{
}

// FUNCTION: 0x0050FF50
template <> void TemplateShaderParam<float>::SetValue(const void *data, unsigned int, void *block)
{
    static_cast<MaterialParameterBlock *>(block)->WriteFloatParameter(this, const_cast<void *>(data));
}

// FUNCTION: 0x0050FF70
template <> void TemplateShaderParam<Math::Vector4f>::SetValue(const void *data, unsigned int, void *block)
{
    static_cast<MaterialParameterBlock *>(block)->WriteVector4Parameter(this, data);
}

// From src/Rendering/0x00510020_Graphics_TemplateShaderParam_Apply.cpp
// FUNCTION: 0x00510020 Graphics::TemplateShaderParam<float>::Apply
template bool Graphics::TemplateShaderParam<float>::Apply(void *vs, void *ps, void *unknown, void *driver);

// FUNCTION: 0x005100B0
template <> MaterialParam *TemplateShaderParam<float>::Create(const void *name)
{
    return new TemplateShaderParam<float>(name, 0);
}

// FUNCTION: 0x00510120
template <> MaterialParam *TemplateShaderParam<Math::Vector4f>::Create(const void *name)
{
    return new TemplateShaderParam<Math::Vector4f>(name, 0);
}

// FUNCTION: 0x00510270
template <> MaterialParam *TemplateShaderParam<Math::Color4f>::Create(const void *name)
{
    return new TemplateShaderParam<Math::Color4f>(name, 0);
}

// FUNCTION: 0x005102E0
template <> MaterialParam *TemplateShaderParam<Math::Matrix4x4f>::Create(const void *name)
{
    return new TemplateShaderParam<Math::Matrix4x4f>(name, 0);
}

// the float instance folds with the other +0x30 getters (0x004431A0), the Vector4f one with
// Stub::GetDword_0x50 (0x00875220)
template <class T> void *TemplateShaderParamRef<T>::GetValueReference()
{
    return ref;
}

// the float instance folds with Stub::SetDword_0x30 (0x00747B90), the Vector4f one at 0x00510400
template <class T> void TemplateShaderParamRef<T>::vf2C(T *value)
{
    ref = value;
}

// FUNCTION: 0x005103C0
template <> void TemplateShaderParamRef<float>::GetMemoryFootprint(int *own, int *children)
{
    int baseSize;
    int baseChildren;
    *own = 0;
    *children = 0;
    MaterialParam::GetMemoryFootprint(&baseSize, &baseChildren);
    *own += baseSize + 0x34;
    *children += baseChildren;
}

// FUNCTION: 0x00510410
template <> void TemplateShaderParamRef<Math::Vector4f>::GetMemoryFootprint(int *own, int *children)
{
    int baseSize;
    int baseChildren;
    *own = 0;
    *children = 0;
    MaterialParam::GetMemoryFootprint(&baseSize, &baseChildren);
    *own += baseSize + 0x60;
    *children += baseChildren;
}

// FUNCTION: 0x005104B0
template <> void *TemplateShaderParamRef<float>::Create(const void *name)
{
    return new TemplateShaderParamRef<float>(name);
}

// FUNCTION: 0x00510530
template <> void *TemplateShaderParamRef<Math::Vector4f>::Create(const void *name)
{
    return new TemplateShaderParamRef<Math::Vector4f>(name);
}

// FUNCTION: 0x005105B0
unsigned short MaterialTextureParam::GetSamplerIndex()
{
    return samplerIndex;
}

// FUNCTION: 0x005105C0
void MaterialTextureParam::SetSamplerIndex(unsigned short index)
{
    samplerIndex = index;
}

// FUNCTION: 0x005105D0
MaterialTextureParam::MaterialTextureParam(unsigned short stage, const ECBase::ECString &name,
                                           const ECBase::PoolCharString &samplerName, int usage)
    : MaterialParam(usage), samplerIndex(stage), samplerName(samplerName)
{
    SetName(const_cast<ECBase::ECString *>(&name));
}

// FUNCTION: 0x00510660
MaterialTextureParam *MaterialTextureParam::Create(const ECBase::ECString *name,
                                                   const ECBase::PoolCharString *samplerName, unsigned short stage)
{
    return new MaterialTextureParam(stage, *name, *samplerName, 0);
}

// From src/Rendering/0x00510760_Graphics_MaterialTextureParamRef_Create.cpp
// FUNCTION: 0x00510760
void *Graphics::MaterialTextureParamRef::Create(void *name, void *samplerName, unsigned short stage)
{
    return new MaterialTextureParamRef(stage, name, samplerName);
}

// From src/Rendering/0x005107F0_Graphics_MaterialParam_GetSamplerName.cpp
// FUNCTION: 0x005107F0
ECBase::PoolCharString Graphics::MaterialParam::GetSamplerName() const
{
    return ECBase::PoolCharString("");
}

} // namespace Graphics

// FUNCTION: 0x005106E0
ECBase::PoolCharString Graphics::MaterialTextureParam::GetSamplerName() const
{
    return samplerName;
}

// FUNCTION: 0x0050FA70
unsigned short Graphics::MaterialParam::GetSamplerIndex()
{
    return 0xFFFF;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int Graphics::MaterialTextureParam::GetType()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void * Graphics::MaterialParam::GetValueAddress()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void * Graphics::MaterialParam::GetValueReference()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
unsigned int Graphics::MaterialParam::GetValueSize()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::MaterialParam::SetSamplerIndex(unsigned short)
{}

// folded in the exe with Stub::GetDword_0x48 (0x0081F0F0)
void *Graphics::MaterialTextureParamRef::GetValueReference()
{
    return valueReference;
}
