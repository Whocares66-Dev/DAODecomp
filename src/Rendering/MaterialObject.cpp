// The original translation unit of the object 0x004FE900..0x00503120 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialParameterNames.h"
#include "Graphics/Texture.h"
#include "TexManager/TextureManager.h"
#include "Math/Matrix4x4f.h"
#include "Math/Float4.h"
#include "Graphics/MaterialParam.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "Graphics/MaterialArtVector4f.h"
#include "Graphics/MaterialArtFloat.h"
#include "Graphics/MaterialArtMatrix4x4f.h"
#include "Math/VectorUA4f.h"
#include "Eclipse/IGraphicsInternal.h"
#include "ECBase/ECString.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialObjectBuilderXML2.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Resources.h"
#include "Graphics/MaterialManager.h"
#include "Graphics/MaterialTextureDeclaration.h"
#include "Graphics/TextureParameterMap.h"
#include "Graphics/MaterialPassStateArray.h"
#include "ECBase/ECDynArray.h"
#include "RefHandle.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafePointerList.h"

typedef std::map<unsigned int, Math::Float4> VectorDefaultTree;

int Graphics::MaterialObject::s_instanceCount;

template __declspec(noinline) std::vector<Graphics::MaterialTextureDeclaration>::~vector();

// Defined out of line in src/Core/ECDynArray_MaterialTextureClear.cpp (0x00500C20, 259B); keeping the
// declaration here prevents MaterialObject.cpp from emitting a 230B COMDAT poisoned by the
// noinline ~vector() above (needs MaterialObject.h:18 inline ~ECDynArray removed to merge).
template <> void ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::Clear(bool release);

template __declspec(noinline) Map<unsigned int, Math::Float4> &Map<unsigned int, Math::Float4>::operator=(
    const Map<unsigned int, Math::Float4> &);

extern const unsigned int DAT_00AF046C;

typedef Map<unsigned int, Multithreading::SynchSafePointer<int> > TextureMap;

template <> __declspec(noalias) TextureMap::Iterator TextureMap::Find(const unsigned int &);

// TextureParameterMap has the same tree, default key and default handle as this
// Map instantiation.
static __forceinline TextureMap &AsTextureMap(Graphics::TextureParameterMap &textures)
{
    return reinterpret_cast<TextureMap &>(textures);
}

namespace XMLParser2
{
IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);

void __cdecl DestroyXMLParser(IXMLParser *parser);

} // namespace XMLParser2
// folded with CLCDBase's 0x004FE8F0
const ECBase::ECString &Graphics::MaterialObject::GetName()
{
    return name1C;
}

