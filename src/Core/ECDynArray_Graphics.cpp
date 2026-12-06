// The original translation unit of the object 0x004FD470..0x004FE900 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Bucket B ECDynArray instantiations for Graphics/Renderer/Models/Animation (0x004F3720..0x00587ED0).

#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArrayOps.h"
#include "Animation/BlendNode.h"
#include "Animation/ClipContribution.h"
#include "Animation/ModelAnimation.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialShader.h"
#include "Graphics/MaterialState.h"
#include "Graphics/MaterialTextureDeclaration.h"
#include "GraphicsStructures/AgeMapKey.h"
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/ExportValue.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/ModelExport.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "Math/Point4f.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Multithreading/SynchSafePointer.h"
#include "ScriptVariableTable.h"
#include "VfxManager.h"

namespace Graphics
{
class MaterialBuilderTemp;

}

namespace GraphicsStructures
{
class ObjectBlueprint;

class ObjectNodeCrust;

class StreamDataXMLBuilder;

class XMLBuilder;

} // namespace GraphicsStructures

namespace Renderer
{
struct LightState;

}

using ECBase::ECDynArray;

using ECBase::ECString;

typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BlueprintPointer;

typedef Multithreading::SynchSafePointer<Graphics::MaterialShader> ShaderPointer;

typedef Multithreading::SynchSafePointer<GraphicsStructures::Mesh> MeshPointer;

typedef VfxManager::KeptEffect VisualEffectEntry;

typedef GraphicsStructures::EmitterAttachmentShape AttachmentShape;

typedef GraphicsStructures::ExportValue ExportValue;

// The executable calls these VC8 vector members out of line.
template <> std::vector<Graphics::MaterialTextureDeclaration>::~vector();

template <>
std::vector<Graphics::MaterialTextureDeclaration> &std::vector<Graphics::MaterialTextureDeclaration>::operator=(
    const std::vector<Graphics::MaterialTextureDeclaration> &other);

template <> std::vector<BlueprintPointer>::iterator std::vector<BlueprintPointer>::erase(iterator first, iterator last);

namespace ECBase
{
template <> ECDynArray<Math::VectorUA4f> &ECDynArray<Math::VectorUA4f>::Assign(const ECDynArray<Math::VectorUA4f> &);

template <>
__forceinline void ECDynArrayCopyAssign(ECDynArray<Math::VectorUA4f> &dst, const ECDynArray<Math::VectorUA4f> &src)
{
    dst.Assign(src);
}

} // namespace ECBase

#include "Graphics/MaterialShaderManager.h"
#include "Graphics.h"
#include "Graphics/MaterialPixelShader.h"
#include "Graphics/MaterialVertexShader.h"
#include "Resources.h"
#include "WorldDatabase.h"
#pragma hdrstop

typedef ECBase::ECDynArray<ShaderPointer> ShaderArray;

template <> ShaderPointer &ShaderPointer::operator=(const ShaderPointer &other)
{
    if (target != other.target)
    {
        if (target != 0)
        {
            static_cast<Graphics::MaterialVertexShader *>(target)->RemoveHolder(reinterpret_cast<unsigned int>(this),
                                                                                weak);
        }
        target = other.target;
        // Writing weak through a reference keeps LoadPixelShader/LoadVertexShader's
        // `existing` argument in its stack slot, as in the exe. This body is 83 bytes;
        // the exe's (folded into 0x004D74A0) is 80: a plain `weak = other.weak` gives
        // those 80, but then both loaders hold `existing` in ebp and differ.
        bool &weakFlag = weak;
        weakFlag = other.weak;
        if (target != 0)
        {
            static_cast<Graphics::MaterialVertexShader *>(target)->AddHolder(this, weak);
        }
    }
    return *this;
}

extern const unsigned int DAT_00AF046C;

static __forceinline ShaderPointer &ShaderAtOrDefault(ShaderArray &shaders, unsigned index, ShaderPointer &fallback)
{
    if (index < shaders.InlineSize())
    {
        return shaders.CheckedAt(index);
    }
    return fallback;
}

extern bool g_forceSimplePixelShader;

// FUNCTION: 0x004F3720 ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray
template ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray(const ECDynArray &);

