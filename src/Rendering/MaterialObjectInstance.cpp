// MaterialObjectInstance.cpp: the original translation unit 0x004F2510..0x004F665F (tools/tu_map.py),
// functions in exe order (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialSemantic.h"
#include "Renderer/ShaderControlBooleans.h"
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
#include "Eclipse/IGraphicsInternal.h"
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"
#include "Math/Matrix4x4f.h"
#include "TexManager/TextureManager.h"
#include <wchar.h>
#include "MaterialObjectRef.h"
#include "Graphics/MaterialState.h"
#include "Graphics/MaterialStateOverride.h"
#include "Graphics/MaterialPassStateArray.h"
#include "FixedArray.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerListBase.h"
#include "Multithreading/SynchSafePointer.h"

#include "ResourceHandle.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/ObjectBlueprint.h"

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

template __declspec(noinline) void std::vector<Math::VectorUA4f>::resize(size_type);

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

template __declspec(noinline) bool std::vector<Graphics::MaterialTextureDeclaration>::empty() const;

// Built at startup (0x00ACEEA0..0x00ACEF00; atexit destructors 0x00AD58E0..0x00AD5910).
static ECBase::ECString s_transparentMaterialTag(L"Transparent");
static ECBase::ECString s_staticMaterialTag(L"Static");
static ECBase::ECString s_dynamicMaterialTag(L"Dynamic");
static ECBase::ECString s_emitterMaterialTag(L"Emitter");

// FUNCTION: 0x00ACEEA0 `dynamic initializer for 's_transparentMaterialTag''
// FUNCTION: 0x00AD58E0 `dynamic atexit destructor for 's_transparentMaterialTag''
// FUNCTION: 0x00ACEEC0 `dynamic initializer for 's_staticMaterialTag''
// FUNCTION: 0x00AD58F0 `dynamic atexit destructor for 's_staticMaterialTag''
// FUNCTION: 0x00ACEEE0 `dynamic initializer for 's_dynamicMaterialTag''
// FUNCTION: 0x00AD5900 `dynamic atexit destructor for 's_dynamicMaterialTag''
// FUNCTION: 0x00ACEF00 `dynamic initializer for 's_emitterMaterialTag''
// FUNCTION: 0x00AD5910 `dynamic atexit destructor for 's_emitterMaterialTag''

// FUNCTION: 0x00ACEF20 `dynamic initializer for 'Graphics::MaterialObjectInstance::s_lightmapTextureParamName''
// FUNCTION: 0x00AD5920 `dynamic atexit destructor for 'Graphics::MaterialObjectInstance::s_lightmapTextureParamName''
ECBase::ECString Graphics::MaterialObjectInstance::s_lightmapTextureParamName(L"mml_tLightmap");

// FUNCTION: 0x00ACEF40 `dynamic initializer for 'DAT_00c303a4''
// FUNCTION: 0x00AD5930 `dynamic atexit destructor for 'DAT_00c303a4''
ECBase::ECString DAT_00c303a4(L"mml_vLightmapOffsetAndScale");

int Graphics::MaterialObjectInstance::s_constructDestructCount;

extern Eclipse::IGraphicsInternal *g_graphics;

// FUNCTION: 0x00ACEF60 `dynamic initializer for 'Graphics::MaterialObjectInstance::s_fallbackMaterialObjectName''
// FUNCTION: 0x00AD5940 `dynamic atexit destructor for 'Graphics::MaterialObjectInstance::s_fallbackMaterialObjectName''
ECBase::ECString Graphics::MaterialObjectInstance::s_fallbackMaterialObjectName(L"Default_Miss02");

// Built at startup (0x00ACEF80; atexit destructor 0x00AD5990).
static Multithreading::SynchSafePointer<Graphics::MaterialObject> s_defaultMaterialObjectHandle(0);

// FUNCTION: 0x00ACEF80 `dynamic initializer for 's_defaultMaterialObjectHandle''
// FUNCTION: 0x00AD5990 `dynamic atexit destructor for 's_defaultMaterialObjectHandle''
// FUNCTION: 0x00ACEFA0 `dynamic initializer for 'ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::s_default''
// FUNCTION: 0x00AD5970 `dynamic atexit destructor for 'ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::s_default''
// FUNCTION: 0x00ACEFC0 `dynamic initializer for 'FixedArray<Graphics::MaterialPassStateArray::PassBinding>::s_default''
// FUNCTION: 0x00AD5980 `dynamic atexit destructor for 'FixedArray<Graphics::MaterialPassStateArray::PassBinding>::s_default''

