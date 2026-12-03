// The original translation unit of the object 0x004F5080..0x004F6660 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

// The declarations' out-of-range element (destroyed by 0x00491460, the folded ~MaterialTextureDeclaration, which no
// unit defines under its name): instantiated where that destructor is defined.
extern template Graphics::MaterialTextureDeclaration
    ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::s_default;

extern ECBase::ECString DAT_00c303a4;

template __declspec(noinline) void Map<unsigned int, void *>::Tree::_Mybase::clear();

template __declspec(noinline) __declspec(nothrow) void std::vector<Graphics::MaterialParameterBlock *>::_Tidy();

template <> inline ECBase::ECDynArray<Graphics::MaterialParameterBlock *>::~ECDynArray()
{
}

extern Eclipse::IGraphicsInternal *g_graphics;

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

#pragma inline_depth()
#include "Graphics/MaterialState.h"
#include "Graphics/MaterialStateOverride.h"

// From src/Rendering/0x004F25B0_Graphics_MaterialStateOverride_IsIdle.cpp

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
            std::vector<MaterialPass *> *list = tech->GetPasses();
            unsigned int count = list->size();
            typedef MaterialPass **(std::vector<MaterialPass *>::*FirstFn)();
            MaterialPass **pv =
                (list->*reinterpret_cast<FirstFn>(
                            static_cast<std::vector<MaterialPass *>::iterator (std::vector<MaterialPass *>::*)()>(
                                &std::vector<MaterialPass *>::begin)))();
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
                    MaterialPassStateArray::PassBinding *e = (i >= pb->count) ? &s_defaultEntry : &pb->data[i];
                    e->pass = (int)pv[i];
                    Multithreading::SynchSafePointer<MaterialState> *r = pv[i]->GetStateBlockRef();
                    if (r->target != 0)
                    {
                        MaterialPassStateArray::PassBinding *e2 = (i >= pb->count) ? &s_defaultEntry : &pb->data[i];
                        r->Get()->Clone(&e2->states);
                        MaterialPassStateArray::PassBinding *e3 = (i >= pb->count) ? &s_defaultEntry : &pb->data[i];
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

void Graphics::MaterialStateOverride::SetInstance(MaterialObjectInstance *owner)
{
    instance = owner;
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
