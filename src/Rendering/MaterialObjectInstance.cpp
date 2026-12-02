#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialParam.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/Texture.h"
#include <intrin.h>
#include "Graphics/TextureParameterMap.h"
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialParameterBlock.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialParameterNames.h"
#include <string.h>
#include "dao_vc8_intrin.h"
#include "Stub.h"
#include "Eclipse/IGraphicsInternal.h"
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"
#include "Math/Matrix4x4f.h"
#include "TexManager/TextureManager.h"
#include <wchar.h>
#include "MaterialObjectRef.h"

namespace
{
typedef Graphics::MaterialObjectInstance MaterialInstance;
typedef ECBase::ECDynArray<Math::VectorUA4f> Vector4Array;
} // namespace

template <>
__forceinline MaterialInstance::ParameterAccessByValue<Math::VectorUA4f>::ParameterAccessByValue(const void *src)
    : value(src)
{
}

template <>
__forceinline MaterialInstance::ParameterAccessByValue<Vector4Array>::ParameterAccessByValue(const void *src)
    : value(*static_cast<const Vector4Array *>(src))
{
}

template <>
__declspec(noinline) MaterialInstance::ParameterValueProvider<
    Math::VectorUA4f, MaterialInstance::ParameterAccessByValue<Math::VectorUA4f> >::ParameterValueProvider(const void
                                                                                                               *src);

template <>
__declspec(noinline) MaterialInstance::ParameterValueProvider<
    Vector4Array, MaterialInstance::ParameterAccessByValue<Vector4Array> >::ParameterValueProvider(const void *src);

#pragma intrinsic(_ReadWriteBarrier)

namespace Graphics
{
__forceinline bool AdvanceShaderInstance(MaterialObjectInstance *&p)
{
    MaterialObjectInstance *n = p->inst44;
    if (!n)
        return false;
    p = n;
    return true;
}
} // namespace Graphics

template <> bool std::vector<Graphics::MaterialTextureDeclaration>::empty() const;
// The declarations' out-of-range element (destroyed by 0x00491460, the folded ~MaterialTextureDeclaration, which no
// unit defines under its name): instantiated where that destructor is defined.
extern template Graphics::MaterialTextureDeclaration
    ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::s_default;

extern ECBase::ECString DAT_00c303a4;

template <> void Map<unsigned int, void *>::Tree::_Mybase::clear();

int Graphics::MaterialObjectInstance::s_constructDestructCount;

template <> __declspec(nothrow) void std::vector<Graphics::MaterialParameterBlock *>::_Tidy();

template <> inline ECBase::ECDynArray<Graphics::MaterialParameterBlock *>::~ECDynArray()
{
}

template <> __declspec(nothrow) void std::vector<Graphics::MaterialParameterBlock::Range>::_Tidy();

template <> std::vector<Graphics::MaterialPass *>::iterator std::vector<Graphics::MaterialPass *>::begin();

template <> void std::vector<Math::VectorUA4f>::resize(unsigned int n);

extern Eclipse::IGraphicsInternal *g_graphics;

template <class T> Graphics::MaterialObjectInstance::IParameterValueProvider<T>::~IParameterValueProvider()
{
}

// FUNCTION: 0x0046F6D0
void *Graphics::MaterialObjectInstance::ResolveShader()
{
    MaterialObjectInstance *p = this;
    while (AdvanceShaderInstance(p))
    {
    }
    if (p->semanticOverride.first)
        return (void *)p->semanticOverride.first->GetTechnique();
    return (void *)p->semantic->GetTechnique();
}

// From
// src/Rendering/0x004F2510_Graphics_MaterialObjectInstance_GetCategories.cpp
// FUNCTION: 0x004F2510
unsigned long long Graphics::MaterialObjectInstance::GetCategories()
{
    if (this->semantic != 0)
        return this->semantic->GetCategories();
    return 0;
}

// FUNCTION: 0x004F25C0 Graphics::MaterialObjectInstance::IParameterValueProvider<Math::VectorUA4f>::~IParameterValueProvider
template Graphics::MaterialObjectInstance::IParameterValueProvider<Math::VectorUA4f>::~IParameterValueProvider();

// FUNCTION: 0x004F2810
void Graphics::MaterialObjectInstance::SetSemanticOverride(void *mat, int clear)
{
    MaterialSemantic *s;
    int c;
    if (mat == 0)
    {
        c = 0;
        s = 0;
    }
    else
    {
        c = clear;
        s = (MaterialSemantic *)mat;
    }
    semanticOverride.second = c;
    semanticOverride.first = s;
}

// From
// src/Rendering/0x004F2830_Graphics_MaterialObjectInstance_SetInstanceOverride.cpp
// FUNCTION: 0x004F2830
void Graphics::MaterialObjectInstance::SetInstanceOverride(void *instance, int clearAfterRender)
{
    MaterialObjectInstance *p;
    int c;
    if (instance == 0)
    {
        c = 0;
        p = (MaterialObjectInstance *)instance;
    }
    else
    {
        c = clearAfterRender;
        p = (MaterialObjectInstance *)instance;
    }
    unk48 = c;
    inst44 = p;
}