void Graphics::MaterialObject::SetName(const ECBase::ECString &value)
{
    name1C = value;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

// The verified empty destructor is inline at this call site in the executable.

// the exe calls push_back out of line (0x0049D170, one folded body for 4-byte
// elements)
__forceinline bool validateMaterial(Graphics::Material *m)
{
    int count = m->semantics.size();
    if (count == 0)
        m->isValid = false;
    if (m->defaultSemantic == 0)
        m->isValid = false;
    if (m->isValid)
    {
        unsigned int n = m->semantics.size();
        bool r = false;
        while (n != 0)
        {
            --n;
            if (!(*m->semantics.GetOrDefault(n))->IsValid())
                m->isValid = false;
            else
                r = true;
        }
        m->isValid = r;
        return r;
    }
    return *(volatile bool *)&m->isValid;
}

template <> Map<unsigned int, Math::Float4>::Map(Math::Float4 value);

template <>
inline __declspec(noinline) Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> >::Map(
    ECBase::ECDynArray<Math::VectorUA4f> value)
{
    defaultValue = value;
}

template <>
inline __declspec(noinline) Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > &Map<
    unsigned int, ECBase::ECDynArray<Math::VectorUA4f> >::
operator=(const Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > &other)
{
    if (this != &other)
    {
        entries = other.entries;
        key = other.key;
        defaultValue = other.defaultValue;
    }
    return *this;
}

// Find's body is visible here, as the original unit's template gave it (one
// folded out-of-line body for 4-byte keys and values, 0x004FF140): the caller
// keeps the found node in a register across the call only so.
template <class K, class V> typename Map<K, V>::Iterator Map<K, V>::Find(const K &key)
{
    Iterator result;
    typename Tree::iterator found(entries.find(key));
    const typename Tree::iterator end(entries.end());
    if (found != end)
    {
        result.valid = true;
        result.it = found;
    }
    return result;
}

template <>
inline __declspec(noinline) __declspec(noalias) TextureMap::Iterator TextureMap::Find(const unsigned int &key)
{
    Iterator result;
    Tree::iterator found = entries.find(key);
    if (found != entries.end())
    {
        result.valid = true;
        result.it = found;
    }
    return result;
}

// FUNCTION: 0x004FE8F0 Graphics::MaterialObject::GetName

// From src/Rendering/0x004FE900_Graphics_MaterialObject_GetResourceContext.cpp
// FUNCTION: 0x004FE900
int Graphics::MaterialObject::GetResourceContext()
{
    return materialId;
}

unsigned int Graphics::MaterialObject::s_nextId;

int Graphics::Material::s_nextSerial;

// From src/Rendering/0x004FE910_Graphics_MaterialObject_GetDeclaredTextures.cpp
// FUNCTION: 0x004FE910
ECBase::ECDynArray<Graphics::MaterialTextureDeclaration> *Graphics::MaterialObject::GetDeclaredTextures()
{
    return &declaredTextures;
}

// FUNCTION: 0x004FE920
bool Graphics::MaterialObject::IsValid()
{
    return field10;
}

// From src/Rendering/0x004FE930_Graphics_MaterialObject_SetOverride.cpp
// FUNCTION: 0x004FE930
void Graphics::MaterialObject::SetOverride(const ECBase::ECString &name)
{
    name38 = name;
}

// From src/Rendering/0x004FE940_Graphics_MaterialObject_SetSemantic.cpp
// FUNCTION: 0x004FE940
void Graphics::MaterialObject::SetSemantic(void *sem)
{
    if (sem != 0)
        semantic = (unsigned int)sem;
}

// From
// src/Rendering/0x004FEA00_Graphics_MaterialTextureDeclaration_MaterialTextureDeclaration.cpp
// FUNCTION: 0x004FEA00 Graphics::MaterialTextureDeclaration::MaterialTextureDeclaration

// FUNCTION: 0x004FEFD0
void Graphics::MaterialObject::CollectResourceFootprint(void *collector)
{
    Multithreading::SynchSafePointer<int> *material = &handle;
    if (material->target)
        reinterpret_cast<Material *>(material->Get())->VisitPassShaders(collector);
    MaterialSemantic *materialSemantic = reinterpret_cast<MaterialSemantic *>(semantic);
    if (materialSemantic)
        materialSemantic->NotifyPasses(collector);

    const TextureMap::Tree *map = &textureDefaults;
    struct
    {
        TextureMap::Tree::const_iterator it;
        bool valid;
    } scan;
    if (map->size())
    {
        scan.it = map->begin();
        scan.valid = true;
        do
        {
            if ((scan.valid ? scan.it->second : textureDefaults.defaultValue.ptr).target)
            {
                Texture *texture =
                    reinterpret_cast<Texture *>(const_cast<Multithreading::SynchSafePointer<int> &>(
                                                    scan.valid ? scan.it->second : textureDefaults.defaultValue.ptr)
                                                    .Get());
                texture->CollectResourceFootprint(reinterpret_cast<int>(collector));
            }
            if (!scan.valid)
                break;
            ++scan.it;
        } while (scan.it != static_cast<const TextureMap::Tree &>(textureDefaults).end() && scan.valid);
    }
}

// FUNCTION: 0x004FF0E0
template <> Map<unsigned int, RefHandle>::Iterator Map<unsigned int, RefHandle>::Find(const unsigned int &key)
{
    Iterator result;
    Tree::iterator found = entries.find(key);
    if (found != entries.end())
    {
        result.valid = true;
        result.it = found;
    }
    return result;
}

// FUNCTION: 0x004FF140 Map<unsigned int,Math::Float4>::Find

// FUNCTION: 0x004FF220
const Multithreading::SynchSafePointer<Graphics::Texture> &Graphics::MaterialObject::GetTextureParameter(
    const ECBase::ECString *name)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->FindId(const_cast<ECBase::ECString *>(name));
    return reinterpret_cast<const Multithreading::SynchSafePointer<Texture> &>(
        AsTextureMap(textureDefaults).GetOrDefault(id));
}