// FUNCTION: 0x004F2510
unsigned long long Graphics::MaterialObjectInstance::GetCategories()
{
    if (this->semantic != 0)
        return this->semantic->GetCategories();
    return 0;
}

// FUNCTION: 0x004F2530
void Renderer::ShaderControlBooleans::GetData(void **outData, unsigned int *outSize)
{
    *outData = values;
    *outSize = 0x18;
}

// FUNCTION: 0x004F2550
void Renderer::ShaderControlBooleans::SetBoolean(unsigned int index, bool asFloat, bool value)
{
    if (asFloat)
    {
        float f;
        if (value)
        {
            f = 1.0f;
        }
        else
        {
            f = 0.0f;
        }
        *(float *)&values[index] = f;
        return;
    }
    values[index] = (value != false) ? 1u : 0u;
}

// FUNCTION: 0x004F25A0
void Graphics::MaterialStateOverride::SetInstance(MaterialObjectInstance *owner)
{
    instance = owner;
}

// FUNCTION: 0x004F25B0
unsigned char Graphics::MaterialStateOverride::IsIdle()
{
    return mode == 6;
}

// FUNCTION: 0x004F25C0 Graphics::MaterialObjectInstance::IParameterValueProvider<Math::VectorUA4f>::~IParameterValueProvider
template Graphics::MaterialObjectInstance::IParameterValueProvider<Math::VectorUA4f>::~IParameterValueProvider();

// FUNCTION: 0x004F25D0 Graphics::MaterialObjectInstance::IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f>>::~IParameterValueProvider
template Graphics::MaterialObjectInstance::IParameterValueProvider<
    ECBase::ECDynArray<Math::VectorUA4f> >::~IParameterValueProvider();

// FUNCTION: 0x004F26B0 Graphics::MaterialTextureDeclaration::MaterialTextureDeclaration

// FUNCTION: 0x004F2710
void *MaterialObjectRef::GetName()
{
    Graphics::MaterialObject *p =
        reinterpret_cast<Multithreading::SynchSafePointer<Graphics::MaterialObject> *>(&unk4)->Get();
    return const_cast<ECBase::ECString *>(&p->GetName());
}

// FUNCTION: 0x004F2720
void *MaterialObjectRef::GetShaderPointer()
{
    return reinterpret_cast<Multithreading::SynchSafePointer<Graphics::MaterialObject> *>(&unk4)
        ->Get()
        ->GetMaterialHandle();
}

// FUNCTION: 0x004F2730
void MaterialObjectRef::CallShaderSlot3()
{
    Graphics::MaterialObject *a =
        reinterpret_cast<Multithreading::SynchSafePointer<Graphics::MaterialObject> *>(&unk4)->Get();
    Multithreading::SynchSafePointer<Graphics::Material> *b = a->GetMaterialHandle();
    b->Get()->GetSerial();
}

// FUNCTION: 0x004F2750
bool MaterialObjectRef::SelectSemantic(void *name)
{
    Graphics::MaterialObject *a =
        reinterpret_cast<Multithreading::SynchSafePointer<Graphics::MaterialObject> *>(&unk4)->Get();
    Multithreading::SynchSafePointer<Graphics::Material> *b = a->GetMaterialHandle();
    void *r = b->Get()->FindSemanticByName(name);
    if (r != 0)
    {
        unkResult = r;
        return true;
    }
    return false;
}

// FUNCTION: 0x004F2790
void MaterialObjectRef::CallShaderSlot4()
{
    Graphics::MaterialObject *a =
        reinterpret_cast<Multithreading::SynchSafePointer<Graphics::MaterialObject> *>(&unk4)->Get();
    Multithreading::SynchSafePointer<Graphics::Material> *b = a->GetMaterialHandle();
    b->Get()->GetSemantics();
}