// From src/Core/0x004F3BA0_Core_VectorClear.cpp

namespace Core
{
template <class T> struct VecOwner : public std::vector<T>
{
    void VectorClear(bool freeStorage);
};

// FUNCTION: 0x004F3BA0
template <class T> void VecOwner<T>::VectorClear(bool freeStorage)
{
    if (freeStorage)
    {
        this->clear();
        std::vector<T>().swap(*this);
        return;
    }
    if (!this->empty())
    {
        this->resize(0);
    }
}

struct Elem8
{
    int a;
    int b;
};

template struct VecOwner<Elem8>;

} // namespace Core

// FUNCTION: 0x004F3CE0 ECBase::ECDynArray<Math::VectorUA4f>::operator=
template ECBase::ECDynArray<Math::VectorUA4f> &ECBase::ECDynArray<Math::VectorUA4f>::operator=(const ECDynArray &);

// FUNCTION: 0x004FA180 ECBase::ECDynArray<Multithreading::SynchSafePointer<void>* >::Back
template Multithreading::SynchSafePointer<void> *&ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *>::Back();

// FUNCTION: 0x004FD470
void Graphics::MaterialShaderManager::GetMemoryFootprint(int *total, int *video)
{
    *total = 0;
    *video = 0;
    *total += sizeof(*this);
    *total += s_vertexShaderExtension.size() * sizeof(wchar_t);
    *total += s_pixelShaderExtension.size() * sizeof(wchar_t);

    unsigned count = vertexShaders.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        ShaderPointer *shader;
        if (i < vertexShaders.InlineSize())
        {
            shader = &vertexShaders.RawFirst()[i];
            _ReadWriteBarrier();
        }
        else
        {
            shader = &s_defaultVertexShader;
        }
        if (shader->IsValid())
        {
            int shaderTotal, shaderVideo;
            shader->Get()->GetMemoryFootprint(&shaderTotal, &shaderVideo);
            *total += shaderTotal;
            *video += shaderVideo;
        }
    }

    count = pixelShaders.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        ShaderPointer *shader;
        if (i < pixelShaders.InlineSize())
        {
            shader = &pixelShaders.RawFirst()[i];
        }
        else
        {
            shader = &s_defaultPixelShader;
        }
        if (shader->IsValid())
        {
            int shaderTotal, shaderVideo;
            shader->Get()->GetMemoryFootprint(&shaderTotal, &shaderVideo);
            *total += shaderTotal;
            *video += shaderVideo;
        }
    }
}

// FUNCTION: 0x004FD650
Graphics::MaterialShaderManager::~MaterialShaderManager()
{
}

// FUNCTION: 0x004FD940
template <> inline __declspec(noinline) void ECBase::ECDynArray<ShaderPointer>::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

// FUNCTION: 0x004FDA20
void Graphics::MaterialShaderManager::PurgeReleased()
{
    ShaderArray *shaders = &pixelShaders;
    unsigned count = shaders->InlineSize();
    _ReadWriteBarrier();
    while (count != 0)
    {
        --count;
        ShaderPointer &shader = ShaderAtOrDefault(*shaders, count, s_defaultPixelShader);
        if (!shader.IsValid())
        {
            shaders->RemoveAt(count);
        }
    }

    shaders = &vertexShaders;
    count = shaders->InlineSize();
    _ReadWriteBarrier();
    while (count != 0)
    {
        --count;
        ShaderPointer &shader = ShaderAtOrDefault(*shaders, count, s_defaultVertexShader);
        if (!shader.IsValid())
        {
            shaders->RemoveAt(count);
        }
    }
}

extern __declspec(selectany) void (ECBase::ECDynArray<ShaderPointer>::*const g_emit_ShaderPointer_RemoveAt)(
    unsigned int) = &ECBase::ECDynArray<ShaderPointer>::RemoveAt;

// FUNCTION: 0x004FDFB0 ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialShader> >::ECDynArray
template ECBase::ECDynArray<ShaderPointer>::ECDynArray(unsigned int);

// FUNCTION: 0x004FE020
Graphics::MaterialShaderManager::MaterialShaderManager() : vertexShaders(0), pixelShaders(0)
{
}