// FUNCTION: 0x004FF250
float *Graphics::MaterialObject::FindFloatParameter(void *name)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, float>::Iterator found = floatDefaults.TryFind(id);
    return found.valid ? floatDefaults.ValuePtr(found) : 0;
}

// FUNCTION: 0x004FF2C0
void *Graphics::MaterialObject::FindVector4Parameter(void *name)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, Math::Float4>::Iterator found = vector4Defaults.Find(id);
    return found.valid ? vector4Defaults.ValuePtr(found) : 0;
}

// FUNCTION: 0x004FF330
bool Graphics::MaterialObject::HasTextureParameter(void *name)
{
    unsigned int id = MaterialParameterNames::Get()->GetOrAddId(name);
    return AsTextureMap(textureDefaults).Find(id).valid;
}

// From src/Rendering/0x004FF370_Graphics_MaterialObject_HasVector4Parameter.cpp
// FUNCTION: 0x004FF370
bool Graphics::MaterialObject::HasVector4Parameter(void *name)
{
    unsigned int id = MaterialParameterNames::Get()->GetOrAddId(name);
    return vector4Defaults.Find(id).valid;
}

// From
// src/Rendering/0x004FF3B0_Graphics_MaterialObject_HasVector4ArrayParameter.cpp
// FUNCTION: 0x004FF3B0
bool Graphics::MaterialObject::HasVector4ArrayParameter(void *name)
{
    unsigned int id = MaterialParameterNames::Get()->GetOrAddId(name);
    return vector4ArrayDefaults.Find(id).valid;
}

// From src/Rendering/0x004FF3F0_Graphics_MaterialObject_HasFloatParameter.cpp
// FUNCTION: 0x004FF3F0
bool Graphics::MaterialObject::HasFloatParameter(void *name)
{
    unsigned int id = MaterialParameterNames::Get()->GetOrAddId(name);
    return floatDefaults.TryFind(id).valid;
}

// From src/Rendering/0x004FF430_Graphics_MaterialObject_HasMatrixParameter.cpp
// FUNCTION: 0x004FF430
bool Graphics::MaterialObject::HasMatrixParameter(void *name)
{
    unsigned int id = MaterialParameterNames::Get()->GetOrAddId(name);
    return matrixDefaults.TryFind(id).valid;
}

typedef Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > VectorArrayDefaults;

// From src/Rendering/0x004FF470_Graphics_MaterialObject_GetMemoryFootprint.cpp
// FUNCTION: 0x004FF470
void Graphics::MaterialObject::GetMemoryFootprint(int *size, int *video_size)
{
    *size = 0;
    *video_size = 0;
    *size += sizeof(MaterialObject);
    *size += name1C.size() * sizeof(wchar_t);
    *size += name54.size() * sizeof(wchar_t);

    {
        TextureMap::Iterator it;
        const TextureMap *texMap = &AsTextureMap(textureDefaults);
        texMap->Begin(it);
        while (it.valid)
        {
            *size += sizeof(unsigned int);
            texMap->Next(it);
        }
    }

    {
        Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> >::Iterator it;
        vector4ArrayDefaults.Begin(it);
        while (it.valid)
        {
            *size += sizeof(unsigned int);
            *size += vector4ArrayDefaults.Value(it).size() * sizeof(Math::VectorUA4f);
            vector4ArrayDefaults.Next(it);
        }
    }

    {
        Map<unsigned int, float>::Iterator it;
        floatDefaults.Begin(it);
        while (it.valid)
        {
            *size += sizeof(unsigned int) + sizeof(float);
            floatDefaults.Next(it);
        }
    }

    {
        Map<unsigned int, void *>::Iterator it;
        matrixDefaults.Begin(it);
        while (it.valid)
        {
            *size += sizeof(unsigned int) + sizeof(void *);
            matrixDefaults.Next(it);
        }
    }

    *size += declaredTextures.capacity() * sizeof(MaterialTextureDeclaration);
}

// From src/Rendering/0x00500DF0_Graphics_MaterialObject_AddTextureRequest.cpp
extern Eclipse::IGraphicsInternal *g_graphics;

extern ECBase::ECString g_defaultMissingTextureName;

