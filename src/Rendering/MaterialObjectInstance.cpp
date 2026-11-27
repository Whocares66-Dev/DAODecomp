#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/Texture.h"
#include <intrin.h>
#include "std/_Tree/const_iterator.h"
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
#include <wchar.h>

template <>
Graphics::MaterialObjectInstance::ParameterValueProvider<Math::VectorUA4f,
    Graphics::MaterialObjectInstance::ParameterAccessByValue<Math::VectorUA4f> >::ParameterValueProvider(const void*
        src);

typedef ECBase::ECDynArray<Math::VectorUA4f> Vector4Array;

template <>
Graphics::MaterialObjectInstance::ParameterValueProvider<Vector4Array,
    Graphics::MaterialObjectInstance::ParameterAccessByValue<Vector4Array> >::ParameterValueProvider(const void* src);

namespace Math {
struct Matrix4x4f;
}


namespace Math {
class VectorUA4f;
}


namespace TexManager {
class TextureManager
{
public:
    Multithreading::SynchSafePointer<int> Load(const void* name, int flags, unsigned char allowAsync);
    static TextureManager* Get();
};
}


#pragma intrinsic(_ReadWriteBarrier)

namespace Graphics {
__forceinline bool AdvanceShaderInstance(MaterialObjectInstance*& p)
{
    MaterialObjectInstance* n = p->inst44;
    if (!n)
        return false;
    p = n;
    return true;
}
}


template <> bool std::vector<Graphics::MaterialTextureDeclaration>::empty() const;

template <> void DAO_WStringMultimapTree::const_iterator::_Inc();

template <> void std::map<unsigned int, void*>::_Mybase::const_iterator::_Inc();

struct DAO_WStringMultimapTreeAccess : DAO_WStringMultimapTree {
    using DAO_WStringMultimapTree::_Nodeptr;
};

typedef std::map<unsigned int, void*> ProviderMap;

struct ProviderTreeAccess : ProviderMap {
    using ProviderMap::_Myhead;
    using ProviderMap::_Mysize;
};

struct ScanIterator : DAO_WStringMultimapTree::const_iterator {
    using DAO_WStringMultimapTree::const_iterator::_Ptr;
    __forceinline ScanIterator() { }
    __forceinline ScanIterator(void* node, const std::_Container_base* owner)
    {
        _Ptr = (_NodePointer)node;
        _ReadWriteBarrier();
        _Mycont = owner;
    }

private:
    typedef DAO_WStringMultimapTreeAccess::_Nodeptr _NodePointer;
};

struct ProviderIterator : ProviderMap::const_iterator {
    using ProviderMap::const_iterator::_Ptr;
};

void __cdecl _invalid_parameter_noinfo();

extern int DAT_00c303a4;

template <> void Map<unsigned int, void*>::Tree::_Mybase::clear();

int Graphics::MaterialObjectInstance::s_constructDestructCount;

template <> __declspec(nothrow) void std::vector<Graphics::MaterialParameterBlock*>::_Tidy();

template <> inline ECBase::ECDynArray<Graphics::MaterialParameterBlock*>::~ECDynArray() { }

template <> __declspec(nothrow) void std::vector<Graphics::MaterialParameterBlock::Range>::_Tidy();

template <> std::vector<Graphics::MaterialPass*>::iterator std::vector<Graphics::MaterialPass*>::begin();

template<> void std::vector<Math::VectorUA4f>::resize(unsigned int n);

extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x0046F6D0
void* Graphics::MaterialObjectInstance::ResolveShader()
{
    MaterialObjectInstance* p = this;
    while (AdvanceShaderInstance(p)) { }
    if (p->semanticOverride.first)
        return (void*)p->semanticOverride.first->GetTechnique();
    return (void*)p->semantic->GetTechnique();
}