// FUNCTION: 0x004F28E0 Graphics::MaterialObjectInstance::ParameterValueProvider<Math::VectorUA4f, Graphics::MaterialObjectInstance::ParameterAccessByValue<Math::VectorUA4f> >::ParameterValueProvider
template <>
__declspec(noinline) MaterialInstance::ParameterValueProvider<
    Math::VectorUA4f, MaterialInstance::ParameterAccessByValue<Math::VectorUA4f> >::ParameterValueProvider(const void
                                                                                                               *src)
    : access(src)
{
}

// FUNCTION: 0x004F2940 Graphics::MaterialObjectInstance::ParameterValueProvider<Math::VectorUA4f, Graphics::MaterialObjectInstance::ParameterAccessByValue<Math::VectorUA4f> >::Set
template <>
void MaterialInstance::ParameterValueProvider<
    Math::VectorUA4f, MaterialInstance::ParameterAccessByValue<Math::VectorUA4f> >::Set(const Math::VectorUA4f *value)
{
    access.value.Math::VectorUA4f::VectorUA4f(static_cast<const void *>(value));
}

// FUNCTION: 0x004F2950 Graphics::MaterialObjectInstance::ParameterValueProvider<float, Graphics::MaterialObjectInstance::ParameterAccessByValue<float> >::Set
template <>
void MaterialInstance::ParameterValueProvider<float, MaterialInstance::ParameterAccessByValue<float> >::Set(
    const float *value)
{
    access.value = *value;
}

// FUNCTION: 0x004F2960 Graphics::MaterialObjectInstance::ParameterValueProvider<Math::Matrix4x4f, Graphics::MaterialObjectInstance::ParameterAccessByValue<Math::Matrix4x4f> >::Set
template <>
void MaterialInstance::ParameterValueProvider<
    Math::Matrix4x4f, MaterialInstance::ParameterAccessByValue<Math::Matrix4x4f> >::Set(const Math::Matrix4x4f *value)
{
    access.value = *value;
}

// From
// src/Rendering/0x004F2990_Graphics_MaterialObjectInstance_HasTextureParameters.cpp
// FUNCTION: 0x004F2990
bool Graphics::MaterialObjectInstance::HasTextureParameters()
{
    return !materialObject.Get()->GetDeclaredTextures()->empty();
}

// From
// src/Rendering/0x004F29B0_Graphics_MaterialObjectInstance_CreateVector4Provider.cpp
// FUNCTION: 0x004F29B0
void *Graphics::MaterialObjectInstance::CreateVector4Provider(const void *value, bool byReference)
{
    if (byReference)
        return new ParameterValueProvider<Math::VectorUA4f, ParameterAccessByReference<Math::VectorUA4f> >(value);
    return new ParameterValueProvider<Math::VectorUA4f, ParameterAccessByValue<Math::VectorUA4f> >(value);
}

// From
// src/Rendering/0x004F2A50_Graphics_MaterialObjectInstance_CreateMatrixProvider.cpp
// FUNCTION: 0x004F2A50
void *Graphics::MaterialObjectInstance::CreateMatrixProvider(void *value, bool byReference)
{
    if (byReference)
        return new ParameterValueProvider<Math::Matrix4x4f, ParameterAccessByReference<Math::Matrix4x4f> >(value);
    return new ParameterValueProvider<Math::Matrix4x4f, ParameterAccessByValue<Math::Matrix4x4f> >(value);
}

// FUNCTION: 0x004F2B40
bool Graphics::MaterialObjectInstance::HasSemanticAffinity(int affinity)
{
    typedef ECBase::ECDynArray<MaterialSemantic *> *(MaterialObjectRef::*GetSemantics)();
    // The verified header says void, but the caller consumes the returned vector.
    GetSemantics get = reinterpret_cast<GetSemantics>(&MaterialObjectRef::CallShaderSlot4);
    ECBase::ECDynArray<MaterialSemantic *> *semantics = (reinterpret_cast<MaterialObjectRef *>(this)->*get)();
    for (unsigned i = 0; i < semantics->size(); ++i)
    {
        if (reinterpret_cast<Stub *>((*semantics)[i])->GetDword_0x3C() == affinity)
            return true;
    }
    return false;
}