// From
// src/Rendering/0x004FF730_Graphics_MaterialObject_FindVector4ArrayParameter.cpp
// FUNCTION: 0x004FF730
ECBase::ECDynArray<Math::VectorUA4f> *Graphics::MaterialObject::FindVector4ArrayParameter(void *param_1)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->FindId(param_1);
    Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> >::Iterator found = vector4ArrayDefaults.Find(id);
    return found.valid ? vector4ArrayDefaults.ValuePtr(found) : 0;
}

// FUNCTION: 0x004FF7A0
void Graphics::MaterialObject::ProvideParameter(ParameterRequest *request, void *passBlock)
{
    MaterialParam *parameter = request;
    unsigned int size = 0;
    void *value = 0;
    unsigned int key = parameter->nameId;
    switch (parameter->GetType())
    {
    case 0: {
        TextureMap &textures = AsTextureMap(textureDefaults);
        TextureMap::Iterator pos = textures.Find(key);
        if (pos.valid)
        {
            value = &textures.ValueOrDefault(pos);
            size = 8;
        }
        break;
    }
    case 2: {
        Map<unsigned int, Math::Float4>::Iterator pos = vector4Defaults.Find(key);
        if (pos.valid)
        {
            value = &vector4Defaults.ValueOrDefault(pos);
            size = 16;
        }
        break;
    }
    case 3: {
        Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> >::Iterator pos = vector4ArrayDefaults.Find(key);
        if (pos.valid)
        {
            ECBase::ECDynArray<Math::VectorUA4f> *array = &vector4ArrayDefaults.ValueOrDefault(pos);
            value = array->DataOrNull();
            size = array->size() * 16;
        }
        break;
    }
    case 1: {
        Map<unsigned int, float>::Iterator pos = floatDefaults.TryFind(key);
        if (pos.valid)
        {
            value = &floatDefaults.ValueOrDefault(pos);
            size = 4;
        }
        break;
    }
    case 5: {
        Map<unsigned int, void *>::Iterator pos = matrixDefaults.TryFind(key);
        if (pos.valid)
        {
            value = matrixDefaults.ValueOrDefault(pos);
            size = 64;
        }
        break;
    }
    case 8:
        return;
    }
    parameter->SetValue(value, size, passBlock);
}

// FUNCTION: 0x00500A30 ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::operator=

// FUNCTION: 0x00500BB0 ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::ECDynArray<Graphics::MaterialTextureDeclaration>

template <> bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// FUNCTION: 0x00500D30
template <> Multithreading::SynchSafePointerList<Graphics::MaterialObject>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Graphics::MaterialObject> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Graphics::MaterialObject> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}

// FUNCTION: 0x00500DF0
void Graphics::MaterialObject::AddTextureRequest(const ECBase::ECString &name, const ECBase::ECString &resource_name)
{
    MaterialTextureDeclaration decl;
    MaterialParameterNames *names = MaterialParameterNames::Get();
    decl.parameterNameId = names->GetOrAddId(name);
    if (resource_name.ToLowerAscii() == L"lm.dds")
    {
        const wchar_t *defaultName;
        if (g_graphics != 0 && g_graphics->IsGameRenderingEnabled())
        {
            defaultName = g_defaultMissingTextureName.c_str();
        }
        else
        {
            defaultName = L"Default_Black";
        }
        decl.defaultNameId = names->GetOrAddId(defaultName);
    }
    ECBase::ECString::size_type dot = resource_name.find(L'.', 0);
    if (dot == ECBase::ECString::npos)
    {
        decl.prefix = resource_name;
    }
    else
    {
        decl.prefix = resource_name.CheckedSubstring(0, dot);
        decl.suffix = resource_name.CheckedSubstring(dot, ECBase::ECString::npos);
    }
    declaredTextures.push_back(decl);
}

// From src/Rendering/0x00500FD0_Graphics_MaterialObject_SetFloatParameter.cpp
// FUNCTION: 0x00500FD0
void Graphics::MaterialObject::SetFloatParameter(void *name, float value)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    name = (void *)names->GetOrAddId(name);
    floatDefaults.entries[(unsigned int &)name] = value;
}

// From
// src/Rendering/0x00501010_Graphics_MaterialObject_SetSoundTypeParameter.cpp
// FUNCTION: 0x00501010
void Graphics::MaterialObject::SetSoundTypeParameter(void *name, unsigned int value)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    name = (void *)names->GetOrAddId(name);
    soundTypeDefaults.entries[(unsigned int &)name] = value;
}