// FUNCTION: 0x004F27B0
Graphics::MaterialSemantic *Graphics::MaterialObjectInstance::FindSemantic(const ECBase::ECString &name)
{
    MaterialObject *a = materialObject.Get();
    Multithreading::SynchSafePointer<Graphics::Material> *b = a->GetMaterialHandle();
    return reinterpret_cast<Graphics::MaterialSemantic *>(
        b->Get()->FindSemanticByName(const_cast<ECBase::ECString *>(&name)));
}

// FUNCTION: 0x004F27D0
void *MaterialObjectRef::FindMaterialById(int id)
{
    Graphics::MaterialObject *a =
        reinterpret_cast<Multithreading::SynchSafePointer<Graphics::MaterialObject> *>(&unk4)->Get();
    Multithreading::SynchSafePointer<Graphics::Material> *b = a->GetMaterialHandle();
    return b->Get()->FindSemanticById(id);
}

// FUNCTION: 0x004F2800
bool MaterialObjectRef::IsValid() const
{
    return unk4 != 0;
}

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

// FUNCTION: 0x004F28A0 ECBase::ECDynArray<Math::VectorUA4f>::At
template void *ECBase::ECDynArray<Math::VectorUA4f>::At(unsigned int n);

// The providers' virtuals: each instance folds with a shared body in the exe (Get: Stub::GetDword_0x4
// 0x00A222A0 by reference, Stub::GetAddress_0x4 0x006EF100 or Stub::GetAddress_0x10 0x00818630 by value;
// Set by reference: Stub::SetDword_0x4 0x00837BF0; unk0C: return true 0x004137C0 by reference, return false
// 0x005C5E80 by value). The by-value Sets are their own functions below.
template <class T, class A> void *MaterialInstance::ParameterValueProvider<T, A>::Get()
{
    return access.Get();
}

template <class T, class A> void MaterialInstance::ParameterValueProvider<T, A>::Set(const T *value)
{
    access.Set(value);
}

template <class T, class A> bool MaterialInstance::ParameterValueProvider<T, A>::IsReference()
{
    return A::IsReference();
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
        if ((*semantics)[i]->GetId() == affinity)
            return true;
    }
    return false;
}

// FUNCTION: 0x004F2C50
void Graphics::MaterialObjectInstance::VisitResources(Graphics::MemoryFootprintTally *sink)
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

// FUNCTION: 0x004F2EC0 ECBase::ECDynArray<Math::VectorUA4f>::DataOrNull
template Math::VectorUA4f *ECBase::ECDynArray<Math::VectorUA4f>::DataOrNull();

#pragma inline_depth()

// FUNCTION: 0x004F2F90 std::vector<Math::VectorUA4f>::clear
template void std::vector<Math::VectorUA4f>::clear();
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

// Folded with folded get address 0x4 (0x006EF100).
Multithreading::SynchSafePointer<Graphics::MaterialObject> *Graphics::MaterialObjectInstance::GetMaterialObjectHandle()
{
    return &materialObject;
}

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

// From src/Rendering/0x004F3200_Graphics_MaterialStateOverride_End.cpp
// FUNCTION: 0x004F3200
void Graphics::MaterialStateOverride::End()
{
    mode = 6;
    dirty = 0;
    if (opacityValue == 0)
    {
        static ECBase::ECString s_opacityMultiplierName(L"mml_fOpacityMultiplier");
        opacityValue = instance->GetFloatParameter(&s_opacityMultiplierName);
    }
    if (opacityValue != 0)
    {
        *opacityValue = 1.0f;
    }
}

// From src/Rendering/0x004F32A0_Graphics_MaterialStateOverride_ApplyToPass.cpp
// FUNCTION: 0x004F32A0
void Graphics::MaterialStateOverride::ApplyToPass(MaterialPassStateArray::PassBinding *entry)
{
    unsigned count = states.size();
    DeviceStatePair *p = states.Begin();
    for (unsigned i = 0; i < count; ++i)
    {
        DeviceStatePair *d = entry->states.Get()->FindDeviceState(p[i].first);
        if (d)
        {
            d->second = p[i].second;
        }
        else
        {
            entry->states.Get()->AddDeviceStatePair(&p[i]);
        }
    }
}