// FUNCTION: 0x004FE090
Graphics::MaterialShaderManager *Graphics::MaterialShaderManager::Get()
{
    static Graphics::MaterialShaderManager s_instance;
    return &s_instance;
}

// FUNCTION: 0x004FE100
void Graphics::MaterialShaderManager::AddVertexShader(ShaderPointer shader)
{
    ShaderArray *shaders = &vertexShaders;
    shaders->push_back(shader);
    unsigned index = shaders->InlineSize() - 1;
    ShaderAtOrDefault(*shaders, index, s_defaultVertexShader).MakeWeak();
}

// FUNCTION: 0x004FE1A0
void Graphics::MaterialShaderManager::AddPixelShader(ShaderPointer shader)
{
    ShaderArray *shaders = &pixelShaders;
    shaders->push_back(shader);
    unsigned index = shaders->InlineSize() - 1;
    ShaderAtOrDefault(*shaders, index, s_defaultPixelShader).MakeWeak();
}

// FUNCTION: 0x004FE240
ShaderPointer Graphics::MaterialShaderManager::LoadPixelShader(const ECBase::ECString &name,
                                                               const ShaderPointer *existing)
{
    ECBase::ECString fileName(name);
    fileName.append(s_pixelShaderExtension);
    Multithreading::SynchSafePointer<MaterialShader> result(0);
    if (fileName.size() > 0x20 || !Graphics::IsValidResourceName(fileName))
    {
        fileName.Assign(L"DefaultPixelShader.psh.fxo");
    }
    Resources res = Resources::Find(fileName, DAT_00AF046C);
    if (res.resource != 0)
    {
        if (existing != 0)
        {
            result = *existing;
        }
        else
        {
            result = new MaterialPixelShader(&name);
            AddPixelShader(result);
        }
        static_cast<MaterialPixelShader *>(result.Get())->Create(res);
    }
    result.MakeStrong();
    return result;
}

// The vertex loader copies the lookup result before the temporary is released.
static __forceinline const Resources &ResourceReference(const Resources &resource)
{
    return resource;
}

// FUNCTION: 0x004FE3D0
ShaderPointer Graphics::MaterialShaderManager::LoadVertexShader(const ECBase::ECString &name,
                                                                const ShaderPointer *existing)
{
    ECBase::ECString fileName(name);
    fileName.append(s_vertexShaderExtension);
    ShaderPointer result(0);
    if (fileName.size() > 0x20 || !Graphics::IsValidResourceName(fileName))
    {
        fileName.Assign(L"DefaultVertexShader.vsh.fxo");
    }
    WorldDatabase::Get();
    Resources resource(ResourceReference(Resources::Find(fileName, DAT_00AF046C)));
    if (resource.resource != 0)
    {
        if (existing != 0)
        {
            result = *existing;
        }
        else
        {
            result = new MaterialVertexShader(&name);
            AddVertexShader(result);
        }
        static_cast<MaterialVertexShader *>(result.Get())->Create(resource);
    }
    return result;
}

// FUNCTION: 0x004FE580
void Graphics::MaterialShaderManager::ReloadPixelShaders()
{
    unsigned count = pixelShaders.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        ShaderPointer &shader = ShaderAtOrDefault(pixelShaders, i, s_defaultPixelShader);
        if (shader.IsValid())
        {
            __declspec(align(8)) ShaderPointer reloaded = LoadPixelShader(*shader.Get()->GetName(), &shader);
        }
    }
}

// FUNCTION: 0x004FE600
void Graphics::MaterialShaderManager::ReloadVertexShaders()
{
    unsigned count = vertexShaders.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        ShaderPointer &shader = ShaderAtOrDefault(vertexShaders, i, s_defaultVertexShader);
        if (shader.IsValid())
        {
            __declspec(align(8)) ShaderPointer reloaded = LoadVertexShader(*shader.Get()->GetName(), &shader);
        }
    }
}