// FUNCTION: 0x00501050
void Graphics::MaterialObject::SetMatrixParameter(void *name, void *matrix)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    if (matrixDefaults.TryFind(id).valid)
        delete static_cast<Math::Matrix4x4f *>(matrixDefaults.entries[id]);
    Math::Matrix4x4f *value = new Math::Matrix4x4f(static_cast<const float *>(matrix));
    matrixDefaults.entries[id] = value;
}

// FUNCTION: 0x005010F0 Map<unsigned int,Math::Float4>::Map
template <> __declspec(noinline) Map<unsigned int, Math::Float4>::Map(Math::Float4 value) : defaultValue(value)
{
}

// FUNCTION: 0x005014C0
template <> Multithreading::SynchSafePointerList<Graphics::MaterialObject>::SynchSafePointerList()
{
    this->strongCount = 0;
}

// FUNCTION: 0x00501540
void Graphics::MaterialObject::SetMaterial(const ECBase::ECString &name)
{
    MaterialManager *manager = MaterialManager::Get();
    reinterpret_cast<MaterialHandle &>(handle) =
        manager->GetMaterial(const_cast<ECBase::ECString *>(&name), reinterpret_cast<void *>(materialId));
    Material *material = reinterpret_cast<MaterialHandle &>(handle).Get();
    semantic = reinterpret_cast<unsigned int>(material->GetDefaultSemantic());
}

// FUNCTION: 0x005015D0
void Graphics::MaterialObject::SetVector4Parameter(void *name, const Math::Float4 &value)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    reinterpret_cast<Math::VectorUA4f &>(vector4Defaults.entries[id]).Math::VectorUA4f::VectorUA4f(&value);
}

// FUNCTION: 0x00501610 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>>::erase
// FUNCTION: 0x005016E0 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>>::_Buynode
// FUNCTION: 0x00501790 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>>::_Copy

// From src/Rendering/0x00501A50_Graphics_MaterialObject_ClearParameters.cpp
// FUNCTION: 0x00501A50
void Graphics::MaterialObject::ClearParameters()
{
    {
        Map<unsigned int, void *>::Iterator it;
        matrixDefaults.Begin(it);
        if (it.valid)
        {
            do
            {
                delete (Math::Matrix4x4f *)matrixDefaults.Value(it);
                matrixDefaults.Next(it);
            } while (it.valid);
        }
    }
    {
        Map<unsigned int, Math::Float4>::Iterator it;
        vector4Defaults.Begin(it);
        if (it.valid)
        {
            do
            {
                vector4Defaults.Next(it);
            } while (it.valid);
        }
    }
    {
        Map<unsigned int, float>::Iterator it;
        floatDefaults.Begin(it);
        if (it.valid)
        {
            do
            {
                floatDefaults.Next(it);
            } while (it.valid);
        }
    }
    textureDefaults.clear();
    vector4ArrayDefaults.entries.clear();
    vector4Defaults.entries.clear();
    floatDefaults.entries.clear();
    soundTypeDefaults.entries.clear();
    matrixDefaults.entries.clear();
    declaredTextures.Clear(false);
}

// FUNCTION: 0x00501CC0 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>>::_Tidy
// FUNCTION: 0x00501D00 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>>::_Copy
// FUNCTION: 0x00501F00 Map<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>::Map
// FUNCTION: 0x00501FA0 Map<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>::~Map
// FUNCTION: 0x00502060 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>>::insert

// From src/Rendering/0x00502220_Graphics_MaterialObject_MaterialObject.cpp
// FUNCTION: 0x00502220
Graphics::MaterialObject::MaterialObject(void *resource_context)
    : handle(0), field14(0), field18(-1), textureDefaults(0),
      vector4ArrayDefaults(ECBase::ECDynArray<Math::VectorUA4f>(0)), vector4Defaults(Math::Float4()),
      declaredTextures(0)
{
    materialId = (unsigned)resource_context;
    handle = (int *)0;
    field10 = 1;
    serial = s_nextId;
    ++s_nextId;
    ++s_instanceCount;
}

