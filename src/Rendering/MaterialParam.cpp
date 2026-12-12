// The original translation unit of the object 0x0050F7E0..0x00510820 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialParameterNames.h"
#include "ECBase/ECString.h"
#include "Graphics/MaterialParam.h"
#include "Graphics/MaterialTextureParam.h"
#include "Graphics/MaterialTextureParamRef.h"
#include "Graphics/TemplateShaderParam.h"
#include "Graphics/TemplateShaderParamRef.h"
#include "Graphics/MaterialParameterBlock.h"
#include "Graphics/Texture.h"
#include "Math/Matrix4x4f.h"
#include "Math/Vector4f.h"
#include "Multithreading/SynchSafePointer.h"
#include "Graphics/MaterialParamRef.h"
#include "Graphics/MaterialPass.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DPixelShader.h"
#include "D3DDriver/D3DVertexShader.h"
#include <string.h>
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialParamVector4Array.h"
#include "Graphics/MaterialParamVector4ArrayRef.h"
#include "Renderer/MoviePlayerInternal.h"

namespace Graphics
{
template <class T> unsigned int TemplateShaderParam<T>::GetValueSize()
{
    return sizeof(T);
}

template <class T>
bool TemplateShaderParam<T>::Apply(VertexShader *vs, PixelShader *ps, MaterialParameterBlock *block,
                                   GraphicsDriver *driver)
{
    return true;
}

} // namespace Graphics

namespace
{
inline void CopyRange(const Graphics::MaterialParameterBlock *block, const unsigned short &offset,
                      const unsigned short &count, const void *data, unsigned int bytes)
{
    const unsigned int capacity = count * sizeof(Math::Vector4f);
    memcpy(Graphics::MaterialPass::s_parameterPoolBlock + block->parameterOffset + offset * sizeof(Math::Vector4f),
           data, bytes < capacity ? bytes : capacity);
}

} // namespace

namespace Graphics
{
MaterialParam::~MaterialParam()
{
}

// FUNCTION: 0x0050F7E0
bool MaterialTextureParam::Apply(VertexShader *vs, PixelShader *ps, MaterialParameterBlock *block,
                                 GraphicsDriver *driver)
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
void Graphics::MaterialParam::SetName(const ECBase::ECString *name)
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    nameId = names->GetOrAddId(name);
}

// From src/Rendering/0x0050F830_Graphics_MaterialParam_GetName.cpp
// FUNCTION: 0x0050F830
ECBase::ECString *Graphics::MaterialParam::GetName()
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    return names->GetName(nameId);
}

// From src/Rendering/0x0050F850_Graphics_MaterialParam_GetMemoryFootprint.cpp
// FUNCTION: 0x0050F850
void Graphics::MaterialParam::GetMemoryFootprint(int *own, int *children)
{
    *own = 0;
    *children = 0;
    *own += sizeof(*this);
}

// FUNCTION: 0x0050F870
void MaterialTextureParam::GetMemoryFootprint(int *own, int *children)
{
    int baseOwn;
    int baseChildren;
    *own = 0;
    *children = 0;
    MaterialParam::GetMemoryFootprint(&baseOwn, &baseChildren);
    *own += baseOwn + sizeof(*this);
    *children += baseChildren;
}

// From
// src/Rendering/0x0050F8B0_Graphics_MaterialTextureParamRef_GetMemoryFootprint.cpp
// FUNCTION: 0x0050F8B0
void Graphics::MaterialTextureParamRef::GetMemoryFootprint(int *own, int *children)
{
    int baseSize;
    int baseChildren;
    *own = 0;
    *children = 0;
    MaterialParam::GetMemoryFootprint(&baseSize, &baseChildren);
    *own += baseSize + sizeof(*this);
    *children += baseChildren;
}

// FUNCTION: 0x0050F8F0
void MaterialTextureParam::SetValue(const void *data, unsigned int bytes, MaterialParameterBlock *pass)
{
    typedef Multithreading::SynchSafePointer<Texture> TexturePointer;
    texture = static_cast<const TexturePointer *>(data)->Get();
}

} // namespace Graphics