// FUNCTION: 0x004FE680
ShaderPointer Graphics::MaterialShaderManager::GetPixelShader(const ECBase::ECString &name)
{
    ECBase::ECString local(name);
    if (g_forceSimplePixelShader == 1)
        local.Assign(L"SimplePixelShader.psh");

    unsigned count = pixelShaders.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        ShaderPointer &shader = ShaderAtOrDefault(pixelShaders, i, s_defaultPixelShader);
        if (shader.IsValid() && shader.Get()->GetName()->EqualsNoCase(local))
        {
            ShaderPointer result(shader);
            result.MakeStrong();
            return result;
        }
    }
    return LoadPixelShader(local, 0);
}

// FUNCTION: 0x004FE7F0
ShaderPointer Graphics::MaterialShaderManager::GetVertexShader(const ECBase::ECString &shaderName)
{
    unsigned count = vertexShaders.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        ShaderPointer &shader = ShaderAtOrDefault(vertexShaders, i, s_defaultVertexShader);
        if (shader.IsValid() && shader.Get()->GetName()->EqualsNoCase(shaderName))
        {
            ShaderPointer result(shader);
            result.MakeStrong();
            return result;
        }
    }
    return LoadVertexShader(shaderName, 0);
}

// FUNCTION: 0x00500A30 ECBase::ECDynArray<Graphics::MaterialTextureDeclaration >::operator=
template ECBase::ECDynArray<Graphics::MaterialTextureDeclaration> &ECBase::ECDynArray<
    Graphics::MaterialTextureDeclaration>::operator=(const ECBase::ECDynArray<Graphics::MaterialTextureDeclaration> &);

// FUNCTION: 0x00500BB0 ECBase::ECDynArray<Graphics::MaterialTextureDeclaration >::ECDynArray
template ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::ECDynArray(unsigned int);

// FUNCTION: 0x0050AD70 ECBase::ECDynArray<Graphics::MaterialBuilderTemp* >::At
template void *ECBase::ECDynArray<Graphics::MaterialBuilderTemp *>::At(unsigned int);

// FUNCTION: 0x0050B5A0 ECBase::ECDynArray<Graphics::MaterialBuilderTemp* >::Back
template Graphics::MaterialBuilderTemp *&ECBase::ECDynArray<Graphics::MaterialBuilderTemp *>::Back();

// FUNCTION: 0x005150C0 ECBase::ECDynArray<ECString >::InsertAt
template void ECBase::ECDynArray<ECString>::InsertAt(ECString const &, unsigned int);

// The executable's folded Clear for 4-byte elements (one body shared by the
// ECDynArray<int>, <unsigned int> and <void *> callers).
// FUNCTION: 0x005198D0 ECBase::ECDynArray<unsigned long>::Clear
template void ECBase::ECDynArray<unsigned long>::Clear(bool);

// FUNCTION: 0x0051F550 ECBase::ECDynArray<ECString>::IndexOf
template int ECBase::ECDynArray<ECString>::IndexOf(const ECString &);

// FUNCTION: 0x0052E7E0 ECBase::ECDynArray<float >::At
template void *ECBase::ECDynArray<float>::At(unsigned int);