// FUNCTION: 0x004F2C50
void Graphics::MaterialObjectInstance::VisitResources(void *sink)
{
    if (materialObject.target)
        materialObject.Get()->CollectResourceFootprint(sink);
    if (semantic)
        semantic->NotifyPasses(sink);
    if (semanticOverride.first)
        semanticOverride.first->NotifyPasses(sink);
    MaterialObjectInstance *instance = inst44;
    if (instance)
        instance->VisitResources(sink);
    // the texture map walked as Map<unsigned int,RefHandle>'s Begin/Value/Next do
    // it, inline, with an iterator whose valid byte is left unset until the walk
    // starts
    typedef std::map<unsigned int, Multithreading::SynchSafePointer<int> > Tree;
    struct
    {
        Tree::const_iterator it;
        bool valid;
    } i;
    const Tree *map = &textureParameters;
    if (map->size())
    {
        i.it = map->begin();
        i.valid = true;
        do
        {
            if ((i.valid ? const_cast<Multithreading::SynchSafePointer<int> &>(i.it->second)
                         : textureParameters.defaultValue.ptr)
                    .target)
            {
                Texture *texture =
                    (Texture *)(i.valid ? const_cast<Multithreading::SynchSafePointer<int> &>(i.it->second)
                                        : textureParameters.defaultValue.ptr)
                        .Get();
                texture->CollectResourceFootprint((int)sink);
            }
            if (!i.valid)
                break;
            ++i.it;
        } while (i.it != static_cast<const Tree &>(textureParameters).end() && i.valid);
    }
}

// The memory scan calls the checked iterator increment out of line.
#pragma inline_depth(2)
template <class Tree> static __forceinline void CountProviderMemory(const Tree &tree, int *bytes, int entrySize)
{
    struct
    {
        typename Tree::const_iterator it;
        bool valid;
    } scan;
    if (tree.size() != 0)
    {
        scan.it = tree.begin();
        scan.valid = true;
        do
        {
            *bytes += entrySize;
            if (!scan.valid)
                break;
            ++scan.it;
        } while (scan.it != tree.end() && scan.valid);
    }
}

// From
// src/Rendering/0x004F2D80_Graphics_MaterialObjectInstance_GetMemoryFootprint.cpp
// FUNCTION: 0x004F2D80
void Graphics::MaterialObjectInstance::GetMemoryFootprint(int *systemBytes, int *otherBytes)
{
    *systemBytes = 0;
    *otherBytes = 0;
    *systemBytes += sizeof(MaterialObjectInstance);
    CountProviderMemory(textureParameters, systemBytes, 4);
    CountProviderMemory(vector4Providers.entries, systemBytes, 0x14);
    CountProviderMemory(floatProviders.entries, systemBytes, 8);
}
#pragma inline_depth()

// From
// src/Rendering/0x004F2FD0_Graphics_MaterialObjectInstance_GetFloatParameter.cpp
// FUNCTION: 0x004F2FD0
float *Graphics::MaterialObjectInstance::GetFloatParameter(void *name)
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    if (floatProviders.entries.find(id) != floatProviders.entries.end())
        return (float *)static_cast<IParameterValueProvider<float> *>(floatProviders.FindValue(id))->Get();
    return 0;
}

// From
// src/Rendering/0x004F3340_Graphics_MaterialObjectInstance_ApplyPassParameters.cpp
// FUNCTION: 0x004F3340
void Graphics::MaterialObjectInstance::ApplyPassParameters(MaterialPass *pass, unsigned int index)
{
    if (flag10)
    {
        MaterialParameterBlock *block = passBlocks[index];
        ParameterRequest **cur;
        ParameterRequest **end;
        pass->parameterRequests.GetRange(&cur, &end);
        for (; cur < end; ++cur)
        {
            ParameterRequest *request = *cur;
            if (!ProvideParameter(request, block))
                materialObject.Get()->ProvideParameter(request, block);
        }
    }
}

// FUNCTION: 0x004F3C80 Graphics::MaterialObjectInstance::ParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f>, Graphics::MaterialObjectInstance::ParameterAccessByValue<ECBase::ECDynArray<Math::VectorUA4f> > >::ParameterValueProvider
template <>
__declspec(noinline) MaterialInstance::ParameterValueProvider<
    Vector4Array, MaterialInstance::ParameterAccessByValue<Vector4Array> >::ParameterValueProvider(const void *src)
    : access(src)
{
}

// FUNCTION: 0x004F3D30 Graphics::MaterialObjectInstance::ParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f>, Graphics::MaterialObjectInstance::ParameterAccessByValue<ECBase::ECDynArray<Math::VectorUA4f> > >::Set
template <>
void MaterialInstance::ParameterValueProvider<
    Vector4Array, MaterialInstance::ParameterAccessByValue<Vector4Array> >::Set(const Vector4Array *value)
{
    access.value = *value;
}

// FUNCTION: 0x004F3D40
void Graphics::MaterialObjectInstance::RemoveFloatParameter(void *name)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, void *>::Tree &m = floatProviders.entries;
    if (m.find(id) != m.end())
    {
        delete static_cast<IParameterValueProvider<float> *>(m[id]);
        m.erase(id);
    }
}