// FUNCTION: 0x004F3330 Graphics::MaterialPassStateArray::PassBinding::~PassBinding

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

// FUNCTION: 0x004F33D0 std::vector<Math::VectorUA4f>::operator=
template std::vector<Math::VectorUA4f> &std::vector<Math::VectorUA4f>::operator=(const std::vector<Math::VectorUA4f> &);
// From src/Rendering/0x004F3500_Graphics_MaterialPassStateArray_Clear.cpp
// FUNCTION: 0x004F3500
void Graphics::MaterialPassStateArray::Clear()
{
    if (this->data)
    {
        delete[] this->data;
    }
    this->data = 0;
    this->count = 0;
}

// FUNCTION: 0x004F3540 std::vector<Graphics::DeviceStatePair>::operator=

// FUNCTION: 0x004F3720 ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray
template ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray(const ECDynArray &);
// FUNCTION: 0x004F3780
Graphics::MaterialPassStateArray::~MaterialPassStateArray()
{
    Clear();
}

// From
// src/Rendering/0x004F3790_Graphics_MaterialStateOverride_MaterialStateOverride.cpp
// FUNCTION: 0x004F3790
Graphics::MaterialStateOverride::~MaterialStateOverride()
{
}

// FUNCTION: 0x004F3B40 ECBase::ECDynArray<Graphics::DeviceStatePair>::ECDynArray

// FUNCTION: 0x004F3BA0 ECBase::ECDynArray<Graphics::DeviceStatePair>::Clear
// FUNCTION: 0x004F3C80 Graphics::MaterialObjectInstance::ParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f>, Graphics::MaterialObjectInstance::ParameterAccessByValue<ECBase::ECDynArray<Math::VectorUA4f> > >::ParameterValueProvider
template <>
__declspec(noinline) MaterialInstance::ParameterValueProvider<
    Vector4Array, MaterialInstance::ParameterAccessByValue<Vector4Array> >::ParameterValueProvider(const void *src)
    : access(src)
{
}

// FUNCTION: 0x004F3CE0 ECBase::ECDynArray<Math::VectorUA4f>::operator=
template ECBase::ECDynArray<Math::VectorUA4f> &ECBase::ECDynArray<Math::VectorUA4f>::operator=(const ECDynArray &);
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

// From src/Rendering/0x004F4380_Graphics_MaterialStateOverride_AddState.cpp
// FUNCTION: 0x004F4380
void Graphics::MaterialStateOverride::AddState(int state, int value)
{
    DeviceStatePair p;
    p.first = state;
    p.second = value;
    states.push_back(p);
    builtForTechnique = 0;
}

// From src/Rendering/0x004F43C0_Graphics_MaterialStateOverride_SetOpacity.cpp
// FUNCTION: 0x004F43C0
void Graphics::MaterialStateOverride::SetOpacity(float opacity)
{
    if (opacityValue == 0)
    {
        static ECBase::ECString s_opacityMultiplierName(L"mml_fOpacityMultiplier");
        opacityValue = instance->GetFloatParameter(&s_opacityMultiplierName);
        if (opacityValue == 0)
        {
            instance->SetFloatParameter(&s_opacityMultiplierName, &opacity, false);
            opacityValue = instance->GetFloatParameter(&s_opacityMultiplierName);
            return;
        }
    }
    *opacityValue = opacity;
}

// From src/Rendering/0x004F44A0_Graphics_MaterialStateOverride_ClearStates.cpp
// FUNCTION: 0x004F44A0
void Graphics::MaterialStateOverride::ClearStates()
{
    states.Clear(false);
    builtForTechnique = 0;
}

// From src/Rendering/0x004F44C0_Graphics_MaterialStateOverride_Reset.cpp
// FUNCTION: 0x004F44C0
void Graphics::MaterialStateOverride::Reset(int m)
{
    ClearStates();
    mode = m;
    dirty = 0;
}