// FUNCTION: 0x00534B30
template <>
inline __declspec(noinline) void ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::DeleteAll(
    bool freeStorage)
{
    unsigned count = size();
    for (unsigned i = 0; i < count; ++i)
        delete std::vector<GraphicsStructures::SpeedTreeForest::ModelGroup *>::operator[](i);
    if (freeStorage)
    {
        clear();
        std::vector<GraphicsStructures::SpeedTreeForest::ModelGroup *> empty;
        empty.swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}

extern __declspec(selectany) void (
    ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::*const g_emit_ModelGroupPtr_DeleteAll)(
    bool) = &ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::DeleteAll;

template ECDynArray<AttachmentShape>::ECDynArray(unsigned int);

// FUNCTION: 0x0053B060 ECBase::ECDynArray<unsigned int>::ECDynArray
template ECBase::ECDynArray<unsigned int>::ECDynArray(const ECDynArray &);

// FUNCTION: 0x005419A0 ECBase::ECDynArray<GraphicsStructures::AgeMapKey>::ECDynArray
template ECBase::ECDynArray<GraphicsStructures::AgeMapKey>::ECDynArray(unsigned int);

// FUNCTION: 0x00541AA0 ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape >::ResizeZeroFilled
template void ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::ResizeZeroFilled(unsigned int);

// FUNCTION: 0x00544C60 ECBase::ECDynArray<Animation::BlendNode>::At
template void *ECDynArray<Animation::BlendNode>::At(unsigned int);

// FUNCTION: 0x00544CB0 ECBase::ECDynArray<GraphicsStructures::ObjectNodeCrust* >::At
template void *ECBase::ECDynArray<GraphicsStructures::ObjectNodeCrust *>::At(unsigned int);

// FUNCTION: 0x00546850 ECBase::ECDynArray<ExportValue>::GetSize
template unsigned int ECDynArray<ExportValue>::GetSize();

// FUNCTION: 0x00546870 ECBase::ECDynArray<ScriptVariable >::GetSize
template unsigned int ECBase::ECDynArray<ScriptVariable>::GetSize();

// FUNCTION: 0x005484F0 ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule >::Begin
template GraphicsStructures::EmitterPhysicsBindRule *ECBase::ECDynArray<
    GraphicsStructures::EmitterPhysicsBindRule>::Begin();

// FUNCTION: 0x00548540 ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule >::End
template GraphicsStructures::EmitterPhysicsBindRule *ECBase::ECDynArray<
    GraphicsStructures::EmitterPhysicsBindRule>::End();

// FUNCTION: 0x00548C40 ECBase::ECDynArray::GetRange
template void ECBase::ECDynArray<VisualEffectEntry>::GetRange(VisualEffectEntry **, VisualEffectEntry **);

// FUNCTION: 0x00549A00 ECBase::ECDynArray<Animation::BlendNode>::Back
template Animation::BlendNode &ECDynArray<Animation::BlendNode>::Back();

// FUNCTION: 0x0054B380 ECBase::ECDynArray<ECString>::FindOrAppend
template int ECBase::ECDynArray<ECString>::FindOrAppend(const ECString &);

// From src/Core/0x0054C810_ECBase_ECDynArray_ECDynArray.cpp
// GraphicsStructures::Object's clip key cursors (+0x18C; Object::Object 0x0054F990)
// FUNCTION: 0x0054C810 ECBase::ECDynArray<Animation::TrackCursor>::ECDynArray
template ECBase::ECDynArray<Animation::TrackCursor>::ECDynArray(unsigned int count);

// FUNCTION: 0x0054C8A0 ECBase::ECDynArray<GraphicsStructures::ExportValue>::ECDynArray
template ECBase::ECDynArray<GraphicsStructures::ExportValue>::ECDynArray(unsigned int);

// FUNCTION: 0x0054C960 ECBase::ECDynArray<GraphicsStructures::Object::ExportCopy>::ECDynArray
template ECBase::ECDynArray<GraphicsStructures::Object::ExportCopy>::ECDynArray(unsigned int);

// FUNCTION: 0x0054C9E0 ECBase::ECDynArray<Animation::BlendNode >::ECDynArray
template ECBase::ECDynArray<Animation::BlendNode>::ECDynArray(unsigned int);

// FUNCTION: 0x0054CAB0 ECBase::ECDynArray<Animation::ClipContribution >::ECDynArray
template ECBase::ECDynArray<Animation::ClipContribution>::ECDynArray(unsigned int);

// From src/Core/0x0054CB50_ECBase_ECDynArray_Clear.cpp
// GraphicsStructures::ObjectNodeEmitter::shapes (+0x4C4; Object::UnbindEmittersFromPhysics 0x0054E0C0)
// FUNCTION: 0x0054CB50 ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::Clear
template void ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::Clear(bool release);

// FUNCTION: 0x005567E0
template <> inline __declspec(noinline) void ECBase::ECDynArray<float>::Clear(bool release)
{
    if (release)
    {
        erase(begin(), end());
        std::vector<float>().swap(*this);
        return;
    }
    if (!empty())
    {
        resize(0);
    }
}

extern __declspec(selectany) void (ECBase::ECDynArray<float>::*const g_emit_Float_Clear)(bool) =
    &ECBase::ECDynArray<float>::Clear;

// FUNCTION: 0x00567D10 ECBase::ECDynArray<GraphicsStructures::ModelExport >::ECDynArray
template ECBase::ECDynArray<GraphicsStructures::ModelExport>::ECDynArray(unsigned int);

// FUNCTION: 0x005683F0
template <> inline __declspec(noinline) void ECBase::ECDynArray<BlueprintPointer>::Clear()
{
    this->erase(this->begin(), this->end());
}

extern __declspec(selectany) void (ECBase::ECDynArray<BlueprintPointer>::*const g_emit_BlueprintPointer_Clear0)() =
    &ECBase::ECDynArray<BlueprintPointer>::Clear;

// FUNCTION: 0x00568430 std::vector<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>>::operator=
template std::vector<BlueprintPointer> &std::vector<BlueprintPointer>::operator=(const std::vector<BlueprintPointer> &);

// FUNCTION: 0x00568570 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >::Assign
template <>
inline __declspec(noinline) ECBase::ECDynArray<BlueprintPointer> &ECBase::ECDynArray<BlueprintPointer>::Assign(
    const ECDynArray &other)
{
    std::vector<BlueprintPointer>::operator=(other);
    return *this;
}

extern __declspec(selectany) ECBase::ECDynArray<BlueprintPointer> &(
    ECBase::ECDynArray<BlueprintPointer>::*const g_emit_BlueprintPointer_Assign)(
    const ECBase::ECDynArray<BlueprintPointer> &) = &ECBase::ECDynArray<BlueprintPointer>::Assign;

// From src/Core/0x005728B0_ECBase_ECDynArray_At.cpp
// Not an ECDynArray member: the element block is read at +0, unchecked, as
// GraphicsStructures::Array keeps it (Object::FindTriggerVertexNearSegment
// 0x00543910 calls it on an Array<Math::Vector4f> whose size it reads at +4).
// FUNCTION: 0x005728B0
template <>
inline __declspec(noinline) Math::Vector4f &GraphicsStructures::Array<Math::Vector4f>::operator[](unsigned int index)
{
    return data[index];
}

extern __declspec(selectany) Math::Vector4f &(
    GraphicsStructures::Array<Math::Vector4f>::*const g_emit_ArrayVector4f_Index)(unsigned int) =
    &GraphicsStructures::Array<Math::Vector4f>::operator[];

// From
// src/Core/0x00573200_ECBase_ECDynArray_ECDynArray_constECBase_ECDynArray.cpp
// FUNCTION: 0x00573200
template <> GraphicsStructures::Array<Math::Point4f>::Array(const Array &other) : data(0)
{
    operator=(other);
}

// From src/Core/0x00573250_ECBase_ECDynArray_ECDynArray.cpp
// FUNCTION: 0x00573250
template <> GraphicsStructures::Array<GraphicsStructures::Array<Math::Vector4f> >::~Array()
{
    if (data)
    {
        delete[] data;
    }
}

// FUNCTION: 0x00573280 ECBase::ECDynArray<Renderer::LightState* >::At
template void *ECBase::ECDynArray<Renderer::LightState *>::At(unsigned int);

// FUNCTION: 0x00574CB0 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Mesh>>::Back
template MeshPointer &ECBase::ECDynArray<MeshPointer>::Back();

// These four share one executable body (0x0057AB20): an index check, then the element's erase.
// FUNCTION: 0x0057AB20
template <>
inline __declspec(noinline) void ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Material> >::RemoveAt(
    unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

extern __declspec(selectany) void (
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Material> >::*const g_emit_MaterialPtr_RemoveAt)(
    unsigned int) = &ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Material> >::RemoveAt;

template <>
inline __declspec(noinline) void ECBase::ECDynArray<
    Multithreading::SynchSafePointer<Graphics::MaterialState> >::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

extern
    __declspec(selectany) void (ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialState> >::*const
                                    g_emit_MaterialStatePtr_RemoveAt)(unsigned int) =
        &ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialState> >::RemoveAt;

template void ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> >::VectorEraseAt(
    unsigned int);

template void ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Morph> >::VectorEraseAt(
    unsigned int);

// FUNCTION: 0x0057F980 ECBase::ECDynArray<GraphicsStructures::XMLBuilder* >::At
template void *ECBase::ECDynArray<GraphicsStructures::XMLBuilder *>::At(unsigned int);

// FUNCTION: 0x00587ED0 ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder* >::At
template void *ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder *>::At(unsigned int);