// From src/Rendering/0x004F2510_Graphics_MaterialObjectInstance_GetCategories.cpp
// FUNCTION: 0x004F2510
unsigned long long Graphics::MaterialObjectInstance::GetCategories()
{
    if (this->semantic != 0)
        return this->semantic->GetCategories();
    return 0;
}

// From src/Rendering/0x004F2810_Graphics_MaterialObjectInstance_SetSemanticOverride.cpp
// FUNCTION: 0x004F2810
void Graphics::MaterialObjectInstance::SetSemanticOverride(void* mat, int clear)
{
    MaterialSemantic* s;
    int c;
    if (mat == 0) {
        c = 0;
        s = 0;
    } else {
        c = clear;
        s = (MaterialSemantic*)mat;
    }
    semanticOverride.second = c;
    semanticOverride.first = s;
}

// From src/Rendering/0x004F2830_Graphics_MaterialObjectInstance_SetInstanceOverride.cpp
// FUNCTION: 0x004F2830
void Graphics::MaterialObjectInstance::SetInstanceOverride(void* instance, int clearAfterRender)
{
    MaterialObjectInstance* p;
    int c;
    if (instance == 0) {
        c = 0;
        p = (MaterialObjectInstance*)instance;
    } else {
        c = clearAfterRender;
        p = (MaterialObjectInstance*)instance;
    }
    unk48 = c;
    inst44 = p;
}

// From src/Rendering/0x004F2990_Graphics_MaterialObjectInstance_HasTextureParameters.cpp
// FUNCTION: 0x004F2990
bool Graphics::MaterialObjectInstance::HasTextureParameters()
{
    return !materialObject.Get()->GetDeclaredTextures()->empty();
}

// From src/Rendering/0x004F29B0_Graphics_MaterialObjectInstance_CreateVector4Provider.cpp
// FUNCTION: 0x004F29B0
void* __stdcall Graphics::MaterialObjectInstance::CreateVector4Provider(void* value, bool byReference)
{
    if (byReference)
        return new ParameterValueProvider<Math::VectorUA4f, ParameterAccessByReference<Math::VectorUA4f> >(value);
    return new ParameterValueProvider<Math::VectorUA4f, ParameterAccessByValue<Math::VectorUA4f> >(value);
}

// From src/Rendering/0x004F2A50_Graphics_MaterialObjectInstance_CreateMatrixProvider.cpp
// FUNCTION: 0x004F2A50
void* Graphics::MaterialObjectInstance::CreateMatrixProvider(void* value, bool byReference)
{
    if (byReference)
        return new ParameterValueProvider<Math::Matrix4x4f, ParameterAccessByReference<Math::Matrix4x4f> >(value);
    return new ParameterValueProvider<Math::Matrix4x4f, ParameterAccessByValue<Math::Matrix4x4f> >(value);
}

// From src/Rendering/0x004F2C50_Graphics_MaterialObjectInstance_VisitResources.cpp
// FUNCTION: 0x004F2C50
void Graphics::MaterialObjectInstance::VisitResources(void* sink)
{
    if (materialObject.target)
        materialObject.Get()->CollectResourceFootprint(sink);
    if (semantic)
        semantic->NotifyPasses(sink);
    if (semanticOverride.first)
        semanticOverride.first->NotifyPasses(sink);
    MaterialObjectInstance* instance = inst44;
    if (instance)
        instance->VisitResources(sink);
    // the texture map walked as Map<unsigned int,RefHandle>'s Begin/Value/Next do it, inline, with an iterator whose
    // valid byte is left unset until the walk starts
    typedef std::map<unsigned int, Multithreading::SynchSafePointer<int> > Tree;
    struct {
        Tree::const_iterator it;
        bool valid;
    } i;
    const Tree* map = &textureParameters;
    if (map->size()) {
        i.it = map->begin();
        i.valid = true;
        do {
            if ((i.valid ? const_cast<Multithreading::SynchSafePointer<int>&>(i.it->second)
                         : textureParameters.defaultValue.ptr)
                    .target) {
                Texture* texture = (Texture*)(i.valid ? const_cast<Multithreading::SynchSafePointer<int>&>(i.it->second)
                                                      : textureParameters.defaultValue.ptr)
                                       .Get();
                texture->CollectResourceFootprint((int)sink);
            }
            if (!i.valid)
                break;
            ++i.it;
        } while (i.it != static_cast<const Tree&>(textureParameters).end() && i.valid);
    }
}

