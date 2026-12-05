// The original translation unit of the object 0x0050F670..0x00510820 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The material art parameters' source file, 0x0050F070..0x0050F670:
// MaterialArtParameter and its Texture, Float, Vector4f and Matrix4x4f
// subclasses, compiled as one unit (their functions are interleaved by kind in
// the exe, and the subclass constructors keep `this` in edx across the call to
// MaterialArtParameter's constructor 0x0050F250, whose body is visible to
// them). WideStringStream::ResetWideStringStream 0x0050F440 sits in this range
// too: an out-of-line copy of the header's member, emitted beside its first
// caller (set aside for the link).
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "Graphics/MaterialArtFloat.h"
#include "Graphics/MaterialArtVector4f.h"
#include "Graphics/MaterialArtMatrix4x4f.h"
#include "Graphics/MaterialParameterNames.h"
#include "ECBase/ECString.h"
#include "WideStringStream.h"
// 0x004C09D0 (the library's String::WideToFloat): the text's float value.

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
#include <string.h>
#include <string>
#include <vector>
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialEffectPass.h"
#include "Graphics/MaterialLogicBlock.h"
#include <stddef.h>
#include "Graphics/MaterialParamVector4Array.h"
#include "Graphics/MaterialParamVector4ArrayRef.h"
#include "BINK.h"
#include "BinkVideo.h"
#include "Multithreading/ScopedLock.h"
#include "ECFileAccess/Aliases.h"
#include "Renderer/MoviePlayerInternal.h"
#include <windows.h>

namespace Graphics
{
template <class T> unsigned int TemplateShaderParam<T>::GetValueSize()
{
    return sizeof(T);
}

template <class T> bool TemplateShaderParam<T>::Apply(void *vs, void *ps, void *unknown, void *driver)
{
    return true;
}

} // namespace Graphics

namespace
{
__forceinline void CopyRange(const Graphics::MaterialParameterBlock *block, const unsigned short &offset,
                             const unsigned short &count, const void *data, unsigned int bytes)
{
    memcpy(reinterpret_cast<void *>((offset << 4) + block->parameterOffset +
                                    reinterpret_cast<unsigned int>(Graphics::MaterialPass::s_parameterPoolBlock)),
           data, bytes < static_cast<unsigned int>(count << 4) ? bytes : static_cast<unsigned int>(count << 4));
}

} // namespace

namespace std
{
template __declspec(noinline) basic_string<wchar_t>::basic_string();

template <> basic_string<wchar_t>::~basic_string();

} // namespace std

template <>
__declspec(noinline) void std::vector<Graphics::MaterialPass *>::push_back(Graphics::MaterialPass *const &value)
{
    if (_Mylast != _Myend)
        *_Mylast++ = value;
    else
        _Insert_n(end(), 1, value);
}

extern int g_graphicsDetailLevel;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace
{
typedef Graphics::MaterialLogicBlock StdLayoutClass0;

typedef char StdOffset0_children[offsetof(StdLayoutClass0, children) == 0x4 ? 1 : -1];

typedef char StdOffset0_technique14[offsetof(StdLayoutClass0, technique14) == 0x14 ? 1 : -1];

typedef char StdOffset0_flag18[offsetof(StdLayoutClass0, flag18) == 0x18 ? 1 : -1];

typedef char StdOffset0_unk1C[offsetof(StdLayoutClass0, unk1C) == 0x1C ? 1 : -1];

} // namespace

namespace Graphics
{
MaterialParam::~MaterialParam()
{
}

} // namespace Graphics

namespace BinkVideo
{
void ReleaseDrawResources(Graphics::GraphicsDriver *driver);

}

extern "C" __declspec(dllimport) BINK *__stdcall BinkOpen(const char *name, unsigned flags);

extern "C" __declspec(dllimport) void __stdcall BinkClose(BINK *bink);

extern "C" __declspec(dllimport) void *__stdcall BinkOpenDirectSound(unsigned int param);

extern "C" __declspec(dllimport) int __stdcall BinkSetSoundSystem(void *open, void *param);

extern "C" __declspec(dllimport) void __stdcall BinkSetVolume(BINK *bink, int track, int volume);

extern "C" __declspec(dllimport) void __stdcall BinkGetFrameBuffersInfo(BINK *bink, BINKFRAMEBUFFERS *info);

extern "C" __declspec(dllimport) void __stdcall BinkRegisterFrameBuffers(BINK *bink, BINKFRAMEBUFFERS *buffers);

extern "C" __declspec(dllimport) void __stdcall BinkGetSummary(BINK *bink, void *summary);

extern "C" __declspec(dllimport) unsigned __stdcall BinkGetKeyFrame(BINK *bink, unsigned frame, int flags);

extern "C" __declspec(dllimport) int __stdcall BinkGoto(BINK *bink, unsigned frame, int flags);

extern "C" __declspec(dllimport) void __stdcall BinkPause(BINK *bink, int pause);

extern "C" __declspec(dllimport) int __stdcall BinkWait(BINK *bink);

extern "C" __declspec(dllimport) void __stdcall BinkDoFrame(BINK *bink);