// FUNCTION: 0x004F3DC0
void Graphics::MaterialObjectInstance::RemoveVector4Parameter(void *name)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, void *>::Tree &m = vector4Providers.entries;
    if (m.find(id) != m.end())
    {
        delete static_cast<IParameterValueProvider<Math::VectorUA4f> *>(m[id]);
        m.erase(id);
    }
}

// From
// src/Rendering/0x004F3E40_Graphics_MaterialObjectInstance_RemoveVector4ArrayParameter.cpp
// FUNCTION: 0x004F3E40
void Graphics::MaterialObjectInstance::RemoveVector4ArrayParameter(void *name)
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, void *>::Tree &m = vector4ArrayProviders.entries;
    if (m.find(id) != m.end())
    {
        delete static_cast<IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f> > *>(m[id]);
        m.erase(id);
    }
}

// FUNCTION: 0x004F3EC0
void Graphics::MaterialObjectInstance::RemoveMatrixParameter(void *name)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, void *>::Tree &m = matrixProviders.entries;
    if (m.find(id) != m.end())
    {
        delete static_cast<IParameterValueProvider<Math::Matrix4x4f> *>(m[id]);
        m.erase(id);
    }
}

// FUNCTION: 0x004F3F40
void Graphics::MaterialObjectInstance::SetParameter(const ECBase::ECString &name, const Math::VectorUA4f &value,
                                                    bool byReference)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    Map<unsigned int, void *>::Tree &m = vector4Providers.entries;
    if (m.find(id) != m.end())
    {
        static_cast<IParameterValueProvider<Math::VectorUA4f> *>(m[id])->Set(&value);
        return;
    }
    void *provider = CreateVector4Provider(&value, byReference);
    m[id] = provider;
}

// From
// src/Rendering/0x004F3FE0_Graphics_MaterialObjectInstance_SetFloatParameter.cpp
// FUNCTION: 0x004F3FE0
void Graphics::MaterialObjectInstance::SetFloatParameter(void *name, float *value, bool byReference)
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    Map<unsigned int, void *>::Tree &m = floatProviders.entries;
    if (m.find(id) != m.end())
    {
        static_cast<IParameterValueProvider<float> *>(m[id])->Set(value);
        return;
    }
    void *p;
    if (byReference)
        p = new ParameterValueProvider<float, ParameterAccessByReference<float> >(value);
    else
        p = new ParameterValueProvider<float, ParameterAccessByValue<float> >(value);
    m[id] = p;
}

// From
// src/Rendering/0x004F40B0_Graphics_MaterialObjectInstance_SetMatrixParameter.cpp
// FUNCTION: 0x004F40B0
void Graphics::MaterialObjectInstance::SetMatrixParameter(void *name, const void *value, bool byReference)
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    Map<unsigned int, void *>::Tree &m = matrixProviders.entries;
    if (m.find(id) != m.end())
    {
        static_cast<IParameterValueProvider<Math::Matrix4x4f> *>(m[id])->Set((const Math::Matrix4x4f *)value);
        return;
    }
    void *provider = CreateMatrixProvider(const_cast<void *>(value), byReference);
    m[id] = provider;
}

// FUNCTION: 0x004F4150
float *Graphics::MaterialObjectInstance::GetVector4Parameter(void *name)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, void *>::Tree &m = vector4Providers.entries;
    if (m.find(id) != m.end())
        return static_cast<float *>(static_cast<IParameterValueProvider<Math::VectorUA4f> *>(m[id])->Get());
    return 0;
}

// From
// src/Rendering/0x004F41D0_Graphics_MaterialObjectInstance_GetVector4ArrayParameter.cpp
// FUNCTION: 0x004F41D0
void *Graphics::MaterialObjectInstance::GetVector4ArrayParameter(void *name)
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, void *>::Tree &m = vector4ArrayProviders.entries;
    if (m.find(id) != m.end())
        return static_cast<IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f> > *>(m[id])->Get();
    return 0;
}

// From
// src/Rendering/0x004F4250_Graphics_MaterialObjectInstance_PreparePassBlock.cpp
// FUNCTION: 0x004F4250
void Graphics::MaterialObjectInstance::PreparePassBlock(MaterialPass *pass, unsigned int index)
{
    while (!(index < passBlocks.InlineSize()))
    {
        MaterialParameterBlock *block = new MaterialParameterBlock();
        passBlocks.push_back(block);
    }
    MaterialParameterBlock *pb = passBlocks[index];
    if (pb->owner != pass)
        pass->InitParameterBlock(pb);
    else
        pb->Allocate(pass->registers);
}

// From
// src/Rendering/0x004F4670_Graphics_MaterialObjectInstance_CreateVector4ArrayProvider.cpp
// FUNCTION: 0x004F4670
void *__stdcall Graphics::MaterialObjectInstance::CreateVector4ArrayProvider(void *value, bool byReference)
{
    if (byReference)
        return new ParameterValueProvider<Vector4Array, ParameterAccessByReference<Vector4Array> >(value);
    return new ParameterValueProvider<Vector4Array, ParameterAccessByValue<Vector4Array> >(value);
}