// From src/Rendering/0x0050F910_Graphics_MaterialParamRef_Apply.cpp
// FUNCTION: 0x0050F910
bool Graphics::MaterialParamRef::Apply(VertexShader *vs, PixelShader *ps, MaterialParameterBlock *block,
                                       GraphicsDriver *driver)
{
    if (this->data != 0)
    {
        switch (this->usage)
        {
        default:
            if (this->vertexShaderHandle != 0)
            {
                driver->SetShaderParameterData(vs, this->vertexShaderHandle, const_cast<void *>(this->data),
                                               this->size);
            }
            if (this->pixelShaderHandle != 0)
            {
                driver->SetShaderParameterData(ps, this->pixelShaderHandle, const_cast<void *>(this->data), this->size);
            }
            break;
        case 0x12:
        case 0x19:
        case 0x2c:
        case 0x2d:
        case 0x2e:
        case 0x2f:
            if (this->vertexShaderHandle != 0)
            {
                unsigned n = this->size / sizeof(Math::Vector4f);
                unsigned m = this->vertexRegisterCount;
                n = n < m ? n : m;
                driver->SetVertexShaderConstantsFloat(this->vertexRegister, static_cast<const float *>(this->data), n);
            }
            if (this->pixelShaderHandle != 0)
            {
                unsigned n = this->size / sizeof(Math::Vector4f);
                unsigned m = this->pixelRegisterCount;
                n = n < m ? n : m;
                driver->SetPixelShaderConstantsFloat(this->pixelRegister, static_cast<const float *>(this->data), n);
            }
            break;
        }
        return true;
    }
    return false;
}

namespace Graphics
{
// From src/Rendering/0x0050FA20_Graphics_MaterialParam_MaterialParam.cpp
// FUNCTION: 0x0050FA20
Graphics::MaterialParam::MaterialParam(int kind)
{
    const unsigned short invalidRegister = 0xffff;
    nameId = ~0u;
    s10 = invalidRegister;
    vertexRegister = invalidRegister;
    vertexShaderHandle = 0;
    pixelShaderHandle = 0;
    vertexRegisterCount = 0;
    pixelRegisterCount = 0;
    flag1C = 0;
    flag = 0;
    s16 = invalidRegister;
    pixelRegister = invalidRegister;
    usage = kind;
}

} // namespace Graphics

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
void *Graphics::MaterialParam::GetValueAddress()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void *Graphics::MaterialParam::GetValueReference()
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
{
}

// folded in the exe with Stub::GetDword_0x48 (0x0081F0F0)
void *Graphics::MaterialTextureParamRef::GetValueReference()
{
    return valueReference;
}

namespace Graphics
{
// FUNCTION: 0x0050FA80 Graphics::TemplateShaderParam<float>::TemplateShaderParam
template <class T>
TemplateShaderParam<T>::TemplateShaderParam(const ECBase::ECString *name, int usage) : MaterialParam(usage)
{
    unkAfterValue0 = 0;
    unkAfterValue4 = 0;
    SetName(name);
}

// FUNCTION: 0x0050FAF0 Graphics::TemplateShaderParam<float>::GetMemoryFootprint
template <class T> void TemplateShaderParam<T>::GetMemoryFootprint(int *own, int *children)
{
    int baseSize;
    int baseChildren;
    *own = 0;
    *children = 0;
    MaterialParam::GetMemoryFootprint(&baseSize, &baseChildren);
    *own += baseSize + sizeof(*this);
    *children += baseChildren;
}

} // namespace Graphics

// FUNCTION: 0x0050FB30
void Graphics::MaterialParameterBlock::WriteParameter(MaterialParam *parameter, const void *src, unsigned int bytes)
{
    if (parameter->vertexShaderHandle != 0)
    {
        CopyRange(this, parameter->s10, parameter->vertexRegisterCount, src, bytes);
    }
    if (parameter->pixelShaderHandle != 0)
    {
        CopyRange(this, parameter->s16, parameter->pixelRegisterCount, src, bytes);
    }
}