extern "C" __declspec(dllimport) int __stdcall BinkShouldSkip(BINK *bink);

extern "C" __declspec(dllimport) void __stdcall BinkNextFrame(BINK *bink);

// FUNCTION: 0x0050F670
void Graphics::MaterialArtMatrix4x4f::SetDefault(void *text)
{
    WideStringStream ss;
    if (!static_cast<ECBase::ECString *>(text)->empty())
    {
        ss.ResetWideStringStream(*static_cast<ECBase::ECString *>(text));
        ss.stream >> matrix[0];
        ss.stream >> matrix[1];
        ss.stream >> matrix[2];
        ss.stream >> matrix[3];
        ss.stream >> matrix[4];
        ss.stream >> matrix[5];
        ss.stream >> matrix[6];
        ss.stream >> matrix[7];
        ss.stream >> matrix[8];
        ss.stream >> matrix[9];
        ss.stream >> matrix[10];
        ss.stream >> matrix[11];
        ss.stream >> matrix[12];
        ss.stream >> matrix[13];
        ss.stream >> matrix[14];
        ss.stream >> matrix[15];
        this->flag4 = true;
    }
}

namespace Graphics
{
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

} // namespace Graphics

// From src/Rendering/0x0050F910_Graphics_MaterialParamRef_Apply.cpp
// FUNCTION: 0x0050F910
bool Graphics::MaterialParamRef::Apply(void *vs, void *ps, void *unknown, void *driver)
{
    if (this->data != 0)
    {
        switch (this->usage)
        {
        default:
            if (this->vertexShaderHandle != 0)
            {
                ((Graphics::GraphicsDriver *)driver)
                    ->SetShaderParameterData(vs, this->vertexShaderHandle, const_cast<void *>(this->data), this->size);
            }
            if (this->pixelShaderHandle != 0)
            {
                ((Graphics::GraphicsDriver *)driver)
                    ->SetShaderParameterData(ps, this->pixelShaderHandle, const_cast<void *>(this->data), this->size);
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
                unsigned n = this->size >> 4;
                unsigned m = this->vertexRegisterCount;
                n = n < m ? n : m;
                ((Graphics::GraphicsDriver *)driver)
                    ->SetVertexShaderConstantsFloat(this->vertexRegister, const_cast<void *>(this->data), n);
            }
            if (this->pixelShaderHandle != 0)
            {
                unsigned n = this->size >> 4;
                unsigned m = this->pixelRegisterCount;
                n = n < m ? n : m;
                ((Graphics::GraphicsDriver *)driver)
                    ->SetPixelShaderConstantsFloat(this->pixelRegister, const_cast<void *>(this->data), n);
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

} // namespace Graphics

// FUNCTION: 0x0050FB30
void Graphics::MaterialParameterBlock::WriteParameter(void *param, void *src, unsigned int bytes)
{
    const MaterialParam *parameter = static_cast<const MaterialParam *>(param);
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
// FUNCTION: 0x0050FBB0
template <> TemplateShaderParam<float>::~TemplateShaderParam()
{
}

} // namespace Graphics

// From
// src/Rendering/0x0050FBC0_Graphics_MaterialParameterBlock_WriteFloatParameter.cpp
// FUNCTION: 0x0050FBC0
void Graphics::MaterialParameterBlock::WriteFloatParameter(void *param, void *src)
{
    WriteParameter(param, src, 4);
}

namespace Graphics
{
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

} // namespace Graphics

// FUNCTION: 0x0050FC90
ECBase::ECDynArray<Graphics::MaterialPass *> *Graphics::MaterialTechnique::GetPasses()
{
    return &passes;
}

namespace Graphics
{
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

} // namespace Graphics

// From
// src/Rendering/0x0050FEB0_Graphics_MaterialParameterBlock_WriteVector4Parameter.cpp
// FUNCTION: 0x0050FEB0
void Graphics::MaterialParameterBlock::WriteVector4Parameter(void *param, const void *data)
{
    WriteParameter(param, (void *)data, 0x10);
}

namespace Graphics
{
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

// folded in the exe with Graphics::TemplateShaderParam<Math::Vector4f>::SetValue (0x0050FF70)
template <> void TemplateShaderParam<Math::Color4f>::SetValue(const void *data, unsigned int, void *block)
{
    static_cast<MaterialParameterBlock *>(block)->WriteVector4Parameter(this, data);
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

// folded in the exe with 0x00A11390
template <> void *TemplateShaderParam<float>::GetValueAddress()
{
    return &value;
}

// folded in the exe with 0x00A11390
template <> void *TemplateShaderParam<Math::Color4f>::GetValueAddress()
{
    return &value;
}

} // namespace Graphics

// From src/Rendering/0x0050FF90_Graphics_MaterialParamRef_MaterialParamRef.cpp
// FUNCTION: 0x0050FF90
Graphics::MaterialParamRef::MaterialParamRef(const void *name) : Graphics::MaterialParam(0)
{
    this->size = 0;
    this->data = 0;
    SetName((void *)name);
}

// From src/Rendering/0x00510000_Graphics_MaterialParamRef_SetValue.cpp
// FUNCTION: 0x00510000
void Graphics::MaterialParamRef::SetValue(const void *data, unsigned size, void *block)
{
    this->data = data;
    this->size = size;
}

namespace Graphics
{
// From src/Rendering/0x00510020_Graphics_TemplateShaderParam_Apply.cpp
// FUNCTION: 0x00510020 Graphics::TemplateShaderParam<float>::Apply
template bool Graphics::TemplateShaderParam<float>::Apply(void *vs, void *ps, void *unknown, void *driver);

} // namespace Graphics

// From
// src/Rendering/0x00510030_Graphics_MaterialParamVector4Array_MaterialParamVector4Array.cpp
// FUNCTION: 0x00510030
Graphics::MaterialParamVector4Array::MaterialParamVector4Array(const void *name) : MaterialParam(0)
{
    SetName((void *)name);
}

// From
// src/Rendering/0x00510090_Graphics_MaterialParamVector4ArrayRef_SetValue.cpp
// FUNCTION: 0x00510090
void Graphics::MaterialParamVector4ArrayRef::SetValue(const void *data, unsigned int size, void *block)
{
    ((Graphics::MaterialParameterBlock *)block)->WriteParameter(this, (void *)data, size);
}

namespace Graphics
{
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

} // namespace Graphics

// From
// src/Rendering/0x00510190_Graphics_MaterialParamVector4ArrayRef_Create.cpp
// FUNCTION: 0x00510190
void *Graphics::MaterialParamVector4ArrayRef::Create(const void *name)
{
    return new MaterialParamVector4ArrayRef(name);
}

int Graphics::MaterialParamVector4ArrayRef::GetType()
{
    return 3;
}

// From src/Rendering/0x00510200_Graphics_MaterialParamVector4Array_Create.cpp
// FUNCTION: 0x00510200
void *Graphics::MaterialParamVector4Array::Create(const void *name)
{
    return new MaterialParamVector4Array(name);
}

int Graphics::MaterialParamVector4Array::GetType()
{
    return 3;
}

// folded in the exe with Graphics::TemplateShaderParam<float>::Apply (0x00510020)
bool Graphics::MaterialParamVector4Array::Apply(void *, void *, void *, void *)
{
    return true;
}

// folded in the exe with Graphics::MaterialParamVector4ArrayRef::SetValue (0x00510090)
void Graphics::MaterialParamVector4Array::SetValue(const void *data, unsigned int size, void *block)
{
    ((Graphics::MaterialParameterBlock *)block)->WriteParameter(this, (void *)data, size);
}

namespace Graphics
{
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

// the exe folds this trivial body with bytes b001c21000cc (0x00510020)
bool Graphics::MaterialParamVector4ArrayRef::Apply(void *, void *, void *, void *)
{
    return 1;
}

} // namespace Graphics

// From src/Rendering/0x00510350_Graphics_MaterialParamRef_Create.cpp
// FUNCTION: 0x00510350
void *Graphics::MaterialParamRef::Create(const void *name)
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

} // namespace Graphics

// FUNCTION: 0x00510400
void Renderer::MoviePlayerInternal::SetVolume(int volume)
{
    this->volume = volume;
}

namespace Graphics
{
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

} // namespace Graphics

typedef StringMap<unsigned int, ECBase::ECString>::Map PreloadedMap;

// ClearPreloaded's hash_map::clear keeps the list's clear and the bucket
// vector's assign inline (erase and _Insert_n stay out of line).
template <> __forceinline void std::list<PreloadedMap::value_type>::clear()
{
    _Nodeptr _Pnext;
    _Nodeptr _Pnode = _Nextnode(_Myhead);
    _Nextnode(_Myhead) = _Myhead;
    _Prevnode(_Myhead) = _Myhead;
    _Mysize = 0;
    for (; _Pnode != _Myhead; _Pnode = _Pnext)
    {
        _Pnext = _Nextnode(_Pnode);
        this->_Alnod.destroy(_Pnode);
        this->_Alnod.deallocate(_Pnode, 1);
    }
}

template <>
__forceinline void std::vector<PreloadedMap::_Myvec_value_type>::_Assign_n(size_type _Count,
                                                                           const PreloadedMap::_Myvec_value_type &_Val)
{
    PreloadedMap::_Myvec_value_type _Tmp = _Val;
    erase(begin(), end());
    insert(begin(), _Count, _Tmp);
}

template <>
__forceinline void std::vector<PreloadedMap::_Myvec_value_type>::assign(size_type _Count,
                                                                        const PreloadedMap::_Myvec_value_type &_Val)
{
    _Assign_n(_Count, _Val);
}

template <> __forceinline void PreloadedMap::_Mybase::clear()
{
    _List.clear();
    _Vec.assign(min_buckets + 1, end());
    _Mask = 1;
    _Maxidx = 1;
}

namespace ECBase
{
inline size_t hash_value(const ECString &value)
{
    return stdext::hash_value(value.textref());
}

} // namespace ECBase

namespace Graphics
{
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