// From
// src/Rendering/0x004F4760_Graphics_MaterialObjectInstance_SetLightmapOffsetAndScale.cpp
// FUNCTION: 0x004F4760
void Graphics::MaterialObjectInstance::SetLightmapOffsetAndScale(void *value)
{
    SetParameter(DAT_00c303a4, *static_cast<const Math::VectorUA4f *>(value), false);
}

// FUNCTION: 0x004F4780
void Graphics::MaterialObjectInstance::SetVector4ArrayParameter(void *name, void *value, bool byReference)
{
    typedef ECBase::ECDynArray<Math::VectorUA4f> Vector4Array;
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    Map<unsigned int, void *>::Tree &m = vector4ArrayProviders.entries;
    if (m.find(id) != m.end())
    {
        static_cast<IParameterValueProvider<Vector4Array> *>(m[id])->Set((const Vector4Array *)value);
        return;
    }
    Vector4Array *val = static_cast<Vector4Array *>(value);
    IParameterValueProvider<Vector4Array> *provider =
        static_cast<IParameterValueProvider<Vector4Array> *>(CreateVector4ArrayProvider(val, byReference));
    Vector4Array *def =
        reinterpret_cast<Vector4Array *>(GetMaterialObjectHandle()->Get()->FindVector4ArrayParameter(name));
    if (def != 0)
    {
        unsigned int defSize = def->InlineSize();
        unsigned int valSize = val->InlineSize();
        if (defSize > valSize && !byReference)
        {
            Vector4Array *dst = static_cast<Vector4Array *>(provider->Get());
            dst->resize(defSize);
            for (unsigned int i = valSize; i < defSize; ++i)
            {
                Math::VectorUA4f &srcElem = (*def)[i];
                Math::VectorUA4f &dstElem = (*dst)[i];
                (&dstElem)->Math::VectorUA4f::VectorUA4f((const void *)&srcElem);
            }
        }
    }
    m[id] = provider;
}

// From
// src/Rendering/0x004F49B0_Graphics_MaterialObjectInstance_SetMaterialObject.cpp
// FUNCTION: 0x004F49B0
void Graphics::MaterialObjectInstance::SetMaterialObject(void *objectHandle)
{
    MaterialObjectManager::Handle *handle = (MaterialObjectManager::Handle *)objectHandle;
    if (!handle->Get()->IsValid())
    {
        MaterialObjectManager *m = MaterialObjectManager::Get();
        materialObject = m->GetObject(MaterialObjectManager::GetDefaultMaterialName());
    }
    else
    {
        materialObject = *handle;
    }
    semantic = (MaterialSemantic *)materialObject.Get()->GetSemantic();
}

// From
// src/Rendering/0x004F4A60_Graphics_MaterialObjectInstance_ClearParameters.cpp
// FUNCTION: 0x004F4A60
void Graphics::MaterialObjectInstance::ClearParameters()
{
    textureParameters.clear();
    vector4Providers.entries.clear();
    vector4ArrayProviders.entries.clear();
    floatProviders.entries.clear();
    matrixProviders.entries.clear();
}

// FUNCTION: 0x004F4AC0
bool Graphics::MaterialObjectInstance::RenderPasses(void *p1, void *p2, void *p3, MaterialPass *pass,
                                                    unsigned int index)
{
    if (!flag10)
        return Render(p1, p2, p3);

    PreparePassBlock(pass, index);
    ApplyPassParameters(pass, index);
    MaterialParameterBlock *block = passBlocks[index];
    bool result = pass->Apply(p1, p2, p3, block, false);
    if (!result)
    {
        MaterialObjectManager *manager = MaterialObjectManager::Get();
        MaterialObjectManager::Handle fallback = manager->GetObject(&s_fallbackMaterialObjectName);
        SetMaterialObject(&fallback);
        flag10 = result;
    }
    return result;
}

// From
// src/Rendering/0x004F4CC0_Graphics_MaterialObjectInstance_RemoveTextureParameter.cpp
// FUNCTION: 0x004F4CC0
void Graphics::MaterialObjectInstance::RemoveTextureParameter(void *name)
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    if (textureParameters.find(id) != textureParameters.end())
        textureParameters.erase(id);
}

// From
// src/Rendering/0x004F5080_Graphics_MaterialObjectInstance_MaterialObjectInstance.cpp
// FUNCTION: 0x004F5080
Graphics::MaterialObjectInstance::MaterialObjectInstance(const void *material_object)
    : materialObject(0), semantic(0), flag10(1), passBlocks(0), inst44(0), unk48(0),
      textureParameters(Multithreading::SynchSafePointer<int>(0))
{
    SetMaterialObject((void *)material_object);
    ((::Stub *)&stateOverride)->SetDword_0x18(this);
    s_constructDestructCount = s_constructDestructCount + 1;
    memset(unk14, 0, sizeof(unk14));
}