// From src/Rendering/0x00502430_Graphics_MaterialObject_MaterialObject.cpp
// FUNCTION: 0x00502430
Graphics::MaterialObject::~MaterialObject()
{
    ClearParameters();
    --s_instanceCount;
}

// FUNCTION: 0x00502610 std::map<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>::operator[]
// FUNCTION: 0x005026F0 Map<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>::operator=

// From
// src/Rendering/0x00502770_Graphics_MaterialObject_SetVector4ArrayParameter.cpp
// FUNCTION: 0x00502770
void Graphics::MaterialObject::SetVector4ArrayParameter(void *name, void *array)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    name = (void *)names->GetOrAddId(name);
    vector4ArrayDefaults.entries[(unsigned int &)name] = *(ECBase::ECDynArray<Math::VectorUA4f> *)array;
}

// Built at startup (0x00ACF1B0; atexit destructor 0x00AD5AB0).
static ECBase::ECString s_missingMaterialTag(L"Missing");
// FUNCTION: 0x00ACF1B0 `dynamic initializer for 's_missingMaterialTag''
// FUNCTION: 0x00AD5AB0 `dynamic atexit destructor for 's_missingMaterialTag''

template __declspec(noinline) void std::vector<Math::VectorUA4f>::resize(size_type newSize);

// folded in the exe with 0x0042F940
unsigned int Graphics::MaterialObject::GetSemantic()
{
    return semantic;
}

// folded in the exe with Stub::NoOp (0x005BDCF0)
Graphics::TechniquePassState::~TechniquePassState()
{
}

// FUNCTION: 0x005027B0
Graphics::TextureParameterMap &Graphics::TextureParameterMap::operator=(const TextureParameterMap &other)
{
    if (this != &other)
    {
        std::map<unsigned int, Multithreading::SynchSafePointer<int> >::operator=(other);
        defaultKey = other.defaultKey;
        defaultValue.ptr = other.defaultValue.ptr;
    }
    return *this;
}

// FUNCTION: 0x00502800
void Graphics::MaterialObject::SetTextureParameter(const ECBase::ECString *name,
                                                   const Multithreading::SynchSafePointer<Texture> &texture)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(*name);
    Multithreading::SynchSafePointer<int> &handle = textureDefaults[id];
    handle = reinterpret_cast<const Multithreading::SynchSafePointer<int> &>(texture);
}

// FUNCTION: 0x00502840
void Graphics::MaterialObject::SetTextureParameterByName(void *name, void *resourceName)
{
    TexManager::TextureManager::TexturePtr texture =
        TexManager::TextureManager::Get()->Load(*static_cast<const ECBase::ECString *>(resourceName), 0, 1);
    SetTextureParameter(static_cast<const ECBase::ECString *>(name), texture);
}

// From src/Rendering/0x005028C0_Graphics_MaterialObject_ApplyParamDefaults.cpp
// FUNCTION: 0x005028C0
bool Graphics::MaterialObject::ApplyParamDefaults(ECBase::ECDynArray<Graphics::MaterialArtParameter *> &params)
{
    bool ok = true;
    for (unsigned int idx = params.size(); idx != 0;)
    {
        MaterialArtParameter *param = params[--idx];
        void *name = param->GetName();
        if (param->GetType() == 0)
        {
            if (!HasTextureParameter(name) && param->IsDefault())
            {
                SetTextureParameterByName(name, static_cast<MaterialArtTexture *>(param)->GetDefaultName());
            }
        }
        else if (param->GetType() == 1)
        {
            if (!HasFloatParameter(name))
            {
                if (param->IsDefault())
                {
                    const float *value =
                        static_cast<const float *>(static_cast<MaterialArtFloat *>(param)->GetValuePointer());
                    SetFloatParameter(name, *value);
                }
                else
                {
                    SetFloatParameter(name, 0.0f);
                }
            }
        }
        else if (param->GetType() == 2)
        {
            if (!HasVector4Parameter(name))
            {
                if (param->IsDefault())
                {
                    ECBase::ECDynArray<Math::VectorUA4f> *values = static_cast<ECBase::ECDynArray<Math::VectorUA4f> *>(
                        static_cast<MaterialArtVector4f *>(param)->GetValuePointer());
                    if (values->Count() == 1)
                        SetVector4Parameter(name, *static_cast<const Math::Float4 *>(values->At(0)));
                    else
                        SetVector4Parameter(name, Math::Float4(0, 0, 0, 0));
                }
                else
                {
                    SetVector4Parameter(name, Math::Float4(0, 0, 0, 0));
                }
            }
        }
        else if (param->GetType() == 3)
        {
            if (!HasVector4ArrayParameter(name))
            {
                if (param->IsDefault())
                {
                    MaterialArtVector4f *vectorParam = static_cast<MaterialArtVector4f *>(param);
                    ECBase::ECDynArray<Math::VectorUA4f> *values =
                        static_cast<ECBase::ECDynArray<Math::VectorUA4f> *>(vectorParam->GetValuePointer());
                    if (values->size() >= vectorParam->count)
                    {
                        values->resize(vectorParam->count);
                        SetVector4ArrayParameter(name, values);
                    }
                    else
                    {
                        ECBase::ECDynArray<Math::VectorUA4f> defaults(0);
                        unsigned int count = vectorParam->count;
                        defaults.resize(count);
                        SetVector4ArrayParameter(name, &defaults);
                    }
                }
                else
                {
                    ok = false;
                }
            }
        }
        else if (param->GetType() == 5 && !HasMatrixParameter(name))
        {
            void *matrix;
            if (param->IsDefault())
                matrix = static_cast<MaterialArtMatrix4x4f *>(param)->GetValuePointer();
            else
                matrix = Math::Matrix4x4f::GetIdentity();
            SetMatrixParameter(name, matrix);
        }
    }
    return ok;
}