namespace Graphics
{
// FUNCTION: 0x0050FBB0 Graphics::TemplateShaderParam<float>::~TemplateShaderParam
template <class T> TemplateShaderParam<T>::~TemplateShaderParam()
{
}

} // namespace Graphics

// From
// src/Rendering/0x0050FBC0_Graphics_MaterialParameterBlock_WriteFloatParameter.cpp
// FUNCTION: 0x0050FBC0
void Graphics::MaterialParameterBlock::WriteFloatParameter(MaterialParam *param, const void *src)
{
    WriteParameter(param, src, sizeof(float));
}

// FUNCTION: 0x0050FBE0 Graphics::TemplateShaderParam<Math::Matrix4x4f>::TemplateShaderParam
// FUNCTION: 0x0050FC50 Graphics::TemplateShaderParam<Math::Matrix4x4f>::GetMemoryFootprint

// FUNCTION: 0x0050FC90
ECBase::ECDynArray<Graphics::MaterialPass *> *Graphics::MaterialTechnique::GetPasses()
{
    return &passes;
}

namespace Graphics
{
// FUNCTION: 0x0050FCA0 Graphics::TemplateShaderParam<Math::Matrix4x4f>::GetValueSize

// FUNCTION: 0x0050FCB0
template <>
void TemplateShaderParam<Math::Matrix4x4f>::SetValue(const void *data, unsigned int, MaterialParameterBlock *block)
{
    if (flag1C != 0)
    {
        Math::Matrix4x4f transposed;
        const_cast<Math::Matrix4x4f *>(static_cast<const Math::Matrix4x4f *>(data))->Transpose(&transposed);
        block->WriteParameter(this, &transposed, sizeof(transposed));
        return;
    }
    block->WriteParameter(this, data, sizeof(Math::Matrix4x4f));
}

// FUNCTION: 0x0050FD00 Graphics::TemplateShaderParam<Math::Matrix4x4f>::~TemplateShaderParam

// FUNCTION: 0x0050FD10
template <>
TemplateShaderParam<Math::Vector4f>::TemplateShaderParam(const ECBase::ECString *name, int usage)
    : MaterialParam(usage), value(0.0f, 0.0f, 0.0f, 1.0f)
{
    unkAfterValue0 = 0;
    unkAfterValue4 = 0;
    SetName(name);
}

// FUNCTION: 0x0050FD90 Graphics::TemplateShaderParam<Math::Vector4f>::GetMemoryFootprint
// FUNCTION: 0x0050FDD0 Graphics::TemplateShaderParam<Math::Vector4f>::~TemplateShaderParam
// FUNCTION: 0x0050FDE0 Graphics::TemplateShaderParam<Math::Color4f>::TemplateShaderParam
// FUNCTION: 0x0050FE60 Graphics::TemplateShaderParam<Math::Color4f>::GetMemoryFootprint
// FUNCTION: 0x0050FEA0 Graphics::TemplateShaderParam<Math::Color4f>::~TemplateShaderParam

} // namespace Graphics

// From
// src/Rendering/0x0050FEB0_Graphics_MaterialParameterBlock_WriteVector4Parameter.cpp
// FUNCTION: 0x0050FEB0
void Graphics::MaterialParameterBlock::WriteVector4Parameter(MaterialParam *param, const void *data)
{
    WriteParameter(param, data, sizeof(Math::Vector4f));
}

namespace Graphics
{
// FUNCTION: 0x0050FF50
template <> void TemplateShaderParam<float>::SetValue(const void *data, unsigned int, MaterialParameterBlock *block)
{
    block->WriteFloatParameter(this, data);
}

// FUNCTION: 0x0050FF70
template <>
void TemplateShaderParam<Math::Vector4f>::SetValue(const void *data, unsigned int, MaterialParameterBlock *block)
{
    block->WriteVector4Parameter(this, data);
}

// folded in the exe with Graphics::TemplateShaderParam<Math::Vector4f>::SetValue (0x0050FF70)
template <>
void TemplateShaderParam<Math::Color4f>::SetValue(const void *data, unsigned int, MaterialParameterBlock *block)
{
    block->WriteVector4Parameter(this, data);
}

// folded in the exe with Stub::ReturnTwo (0x004CCAE0)
template <> int TemplateShaderParam<Math::Vector4f>::GetType()
{
    return 2;
}

// folded in the exe with Stub::ReturnFour (0x00A11120)
template <> int TemplateShaderParam<Math::Color4f>::GetType()
{
    return 4;
}

// folded in the exe with Stub::ReturnFive (0x0046E640)
template <> int TemplateShaderParam<Math::Matrix4x4f>::GetType()
{
    return 5;
}

} // namespace Graphics