// From
// src/Rendering/0x004F5220_Graphics_MaterialObjectInstance_MaterialObjectInstance.cpp
// FUNCTION: 0x004F5220
Graphics::MaterialObjectInstance::~MaterialObjectInstance()
{
    ECBase::ECDynArray<MaterialParameterBlock *> *blocks = &passBlocks;
    int count;
    if (blocks->RawFirst() == 0)
        count = 0;
    else
        count = blocks->RawLast() - blocks->RawFirst();
    for (unsigned i = 0; i < static_cast<unsigned>(count); ++i)
    {
        unsigned bound = passBlocks.InlineSize();
        MaterialParameterBlock **slot = blocks->RawFirst();
        if (i < bound)
            slot += i;
        else
            slot = &ECBase::ECDynArray<MaterialParameterBlock *>::s_default;
        delete *slot;
    }
    ++s_constructDestructCount;
    ClearParameters();
}

// From src/Rendering/0x004F5840_Graphics_MaterialObjectInstance_Render.cpp
// FUNCTION: 0x004F5840
bool Graphics::MaterialObjectInstance::Render(void *p1, void *p2, void *p3)
{
    unsigned int index = 0;
    if (inst44 != 0)
    {
        bool r = inst44->Render(p1, p2, p3);
        if (unk48 == 1)
            SetInstanceOverride(0, 0);
        return r;
    }
    MaterialSemantic *overrideSemantic = semanticOverride.first;
    bool hasOverride = overrideSemantic != 0;
    MaterialSemantic *sem;
    int force = 0;
    if (!hasOverride)
    {
        if (stateOverride.dirty != 0)
            stateOverride.Apply();
        sem = semantic;
        if (stateOverride.pad1 != 0)
        {
            float *opacity = stateOverride.opacityValue;
            if (opacity != 0 && *opacity == 0.0f)
                return true;
            force = 1;
        }
    }
    else
    {
        sem = overrideSemantic;
    }
    if (sem != 0)
    {
        MaterialTechnique *technique = (MaterialTechnique *)sem->GetTechnique();
        std::vector<MaterialPass *> *passes = technique->GetPasses();
        typedef MaterialPass **(std::vector<MaterialPass *>::*FirstFn)();
        MaterialPass **first =
            (passes->*reinterpret_cast<FirstFn>(
                          static_cast<std::vector<MaterialPass *>::iterator (std::vector<MaterialPass *>::*)()>(
                              &std::vector<MaterialPass *>::begin)))();
        ECBase::ECDynArray<MaterialPass *> *array = static_cast<ECBase::ECDynArray<MaterialPass *> *>(passes);
        unsigned int count;
        if (array->RawFirst() == 0)
            count = 0;
        else
            count = (unsigned int)(array->RawLast() - array->RawFirst());
        _ReadWriteBarrier();
        if ((unsigned &)count > index)
        {
            do
            {
                MaterialPass *pass = first[index];
                PreparePassBlock(pass, index);
                ApplyPassParameters(pass, index);
                MaterialParameterBlock *block = passBlocks[index];
                if (!pass->Apply(p1, p2, p3, block, force))
                {
                    if (flag10 == 1)
                    {
                        MaterialObjectManager *m = MaterialObjectManager::Get();
                        MaterialObjectManager::Handle fallback = m->GetObject(&s_fallbackMaterialObjectName);
                        SetMaterialObject(&fallback);
                        flag10 = 0;
                    }
                    break;
                }
                index++;
            } while (index < (unsigned &)count);
        }
        if (hasOverride && semanticOverride.second == 1)
            SetSemanticOverride(0, 0);
    }
    return false;
}

// From
// src/Rendering/0x004F5CE0_Graphics_MaterialObjectInstance_SetTextureParameter.cpp
// FUNCTION: 0x004F5CE0
void Graphics::MaterialObjectInstance::SetTextureParameter(const ECBase::ECString &name,
                                                           const ECBase::ECString &resourceName)
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    TexManager::TextureManager *tm = TexManager::TextureManager::Get();
    TexManager::TextureManager::TexturePtr texture = tm->Load(resourceName, 0, 1);
    Multithreading::SynchSafePointer<int> &slot = textureParameters[id];
    slot = reinterpret_cast<const Multithreading::SynchSafePointer<int> &>(texture);
}

// From
// src/Rendering/0x004F5D80_Graphics_MaterialObjectInstance_SetTextureParameterFromHandle.cpp
// FUNCTION: 0x004F5D80
void Graphics::MaterialObjectInstance::SetTextureParameterFromHandle(void *name, void *textureHandle)
{
    Multithreading::SynchSafePointer<int> *texture = (Multithreading::SynchSafePointer<int> *)textureHandle;
    if (texture->target != 0)
    {
        MaterialParameterNames *names = MaterialParameterNames::Get();
        unsigned int id = names->GetOrAddId(name);
        Multithreading::SynchSafePointer<int> &slot = textureParameters[id];
        slot = *texture;
    }
}