// From
// src/Core/0x004F45B0_Multithreading_SynchSafePointerListBase_AddHolder.cpp
// FUNCTION: 0x004F45B0
void Multithreading::SynchSafePointerListBase::AddHolder(const void *id, bool flag) const
{
    ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    holders.push_back((Multithreading::SynchSafePointer<void> *)id);
    if (strongCount == 0)
    {
        if (flag)
            goto done;
        SynchSafeDeleteQueue::Get()->Remove(const_cast<SynchSafePointerListBase *>(this));
    }
    else if (flag)
    {
        goto done;
    }
    ++strongCount;
done:
    lock.Unlock();
}

// From
// src/Rendering/0x004F4670_Graphics_MaterialObjectInstance_CreateVector4ArrayProvider.cpp
// FUNCTION: 0x004F4670
void *Graphics::MaterialObjectInstance::CreateVector4ArrayProvider(ECBase::ECDynArray<Math::VectorUA4f> *value,
                                                                   bool byReference)
{
    if (byReference)
        return new ParameterValueProvider<Vector4Array, ParameterAccessByReference<Vector4Array> >(value);
    return new ParameterValueProvider<Vector4Array, ParameterAccessByValue<Vector4Array> >(value);
}

// SynchSafePointer<T>::operator=: one body for every T whose virtual
// SynchSafePointerListBase sits behind the target's vbtable at +4 (the linker
// folds the instantiations); defined here for its first user,
// FBTextureResource's texture.
// FUNCTION: 0x004F4710
template <class T>
inline __declspec(noinline) Multithreading::SynchSafePointer<T> &Multithreading::SynchSafePointer<T>::operator=(
    const SynchSafePointer &other)
{
    if (target != other.target)
    {
        if (target != 0)
            target->Remove(reinterpret_cast<unsigned int>(this), weak);
        target = other.target;
        weak = other.weak;
        if (target != 0)
            static_cast<const T *>(target)->AddHolder(this, weak);
    }
    return *this;
}
template Multithreading::SynchSafePointer<Graphics::Texture> &Multithreading::SynchSafePointer<
    Graphics::Texture>::operator=(const Multithreading::SynchSafePointer<Graphics::Texture> &);
template Multithreading::SynchSafePointer<GraphicsStructures::Mesh> &Multithreading::SynchSafePointer<
    GraphicsStructures::Mesh>::operator=(const Multithreading::SynchSafePointer<GraphicsStructures::Mesh> &);
template Multithreading::SynchSafePointer<GraphicsStructures::Morph> &Multithreading::SynchSafePointer<
    GraphicsStructures::Morph>::operator=(const Multithreading::SynchSafePointer<GraphicsStructures::Morph> &);
template Multithreading::SynchSafePointer<Graphics::MaterialState> &Multithreading::SynchSafePointer<
    Graphics::MaterialState>::operator=(const Multithreading::SynchSafePointer<Graphics::MaterialState> &);
// Object.cpp fills a vector of blueprint pointers (std::_Fill) with it.
template Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> &Multithreading::
    SynchSafePointer<GraphicsStructures::ObjectBlueprint>::operator=(
        const Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> &);