// From
// src/Rendering/0x00502BB0_Graphics_MaterialObject_ApplyMaterialDefaults.cpp
// FUNCTION: 0x00502BB0
bool Graphics::MaterialObject::ApplyMaterialDefaults()
{
    if (!handle.IsValid() || !((Material *)handle.Get())->IsValid())
    {
        field10 = false;
    }
    if (field10)
    {
        ECBase::ECDynArray<MaterialSemantic *> *semantics = ((Material *)handle.Get())->GetSemantics();
        for (unsigned int i = semantics->Count(); i != 0;)
        {
            MaterialTechnique *technique = (MaterialTechnique *)(*semantics)[--i]->GetTechnique();
            if (technique)
            {
                ECBase::ECDynArray<MaterialPass *> *passes = technique->GetPasses();
                for (unsigned int j = passes->Count(); j != 0;)
                {
                    if (!ApplyParamDefaults(*(*passes)[--j]->GetArtParameters()))
                    {
                        field10 = false;
                        break;
                    }
                }
            }
        }
    }
    return field10;
}

// FUNCTION: 0x00502CD0
void Graphics::MaterialObject::Load()
{
    ECBase::ECString name(GetName());
    if (name.length() < 4 || !name.EndsWithNoCase(L".mao", 4))
    {
        name.append(L".mao");
    }

    Resources res;
    res = Resources::Find(name + L".xml", DAT_00AF046C);
    if (res.resource == 0)
    {
        res = Resources::Find(name, DAT_00AF046C);
        if (res.resource == 0)
        {
            return;
        }
    }

    ClearParameters();
    XMLParser2::IXMLParser *parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
    MaterialObjectBuilderXML2 *builder =
        new MaterialObjectBuilderXML2(parser, D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver());
    parser->Parse();
    MaterialObject *loaded = builder->TakeMaterialObject();
    delete builder;
    XMLParser2::DestroyXMLParser(parser);

    textureDefaults = loaded->textureDefaults;
    vector4ArrayDefaults = loaded->vector4ArrayDefaults;
    vector4Defaults = loaded->vector4Defaults;
    floatDefaults = loaded->floatDefaults;
    soundTypeDefaults = loaded->soundTypeDefaults;
    matrixDefaults = loaded->matrixDefaults;
    declaredTextures = loaded->declaredTextures;
    semantic = loaded->semantic;

    loaded->vector4ArrayDefaults.entries.clear();
    loaded->vector4Defaults.entries.clear();
    loaded->floatDefaults.entries.clear();
    loaded->soundTypeDefaults.entries.clear();
    loaded->matrixDefaults.entries.clear();
    loaded->declaredTextures.Clear(false);
    loaded->semantic = 0;
    delete loaded;

    ApplyMaterialDefaults();
}