// From src/Rendering/0x004F2D80_Graphics_MaterialObjectInstance_GetMemoryFootprint.cpp
// FUNCTION: 0x004F2D80
void Graphics::MaterialObjectInstance::GetMemoryFootprint(int* systemBytes, int* otherBytes)
{
    struct Scan {
        ScanIterator it;
        bool ok;
    } s;
    ProviderTreeAccess* m;
    *systemBytes = 0;
    *otherBytes = 0;
    *systemBytes += 0xe0;
    s.it._Mycont = 0;
    s.it._Ptr = 0;
    m = (ProviderTreeAccess*)&this->textureParameters;
    if (m->_Mysize != 0) {
        s.it = ScanIterator(*(void**)m->_Myhead, m);
        s.ok = true;
        do {
            *systemBytes += 4;
            if (s.ok == false)
                break;
            s.it._Inc();
            void* h = m->_Myhead;
            if (s.it._Mycont == 0 || s.it._Mycont != m)
                _invalid_parameter_noinfo();
            if ((void*)s.it._Ptr == h)
                break;
        } while (s.ok != false);
    }
    s.it._Mycont = 0;
    s.it._Ptr = 0;
    m = (ProviderTreeAccess*)&this->vector4Providers;
    if (m->_Mysize != 0) {
        s.it = ScanIterator(*(void**)m->_Myhead, m);
        s.ok = true;
        do {
            *systemBytes += 0x14;
            if (s.ok == false)
                break;
            ((ProviderIterator*)&s.it)->_Inc();
            void* h = m->_Myhead;
            if (s.it._Mycont == 0 || s.it._Mycont != m)
                _invalid_parameter_noinfo();
            if ((void*)s.it._Ptr == h)
                break;
        } while (s.ok != false);
    }
    s.it._Mycont = 0;
    s.it._Ptr = 0;
    m = (ProviderTreeAccess*)&this->floatProviders;
    if (m->_Mysize != 0) {
        void* head = m->_Myhead;
        _ReadWriteBarrier();
        s.it._Ptr = (DAO_WStringMultimapTreeAccess::_Nodeptr) * (void**)head;
        _ReadWriteBarrier();
        s.it._Mycont = m;
        s.ok = true;
        do {
            *systemBytes += 8;
            if (s.ok == false)
                break;
            ((ProviderIterator*)&s.it)->_Inc();
            void* h = m->_Myhead;
            if (s.it._Mycont == 0 || s.it._Mycont != m)
                _invalid_parameter_noinfo();
            if ((void*)s.it._Ptr == h)
                break;
        } while (s.ok != false);
    }
}

// From src/Rendering/0x004F2FD0_Graphics_MaterialObjectInstance_GetFloatParameter.cpp
// FUNCTION: 0x004F2FD0
float* Graphics::MaterialObjectInstance::GetFloatParameter(void* name)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    if (floatProviders.entries.find(id) != floatProviders.entries.end())
        return (float*)static_cast<IParameterValueProvider<float>*>(floatProviders.FindValue(id))->Get();
    return 0;
}

// From src/Rendering/0x004F3340_Graphics_MaterialObjectInstance_ApplyPassParameters.cpp
// FUNCTION: 0x004F3340
void Graphics::MaterialObjectInstance::ApplyPassParameters(MaterialPass* pass, unsigned int index)
{
    if (flag10) {
        MaterialParameterBlock* block = passBlocks[index];
        ParameterRequest** cur;
        ParameterRequest** end;
        pass->parameterRequests.GetRange(&cur, &end);
        for (; cur < end; ++cur) {
            ParameterRequest* request = *cur;
            if (!ProvideParameter(request, block))
                materialObject.Get()->ProvideParameter(request, block);
        }
    }
}