// From src/Rendering/0x0050FF90_Graphics_MaterialParamRef_MaterialParamRef.cpp
// FUNCTION: 0x0050FF90
Graphics::MaterialParamRef::MaterialParamRef(const ECBase::ECString *name) : Graphics::MaterialParam(0)
{
    this->size = 0;
    this->data = 0;
    SetName(name);
}

// From src/Rendering/0x00510000_Graphics_MaterialParamRef_SetValue.cpp
// FUNCTION: 0x00510000
void Graphics::MaterialParamRef::SetValue(const void *data, unsigned size, MaterialParameterBlock *block)
{
    this->data = data;
    this->size = size;
}

// FUNCTION: 0x00510020 Graphics::TemplateShaderParam<float>::Apply

// From
// src/Rendering/0x00510030_Graphics_MaterialParamVector4Array_MaterialParamVector4Array.cpp
// FUNCTION: 0x00510030
Graphics::MaterialParamVector4Array::MaterialParamVector4Array(const ECBase::ECString *name) : MaterialParam(0)
{
    SetName(name);
}

// From
// src/Rendering/0x00510090_Graphics_MaterialParamVector4ArrayRef_SetValue.cpp
// FUNCTION: 0x00510090
void Graphics::MaterialParamVector4ArrayRef::SetValue(const void *data, unsigned int size,
                                                      MaterialParameterBlock *block)
{
    block->WriteParameter(this, data, size);
}

namespace Graphics
{
// FUNCTION: 0x005100B0 Graphics::TemplateShaderParam<float>::Create
template <class T> MaterialParam *TemplateShaderParam<T>::Create(const ECBase::ECString *name)
{
    return new TemplateShaderParam<T>(name, 0);
}

template MaterialParam *TemplateShaderParam<float>::Create(const ECBase::ECString *);

// FUNCTION: 0x00510120 Graphics::TemplateShaderParam<Math::Vector4f>::Create
template MaterialParam *TemplateShaderParam<Math::Vector4f>::Create(const ECBase::ECString *);

} // namespace Graphics

// From
// src/Rendering/0x00510190_Graphics_MaterialParamVector4ArrayRef_Create.cpp
// FUNCTION: 0x00510190
Graphics::MaterialParamVector4ArrayRef *Graphics::MaterialParamVector4ArrayRef::Create(const ECBase::ECString *name)
{
    return new MaterialParamVector4ArrayRef(name);
}

int Graphics::MaterialParamVector4ArrayRef::GetType()
{
    return 3;
}

// From src/Rendering/0x00510200_Graphics_MaterialParamVector4Array_Create.cpp
// FUNCTION: 0x00510200
Graphics::MaterialParamVector4Array *Graphics::MaterialParamVector4Array::Create(const ECBase::ECString *name)
{
    return new MaterialParamVector4Array(name);
}

int Graphics::MaterialParamVector4Array::GetType()
{
    return 3;
}

// folded in the exe with Graphics::TemplateShaderParam<float>::Apply (0x00510020)
bool Graphics::MaterialParamVector4Array::Apply(VertexShader *, PixelShader *, MaterialParameterBlock *block,
                                                GraphicsDriver *)
{
    return true;
}

// folded in the exe with Graphics::MaterialParamVector4ArrayRef::SetValue (0x00510090)
void Graphics::MaterialParamVector4Array::SetValue(const void *data, unsigned int size, MaterialParameterBlock *block)
{
    block->WriteParameter(this, data, size);
}