// FUNCTION: 0x004F5DC0
void *Graphics::MaterialObjectInstance::GetTextureParameter(void *name)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    if (textureParameters.find(id) != textureParameters.end())
        return &textureParameters[id];
    return 0;
}

// FUNCTION: 0x004F6310
void Graphics::MaterialObjectInstance::ApplyDeclaredTextures(const ECBase::ECString &infix)
{
    MaterialObject *obj = materialObject.Get();
    ECBase::ECDynArray<MaterialTextureDeclaration> *decls = obj->GetDeclaredTextures();
    int count = (int)decls->size();
    bool useInfix = g_graphics->f_c6;
    ECBase::ECString name;
    for (int i = 0; i < count; ++i)
    {
        MaterialTextureDeclaration &d = (*decls)[i];
        if (infix.size() == 0 || !useInfix)
        {
            MaterialParameterNames *names = MaterialParameterNames::Get();
            name = *static_cast<ECBase::ECString *>(names->GetName(d.defaultNameId));
        }
        else
        {
            name = *reinterpret_cast<const ECBase::ECString *>(&d.prefix);
            name.append(infix);
            name.append(*reinterpret_cast<const ECBase::ECString *>(&d.suffix));
        }
        if (name.size() != 0)
        {
            MaterialParameterNames *names = MaterialParameterNames::Get();
            ECBase::ECString *key = static_cast<ECBase::ECString *>(names->GetName((unsigned int)d.parameterNameId));
            if (*key == L"lightmap")
            {
                SetTextureParameter(ECBase::ECString(L"mml_tLightmap"), name);
            }
            else
            {
                SetTextureParameter(*key, name);
            }
        }
    }
}

// FUNCTION: 0x004F64C0
void Graphics::MaterialObjectInstance::ApplyLightmapTexture(const wchar_t *name)
{
    ECBase::ECDynArray<MaterialTextureDeclaration> *decls = materialObject.Get()->GetDeclaredTextures();
    bool flag = g_graphics->f_c6;
    unsigned int count = decls->InlineSize();
    ECBase::ECString texName;
    MaterialParameterNames *names = MaterialParameterNames::Get();
    for (unsigned int i = 0; i < count; ++i)
    {
        MaterialTextureDeclaration &d = (*decls)[i];
        if (*static_cast<ECBase::ECString *>(names->GetName((unsigned int)d.parameterNameId)) !=
            &s_lightmapTextureParamName)
            continue;
        if (flag && wcscmp(name, L"") != 0)
        {
            texName.Assign(name);
        }
        else
        {
            texName = *static_cast<ECBase::ECString *>(names->GetName(d.defaultNameId));
        }
        if (texName.size() != 0)
        {
            MaterialParameterNames *names2 = MaterialParameterNames::Get();
            SetTextureParameter(*static_cast<ECBase::ECString *>(names2->GetName((unsigned int)d.parameterNameId)),
                                texName);
        }
        break;
    }
}

// Folded with Stub::GetAddress_0x4 (0x006EF100).
Multithreading::SynchSafePointer<Graphics::MaterialObject> *Graphics::MaterialObjectInstance::GetMaterialObjectHandle()
{
    return &materialObject;
}