// From src/Rendering/0x004F3E40_Graphics_MaterialObjectInstance_RemoveVector4ArrayParameter.cpp
// FUNCTION: 0x004F3E40
void Graphics::MaterialObjectInstance::RemoveVector4ArrayParameter(void* name)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, void*>::Tree& m = vector4ArrayProviders.entries;
    if (m.find(id) != m.end()) {
        delete static_cast<IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f> >*>(m[id]);
        m.erase(id);
    }
}

// From src/Rendering/0x004F3FE0_Graphics_MaterialObjectInstance_SetFloatParameter.cpp
// FUNCTION: 0x004F3FE0
void Graphics::MaterialObjectInstance::SetFloatParameter(void* name, float* value, bool byReference)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    Map<unsigned int, void*>::Tree& m = floatProviders.entries;
    if (m.find(id) != m.end()) {
        static_cast<IParameterValueProvider<float>*>(m[id])->Set(value);
        return;
    }
    void* p;
    if (byReference)
        p = new ParameterValueProvider<float, ParameterAccessByReference<float> >(value);
    else
        p = new ParameterValueProvider<float, ParameterAccessByValue<float> >(value);
    m[id] = p;
}

// From src/Rendering/0x004F40B0_Graphics_MaterialObjectInstance_SetMatrixParameter.cpp
// FUNCTION: 0x004F40B0
void Graphics::MaterialObjectInstance::SetMatrixParameter(void* name, const void* value, bool byReference)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    Map<unsigned int, void*>::Tree& m = matrixProviders.entries;
    if (m.find(id) != m.end()) {
        static_cast<IParameterValueProvider<Math::Matrix4x4f>*>(m[id])->Set((const Math::Matrix4x4f*)value);
        return;
    }
    void* provider = CreateMatrixProvider(const_cast<void*>(value), byReference);
    m[id] = provider;
}

// From src/Rendering/0x004F41D0_Graphics_MaterialObjectInstance_GetVector4ArrayParameter.cpp
// FUNCTION: 0x004F41D0
void* Graphics::MaterialObjectInstance::GetVector4ArrayParameter(void* name)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, void*>::Tree& m = vector4ArrayProviders.entries;
    if (m.find(id) != m.end())
        return static_cast<IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f> >*>(m[id])->Get();
    return 0;
}

// From src/Rendering/0x004F4250_Graphics_MaterialObjectInstance_PreparePassBlock.cpp
// FUNCTION: 0x004F4250
void Graphics::MaterialObjectInstance::PreparePassBlock(MaterialPass* pass, unsigned int index)
{
    while (!(index < passBlocks.InlineSize())) {
        MaterialParameterBlock* block = new MaterialParameterBlock();
        passBlocks.push_back(block);
    }
    MaterialParameterBlock* pb = passBlocks[index];
    if (pb->owner != pass)
        pass->InitParameterBlock(pb);
    else
        pb->Allocate(pass->registers);
}

// From src/Rendering/0x004F4670_Graphics_MaterialObjectInstance_CreateVector4ArrayProvider.cpp
// FUNCTION: 0x004F4670
void* __stdcall Graphics::MaterialObjectInstance::CreateVector4ArrayProvider(void* value, bool byReference)
{
    if (byReference)
        return new ParameterValueProvider<Vector4Array, ParameterAccessByReference<Vector4Array> >(value);
    return new ParameterValueProvider<Vector4Array, ParameterAccessByValue<Vector4Array> >(value);
}