// folded in the exe with Stub::GetDword_0x0 (0x004621C0)
void *ResourceHandle::GetDword_0x0()
{
    return target;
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

// From src/Rendering/0x004F4900_Graphics_SetMaterialOpacity.cpp
// FUNCTION: 0x004F4900
bool Graphics::MaterialStateOverride::SetMaterialOpacity(int id, float opacity)
{
    if (id == mode)
    {
        if (opacity >= 0.0f)
            SetOpacity(opacity);
        dirty = true;
        return true;
    }
    return false;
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

typedef Map<unsigned int, void *>::Tree ProviderMapTree;
template __declspec(noinline) void ProviderMapTree::_Mybase::_Erase(ProviderMapTree::_Nodeptr);

template <> void Map<unsigned int, void *>::DeleteValues()
{
    for (Tree::iterator it = entries.begin(); it != entries.end(); ++it)
        delete static_cast<Graphics::MaterialObjectInstance::IParameterValueProvider<float> *>(it->second);
    entries.clear();
}

// From
// src/Rendering/0x004F4A60_Graphics_MaterialObjectInstance_ClearParameters.cpp
// FUNCTION: 0x004F4A60
void Graphics::MaterialObjectInstance::ClearParameters()
{
    textureParameters.clear();
    vector4Providers.DeleteValues();
    vector4ArrayProviders.DeleteValues();
    floatProviders.DeleteValues();
    matrixProviders.DeleteValues();
}

// FUNCTION: 0x004F4AC0
bool Graphics::MaterialObjectInstance::RenderPasses(void *p1, void *p2, int instanceCount, MaterialPass *pass,
                                                    unsigned int index)
{
    if (!flag10)
        return Render(p1, p2, instanceCount);

    PreparePassBlock(pass, index);
    ApplyPassParameters(pass, index);
    MaterialParameterBlock *block = passBlocks[index];
    bool result = pass->Apply(p1, p2, instanceCount, block, false);
    if (!result)
    {
        MaterialObjectManager *manager = MaterialObjectManager::Get();
        MaterialObjectManager::Handle fallback = manager->GetObject(&s_fallbackMaterialObjectName);
        SetMaterialObject(&fallback);
        flag10 = result;
    }
    return result;
}

// FUNCTION: 0x004F4BC0 Graphics::MaterialPassStateArray::PassBinding::PassBinding

// From
// src/Rendering/0x004F4C20_Graphics_MaterialPassStateArray_MaterialPassStateArray.cpp
// FUNCTION: 0x004F4C20
Graphics::MaterialPassStateArray::MaterialPassStateArray(unsigned int count)
{
    this->data = 0;
    this->count = count;
    if (count > 0)
    {
        this->data = new Graphics::MaterialPassStateArray::PassBinding[count];
    }
}

// folded in the exe with SmartData::Attribute::Get (0x0053CC40)
Graphics::MaterialSemantic *Graphics::MaterialObjectInstance::GetSemantic() const
{
    return semantic;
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
// src/Rendering/0x004F4D20_Graphics_MaterialStateOverride_MaterialStateOverride.cpp
// FUNCTION: 0x004F4D20
Graphics::MaterialStateOverride::MaterialStateOverride()
    : mode(6), states(0), builtForTechnique(0), instance(0), dirty(0), hasOpacityOverride(0), passBindings(0)
{
    opacityValue = 0;
}

// FUNCTION: 0x004F4D90
Graphics::TextureParameterMap::TextureParameterMap(Multithreading::SynchSafePointer<int> handle_object)
{
    *reinterpret_cast<Multithreading::SynchSafePointer<Graphics::Texture> *>(&defaultValue.ptr) =
        *reinterpret_cast<const Multithreading::SynchSafePointer<Graphics::Texture> *>(&handle_object);
}

// FUNCTION: 0x004F4E30
Graphics::TextureParameterMap::~TextureParameterMap()
{
}

// From src/Rendering/0x004F4F70_Graphics_MaterialPassStateArray_Resize.cpp
// FUNCTION: 0x004F4F70
void Graphics::MaterialPassStateArray::Resize(unsigned int count)
{
    Graphics::MaterialPassStateArray::PassBinding *ptr = 0;
    if (count > 0)
    {
        ptr = new Graphics::MaterialPassStateArray::PassBinding[count];
        unsigned int n = this->count;
        if (count < n)
        {
            n = count;
        }
        for (unsigned int i = 0; i < n; ++i)
        {
            Graphics::MaterialPassStateArray::PassBinding *src = this->data;
            Graphics::MaterialPassStateArray::PassBinding *s = &src[i];
            ptr[i].pass = s->pass;
            ptr[i].states = s->states;
        }
        if (this->data)
        {
            delete[] this->data;
        }
        this->count = count;
        this->data = ptr;
    }
    else
    {
        this->Clear();
    }
}

// From
// src/Rendering/0x004F5080_Graphics_MaterialObjectInstance_MaterialObjectInstance.cpp
// FUNCTION: 0x004F5080
Graphics::MaterialObjectInstance::MaterialObjectInstance(const void *material_object)
    : materialObject(0), semantic(0), flag10(1), passBlocks(0), inst44(0), unk48(0),
      textureParameters(Multithreading::SynchSafePointer<int>(0))
{
    SetMaterialObject((void *)material_object);
    stateOverride.SetInstance(this);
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

// From src/Rendering/0x004F53F0_Graphics_MaterialStateOverride_Rebuild.cpp
// FUNCTION: 0x004F53F0
void Graphics::MaterialStateOverride::Rebuild()
{
    if (instance && StatesSize())
    {
        MaterialSemantic *sem = instance->GetSemantic();
        builtForTechnique = sem;
        if (sem)
        {
            MaterialTechnique *tech = (MaterialTechnique *)sem->GetTechnique();
            ECBase::ECDynArray<MaterialPass *> *list = tech->GetPasses();
            unsigned int count = list->size();
            MaterialPass **pv = list->DataOrNull();
            if (count > 1)
            {
                count = 1;
            }
            MaterialPassStateArray *pb = &passBindings;
            ((MaterialPassStateArray *)pb)->Clear();
            pb->Resize(count);
            {
                for (unsigned int i = 0; i < count; i = i + 1)
                {
                    MaterialPassStateArray::PassBinding *e =
                        (i >= pb->count) ? &FixedArray<MaterialPassStateArray::PassBinding>::s_default : &pb->data[i];
                    e->pass = (int)pv[i];
                    Multithreading::SynchSafePointer<MaterialState> *r = pv[i]->GetStateBlockRef();
                    if (r->target != 0)
                    {
                        MaterialPassStateArray::PassBinding *e2 =
                            (i >= pb->count) ? &FixedArray<MaterialPassStateArray::PassBinding>::s_default
                                             : &pb->data[i];
                        r->Get()->Clone(&e2->states);
                        MaterialPassStateArray::PassBinding *e3 =
                            (i >= pb->count) ? &FixedArray<MaterialPassStateArray::PassBinding>::s_default
                                             : &pb->data[i];
                        ApplyToPass(e3);
                    }
                }
            }
        }
    }
}

// From src/Rendering/0x004F5720_Graphics_MaterialStateOverride_Apply.cpp
// FUNCTION: 0x004F5720
void Graphics::MaterialStateOverride::Apply()
{
    if (instance != 0 && dirty != 0)
    {
        if (builtForTechnique != instance->GetSemantic())
        {
            Rebuild();
            if (builtForTechnique == 0)
            {
                return;
            }
        }
        unsigned n = passBindings.count;
        void *base = passBindings.GetDword_0x0();
        _ReadWriteBarrier();
        if (n > 0)
        {
            unsigned *p = (unsigned *)base;
            do
            {
                ((MaterialPass *)*p)->SetStateOverride(p + 1);
                p = p + 3;
                n = n - 1;
            } while (n != 0);
        }
        hasOpacityOverride = 1;
    }
}

// From src/Rendering/0x004F5840_Graphics_MaterialObjectInstance_Render.cpp
// FUNCTION: 0x004F5840
bool Graphics::MaterialObjectInstance::Render(void *p1, void *p2, int instanceCount)
{
    unsigned int index = 0;
    if (inst44 != 0)
    {
        bool r = inst44->Render(p1, p2, instanceCount);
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
        if (stateOverride.hasOpacityOverride != 0)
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
        ECBase::ECDynArray<MaterialPass *> *passes = technique->GetPasses();
        MaterialPass **first = passes->DataOrNull();
        ECBase::ECDynArray<MaterialPass *> *array = passes;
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
                if (!pass->Apply(p1, p2, instanceCount, block, force))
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
    *reinterpret_cast<Multithreading::SynchSafePointer<Graphics::Texture> *>(&slot) = texture;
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
        *reinterpret_cast<Multithreading::SynchSafePointer<Graphics::Texture> *>(&slot) =
            *reinterpret_cast<const Multithreading::SynchSafePointer<Graphics::Texture> *>(texture);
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
            if (!provider->IsReference())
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
            if (!provider->IsReference())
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
            if (!provider->IsReference())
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
            if (!provider->IsReference())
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

// folded in the exe with Stub::GetAddress_0x4 (0x006EF100)
__declspec(noinline) Multithreading::SynchSafePointer<Graphics::MaterialObject> *Graphics::MaterialObjectInstance::
    GetMaterialObject()
{
    return &materialObject;
}

// folded in the exe with Stub::GetDword_0x0 (0x004621C0)
void *Graphics::MaterialPassStateArray::GetDword_0x0()
{
    return data;
}