namespace Graphics
{

// FUNCTION: 0x004F5E30
void MaterialObjectInstance::CopyParametersFrom(MaterialObjectInstance *source)
{
    typedef Map<unsigned int, void *> ProviderMap;
    typedef ProviderMap::Iterator ProviderIterator;

    {
        const TextureParameterMap &textures = source->textureParameters;
        struct
        {
            TextureParameterMap::const_iterator it;
            bool valid;
        } texture;
        if (textures.size())
        {
            texture.it = textures.begin();
            texture.valid = true;
            do
            {
                MaterialParameterNames *names = MaterialParameterNames::Get();
                const unsigned &key = texture.valid ? texture.it->first : source->textureParameters.defaultKey;
                void *name = names->GetName(key);
                SetTextureParameterFromHandle(
                    name, texture.valid ? const_cast<Multithreading::SynchSafePointer<int> *>(&texture.it->second)
                                        : &source->textureParameters.defaultValue.ptr);
                if (!texture.valid)
                    break;
                ++texture.it;
            } while (texture.it != static_cast<const TextureParameterMap &>(source->textureParameters).end() &&
                     texture.valid);
        }
    }

    {
        ProviderIterator cursor((ProviderIterator::UninitTag()));
        ProviderMap &values = source->vector4Providers;
        values.Begin(cursor);
        while (cursor.valid)
        {
            IParameterValueProvider<Math::VectorUA4f> *provider =
                static_cast<IParameterValueProvider<Math::VectorUA4f> *>(source->vector4Providers.Value(cursor));
            if (!provider->unk0C())
            {
                MaterialParameterNames *names = MaterialParameterNames::Get();
                void *name = names->GetName(source->vector4Providers.Key(cursor));
                Math::VectorUA4f value(provider->Get());
                SetParameter(*static_cast<const ECBase::ECString *>(name), value, false);
            }
            values.Next(cursor);
        }
    }

    {
        ProviderIterator cursor((ProviderIterator::UninitTag()));
        ProviderMap &values = source->vector4ArrayProviders;
        values.Begin(cursor);
        while (cursor.valid)
        {
            IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f> > *provider =
                static_cast<IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f> > *>(
                    source->vector4ArrayProviders.Value(cursor));
            if (!provider->unk0C())
            {
                MaterialParameterNames *names = MaterialParameterNames::Get();
                void *name = names->GetName(source->vector4ArrayProviders.Key(cursor));
                SetVector4ArrayParameter(name, provider->Get(), false);
            }
            values.Next(cursor);
        }
    }

    {
        ProviderIterator cursor((ProviderIterator::UninitTag()));
        ProviderMap &values = source->floatProviders;
        values.Begin(cursor);
        while (cursor.valid)
        {
            IParameterValueProvider<float> *provider =
                static_cast<IParameterValueProvider<float> *>(source->floatProviders.Value(cursor));
            if (!provider->unk0C())
            {
                MaterialParameterNames *names = MaterialParameterNames::Get();
                void *name = names->GetName(source->floatProviders.Key(cursor));
                SetFloatParameter(name, static_cast<float *>(provider->Get()), false);
            }
            values.Next(cursor);
        }
    }

    {
        ProviderIterator cursor((ProviderIterator::UninitTag()));
        ProviderMap &values = source->matrixProviders;
        values.Begin(cursor);
        while (cursor.valid)
        {
            IParameterValueProvider<Math::Matrix4x4f> *provider =
                static_cast<IParameterValueProvider<Math::Matrix4x4f> *>(source->matrixProviders.Value(cursor));
            if (!provider->unk0C())
            {
                MaterialParameterNames *names = MaterialParameterNames::Get();
                void *name = names->GetName(source->matrixProviders.Key(cursor));
                SetMatrixParameter(name, provider->Get(), false);
            }
            values.Next(cursor);
        }
    }
}
} // namespace Graphics

// FUNCTION: 0x004F3050
bool Graphics::MaterialObjectInstance::ProvideParameter(ParameterRequest *request, void *passBlock)
{
    // Pass bindings use MaterialParam slots 6 (kind) and 8 (SetValue).
    MaterialParam *parameter = reinterpret_cast<MaterialParam *>(request);
    unsigned int key = parameter->nameId;
    void *value = 0;
    unsigned int size = 0;
    switch (parameter->GetType())
    {
    case 0: {
        typedef Map<unsigned int, Multithreading::SynchSafePointer<int> > TextureValues;
        TextureValues &textures = reinterpret_cast<TextureValues &>(textureParameters);
        TextureValues::Iterator pos = textures.Find(key);
        if (pos.valid)
        {
            value = &textures.ValueOrDefault(pos);
            size = 8;
        }
        break;
    }
    case 2: {
        Map<unsigned int, void *>::Iterator pos = vector4Providers.TryFind(key);
        if (pos.valid)
        {
            value =
                static_cast<IParameterValueProvider<Math::VectorUA4f> *>(vector4Providers.ValueOrDefault(pos))->Get();
            size = 16;
        }
        break;
    }
    case 3: {
        Map<unsigned int, void *>::Iterator pos = vector4ArrayProviders.TryFind(key);
        if (pos.valid)
        {
            IParameterValueProvider<Vector4Array> *provider =
                static_cast<IParameterValueProvider<Vector4Array> *>(vector4ArrayProviders.ValueOrDefault(pos));
            Vector4Array *array = static_cast<Vector4Array *>(provider->Get());
            value = array->DataOrNull();
            size = array->InlineSize() * 16;
        }
        break;
    }
    case 1: {
        Map<unsigned int, void *>::Iterator pos = floatProviders.TryFind(key);
        if (pos.valid)
        {
            value = static_cast<IParameterValueProvider<float> *>(floatProviders.ValueOrDefault(pos))->Get();
            size = 4;
        }
        break;
    }
    case 5: {
        Map<unsigned int, void *>::Iterator pos = matrixProviders.TryFind(key);
        if (pos.valid)
        {
            value =
                static_cast<IParameterValueProvider<Math::Matrix4x4f> *>(matrixProviders.ValueOrDefault(pos))->Get();
            size = 64;
        }
        break;
    }
    }
    if (value)
    {
        parameter->SetValue(value, size, passBlock);
        return true;
    }
    return false;
}

ECBase::ECString Graphics::MaterialObjectInstance::s_lightmapTextureParamName(L"mml_tLightmap");
ECBase::ECString Graphics::MaterialObjectInstance::s_fallbackMaterialObjectName(L"Default_Miss02");