// From src/Rendering/0x004F4760_Graphics_MaterialObjectInstance_SetLightmapOffsetAndScale.cpp
// FUNCTION: 0x004F4760
void Graphics::MaterialObjectInstance::SetLightmapOffsetAndScale(void* value)
{
    SetParameter((void*)&DAT_00c303a4, value, 0);
}

// FUNCTION: 0x004F4780
void Graphics::MaterialObjectInstance::SetVector4ArrayParameter(void* name, void* value, bool byReference)
{
    typedef ECBase::ECDynArray<Math::VectorUA4f> Vector4Array;
    MaterialParameterNames* names = MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    Map<unsigned int, void*>::Tree& m = vector4ArrayProviders.entries;
    if (m.find(id) != m.end()) {
        static_cast<IParameterValueProvider<Vector4Array>*>(m[id])->Set((const Vector4Array*)value);
        return;
    }
    Vector4Array* val = static_cast<Vector4Array*>(value);
    IParameterValueProvider<Vector4Array>* provider =
        static_cast<IParameterValueProvider<Vector4Array>*>(CreateVector4ArrayProvider(val, byReference));
    Vector4Array* def = reinterpret_cast<Vector4Array*>(
        static_cast<Multithreading::SynchSafePointer<MaterialObject>*>(
            reinterpret_cast< ::Stub*>(this)->GetAddress_0x4())->Get()->FindVector4ArrayParameter(name));
    if (def != 0) {
        unsigned int defSize = def->InlineSize();
        unsigned int valSize = val->InlineSize();
        if (defSize > valSize && !byReference) {
            Vector4Array* dst = static_cast<Vector4Array*>(provider->Get());
            dst->resize(defSize);
            for (unsigned int i = valSize; i < defSize; ++i) {
                Math::VectorUA4f& srcElem = (*def)[i];
                Math::VectorUA4f& dstElem = (*dst)[i];
                (&dstElem)->Math::VectorUA4f::VectorUA4f((const void*)&srcElem);
            }
        }
    }
    m[id] = provider;
}

// From src/Rendering/0x004F49B0_Graphics_MaterialObjectInstance_SetMaterialObject.cpp
// FUNCTION: 0x004F49B0
void Graphics::MaterialObjectInstance::SetMaterialObject(void* objectHandle)
{
    MaterialObjectManager::Handle* handle = (MaterialObjectManager::Handle*)objectHandle;
    if (!handle->Get()->IsValid()) {
        MaterialObjectManager* m = MaterialObjectManager::Get();
        materialObject = m->GetObject(MaterialObjectManager::GetDefaultMaterialName());
    } else {
        materialObject = *handle;
    }
    semantic = (MaterialSemantic*)materialObject.Get()->GetSemantic();
}

// From src/Rendering/0x004F4A60_Graphics_MaterialObjectInstance_ClearParameters.cpp
// FUNCTION: 0x004F4A60
void Graphics::MaterialObjectInstance::ClearParameters()
{
    textureParameters.clear();
    vector4Providers.entries.clear();
    vector4ArrayProviders.entries.clear();
    floatProviders.entries.clear();
    matrixProviders.entries.clear();
}

// From src/Rendering/0x004F4CC0_Graphics_MaterialObjectInstance_RemoveTextureParameter.cpp
// FUNCTION: 0x004F4CC0
void Graphics::MaterialObjectInstance::RemoveTextureParameter(void* name)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    if (textureParameters.find(id) != textureParameters.end())
        textureParameters.erase(id);
}

// From src/Rendering/0x004F5080_Graphics_MaterialObjectInstance_MaterialObjectInstance.cpp
// FUNCTION: 0x004F5080
Graphics::MaterialObjectInstance::MaterialObjectInstance(const void* material_object)
    : materialObject(0)
    , semantic(0)
    , flag10(1)
    , passBlocks(0)
    , inst44(0)
    , unk48(0)
    , textureParameters(Multithreading::SynchSafePointer<int>(0))
{
    SetMaterialObject((void*)material_object);
    ((::Stub*)&stateOverride)->SetDword_0x18(this);
    s_constructDestructCount = s_constructDestructCount + 1;
    memset(unk14, 0, sizeof(unk14));
}