namespace Graphics
{
// FUNCTION: 0x00510270 Graphics::TemplateShaderParam<Math::Color4f>::Create
template MaterialParam *TemplateShaderParam<Math::Color4f>::Create(const ECBase::ECString *);

// FUNCTION: 0x005102E0 Graphics::TemplateShaderParam<Math::Matrix4x4f>::Create
template MaterialParam *TemplateShaderParam<Math::Matrix4x4f>::Create(const ECBase::ECString *);

// the exe folds this trivial body with bytes b001c21000cc (0x00510020)
bool Graphics::MaterialParamVector4ArrayRef::Apply(VertexShader *, PixelShader *, MaterialParameterBlock *block,
                                                   GraphicsDriver *)
{
    return 1;
}

} // namespace Graphics

// From src/Rendering/0x00510350_Graphics_MaterialParamRef_Create.cpp
// FUNCTION: 0x00510350
Graphics::MaterialParamRef *Graphics::MaterialParamRef::Create(const ECBase::ECString *name)
{
    return new Graphics::MaterialParamRef(name);
}

namespace Graphics
{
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

// FUNCTION: 0x005103C0 Graphics::TemplateShaderParamRef<float>::GetMemoryFootprint
template <class T> void TemplateShaderParamRef<T>::GetMemoryFootprint(int *own, int *children)
{
    int baseSize;
    int baseChildren;
    *own = 0;
    *children = 0;
    MaterialParam::GetMemoryFootprint(&baseSize, &baseChildren);
    *own += baseSize + sizeof(*this);
    *children += baseChildren;
}

// FUNCTION: 0x00510400 Graphics::TemplateShaderParamRef<Math::Vector4f>::vf2C
// FUNCTION: 0x00510410 Graphics::TemplateShaderParamRef<Math::Vector4f>::GetMemoryFootprint
// FUNCTION: 0x005104B0 Graphics::TemplateShaderParamRef<float>::Create
template <class T> TemplateShaderParamRef<T> *TemplateShaderParamRef<T>::Create(const ECBase::ECString *name)
{
    return new TemplateShaderParamRef<T>(name);
}

template TemplateShaderParamRef<float> *TemplateShaderParamRef<float>::Create(const ECBase::ECString *);

// FUNCTION: 0x00510530 Graphics::TemplateShaderParamRef<Math::Vector4f>::Create
template TemplateShaderParamRef<Math::Vector4f> *TemplateShaderParamRef<Math::Vector4f>::Create(
    const ECBase::ECString *);

// FUNCTION: 0x005105B0
inline unsigned short MaterialTextureParam::GetSamplerIndex()
{
    return samplerIndex;
}

// FUNCTION: 0x005105C0
inline void MaterialTextureParam::SetSamplerIndex(unsigned short index)
{
    samplerIndex = index;
}

// FUNCTION: 0x005105D0
MaterialTextureParam::MaterialTextureParam(unsigned short stage, const ECBase::ECString &name,
                                           const ECBase::PoolCharString &samplerName, int usage)
    : MaterialParam(usage), samplerIndex(stage), samplerName(samplerName)
{
    SetName(&name);
}

// FUNCTION: 0x00510660
MaterialTextureParam *MaterialTextureParam::Create(const ECBase::ECString *name,
                                                   const ECBase::PoolCharString *samplerName, unsigned short stage)
{
    return new MaterialTextureParam(stage, *name, *samplerName, 0);
}

} // namespace Graphics

// FUNCTION: 0x005106E0
ECBase::PoolCharString Graphics::MaterialTextureParam::GetSamplerName() const
{
    return samplerName;
}

namespace Graphics
{
// From src/Rendering/0x00510760_Graphics_MaterialTextureParamRef_Create.cpp
// FUNCTION: 0x00510760
Graphics::MaterialTextureParamRef *Graphics::MaterialTextureParamRef::Create(const ECBase::ECString *name,
                                                                             const ECBase::PoolCharString *samplerName,
                                                                             unsigned short stage)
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

// folded in the exe with Graphics::TemplateShaderParamRef<Math::Vector4f>::vf2C (0x00510400)
void Renderer::MoviePlayerInternal::SetVolume(int volume)
{
    this->volume = volume;
}