// From src/Rendering/0x004F5220_Graphics_MaterialObjectInstance_MaterialObjectInstance.cpp
// FUNCTION: 0x004F5220
Graphics::MaterialObjectInstance::~MaterialObjectInstance()
{
    ECBase::ECDynArray<MaterialParameterBlock*>* blocks = &passBlocks;
    int count;
    if (blocks->RawFirst() == 0)
        count = 0;
    else
        count = blocks->RawLast() - blocks->RawFirst();
    for (unsigned i = 0; i < static_cast<unsigned>(count); ++i) {
        unsigned bound = passBlocks.InlineSize();
        MaterialParameterBlock** slot = blocks->RawFirst();
        if (i < bound)
            slot += i;
        else
            slot = &ECBase::ECDynArray<MaterialParameterBlock*>::s_default;
        delete *slot;
    }
    ++s_constructDestructCount;
    ClearParameters();
}

// From src/Rendering/0x004F5840_Graphics_MaterialObjectInstance_Render.cpp
// FUNCTION: 0x004F5840
bool Graphics::MaterialObjectInstance::Render(void* p1, void* p2, void* p3)
{
    unsigned int index = 0;
    if (inst44 != 0) {
        bool r = inst44->Render(p1, p2, p3);
        if (unk48 == 1)
            SetInstanceOverride(0, 0);
        return r;
    }
    MaterialSemantic* overrideSemantic = semanticOverride.first;
    bool hasOverride = overrideSemantic != 0;
    MaterialSemantic* sem;
    int force = 0;
    if (!hasOverride) {
        if (stateOverride.dirty != 0)
            stateOverride.Apply();
        sem = semantic;
        if (stateOverride.pad1 != 0) {
            float* opacity = stateOverride.opacityValue;
            if (opacity != 0 && *opacity == 0.0f)
                return true;
            force = 1;
        }
    } else {
        sem = overrideSemantic;
    }
    if (sem != 0) {
        MaterialTechnique* technique = (MaterialTechnique*)sem->GetTechnique();
        std::vector<MaterialPass*>* passes = technique->vf0C();
        typedef MaterialPass** (std::vector<MaterialPass*>::*FirstFn)();
        MaterialPass** first
            = (passes
                    ->*reinterpret_cast<FirstFn>(
                        static_cast<std::vector<MaterialPass*>::iterator (std::vector<MaterialPass*>::*)()>(
                            &std::vector<MaterialPass*>::begin)))();
        ECBase::ECDynArray<MaterialPass*>* array = static_cast<ECBase::ECDynArray<MaterialPass*>*>(passes);
        unsigned int count;
        if (array->RawFirst() == 0)
            count = 0;
        else
            count = (unsigned int)(array->RawLast() - array->RawFirst());
        _ReadWriteBarrier();
        if ((unsigned&)count > index) {
            do {
                MaterialPass* pass = first[index];
                PreparePassBlock(pass, index);
                ApplyPassParameters(pass, index);
                MaterialParameterBlock* block = passBlocks[index];
                if (!pass->Apply(p1, p2, p3, block, force)) {
                    if (flag10 == 1) {
                        MaterialObjectManager* m = MaterialObjectManager::Get();
                        MaterialObjectManager::Handle fallback = m->GetObject(&s_fallbackMaterialObjectName);
                        SetMaterialObject(&fallback);
                        flag10 = 0;
                    }
                    break;
                }
                index++;
            } while (index < (unsigned&)count);
        }
        if (hasOverride && semanticOverride.second == 1)
            SetSemanticOverride(0, 0);
    }
    return false;
}

// From src/Rendering/0x004F5CE0_Graphics_MaterialObjectInstance_SetTextureParameter.cpp
// FUNCTION: 0x004F5CE0
void Graphics::MaterialObjectInstance::SetTextureParameter(
    const ECBase::ECString& name, const ECBase::ECString& resourceName)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId((void*)&name);
    TexManager::TextureManager* tm = TexManager::TextureManager::Get();
    Multithreading::SynchSafePointer<int> texture = tm->Load(&resourceName, 0, 1);
    Multithreading::SynchSafePointer<int>& slot = textureParameters[id];
    slot = texture;
}

// From src/Rendering/0x004F5D80_Graphics_MaterialObjectInstance_SetTextureParameterFromHandle.cpp
// FUNCTION: 0x004F5D80
void Graphics::MaterialObjectInstance::SetTextureParameterFromHandle(void* name, void* textureHandle)
{
    Multithreading::SynchSafePointer<int>* texture = (Multithreading::SynchSafePointer<int>*)textureHandle;
    if (texture->target != 0) {
        MaterialParameterNames* names = MaterialParameterNames::Get();
        unsigned int id = names->GetOrAddId(name);
        Multithreading::SynchSafePointer<int>& slot = textureParameters[id];
        slot = *texture;
    }
}

// From src/Rendering/0x004F6310_Graphics_MaterialObjectInstance_ApplyDeclaredTextures.cpp
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x004F6310
void Graphics::MaterialObjectInstance::ApplyDeclaredTextures(const ECBase::ECString& infix)
{
    MaterialObject* obj = materialObject.Get();
    ECBase::ECDynArray<MaterialTextureDeclaration>* decls = obj->GetDeclaredTextures();
    int count = (int)decls->size();
    bool useInfix = g_graphics->f_c6;
    ECBase::ECString name;
    for (int i = 0; i < count; ++i) {
        MaterialTextureDeclaration& d = (*decls)[i];
        if (infix.size() == 0 || !useInfix) {
            MaterialParameterNames* names = MaterialParameterNames::Get();
            name = *static_cast<ECBase::ECString*>(names->GetName(d.defaultNameId));
        } else {
            name = *reinterpret_cast<const ECBase::ECString*>(&d.prefix);
            name.append(infix);
            name.append(*reinterpret_cast<const ECBase::ECString*>(&d.suffix));
        }
        if (name.size() != 0) {
            MaterialParameterNames* names = MaterialParameterNames::Get();
            ECBase::ECString* key = static_cast<ECBase::ECString*>(names->GetName((unsigned int)d.parameterNameId));
            if (*key == L"lightmap") {
                SetTextureParameter(ECBase::ECString(L"mml_tLightmap"), name);
            } else {
                SetTextureParameter(*key, name);
            }
        }
    }
}

// FUNCTION: 0x004F64C0
void Graphics::MaterialObjectInstance::ApplyLightmapTexture(const wchar_t* name)
{
    ECBase::ECDynArray<MaterialTextureDeclaration>* decls = materialObject.Get()->GetDeclaredTextures();
    bool flag = g_graphics->f_c6;
    unsigned int count = decls->InlineSize();
    ECBase::ECString texName;
    MaterialParameterNames* names = MaterialParameterNames::Get();
    for (unsigned int i = 0; i < count; ++i) {
        MaterialTextureDeclaration& d = (*decls)[i];
        if (*static_cast<ECBase::ECString*>(names->GetName((unsigned int)d.parameterNameId)) != &s_lightmapTextureParamName)
            continue;
        if (flag && wcscmp(name, L"") != 0) {
            texName.Assign(name);
        } else {
            texName = *static_cast<ECBase::ECString*>(names->GetName(d.defaultNameId));
        }
        if (texName.size() != 0) {
            MaterialParameterNames* names2 = MaterialParameterNames::Get();
            SetTextureParameter(*static_cast<ECBase::ECString*>(names2->GetName((unsigned int)d.parameterNameId)), texName);
        }
        break;
    }
}
