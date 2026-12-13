// The original translation unit of the object 0x004F7B20..0x004F85D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialManager.h"
#include "Graphics/MaterialShaderManager.h"
#include "Graphics/MaterialStateManager.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/MaterialBuilderXML2.h"
#include "Resources.h"
#include "XMLParser2/IXMLParser.h"
#include "Graphics.h"
#include "Renderer/SubmissionQueueProgram.h"

// FUNCTION: 0x00ACF020 `dynamic initializer for 'Graphics::MaterialManager::s_defaultMaterialName''
// FUNCTION: 0x00AD59D0 `dynamic atexit destructor for 'Graphics::MaterialManager::s_defaultMaterialName''
ECBase::ECString Graphics::MaterialManager::s_defaultMaterialName(L"Default_Missing.mat");

// FUNCTION: 0x00ACF040 `dynamic initializer for 'ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Material> >::s_default''
// FUNCTION: 0x00AD59E0 `dynamic atexit destructor for 'ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Material> >::s_default''

static const wchar_t *s_standardMaterialNames[] = {L"Default_BadStream.mat",
                                                   L"Default_Missing.mat",
                                                   L"Black.mat",
                                                   L"Canopy.mat",
                                                   L"Cloth.mat",
                                                   L"Clouds.mat",
                                                   L"DABloom.mat",
                                                   L"DADistortion.mat",
                                                   L"DADistortionMask.mat",
                                                   L"dof.mat",
                                                   L"DistortionMaskDiffuse.mat",
                                                   L"Eye.mat",
                                                   L"Face.mat",
                                                   L"Fade.mat",
                                                   L"GeneralGui.mat",
                                                   L"HSLMatrix.mat",
                                                   L"Lava.mat",
                                                   L"LightProbeProj.mat",
                                                   L"MixGUI.mat",
                                                   L"Prop.mat",
                                                   L"Sky.mat",
                                                   L"Static.mat",
                                                   L"Terrain.mat",
                                                   L"VFX.mat",
                                                   L"Vista.mat",
                                                   L"Water.mat",
                                                   L"Weapon.mat",
                                                   L"Weapontrail.mat",
                                                   L"SPT_Billboards0.mat",
                                                   L"SPT_Fronds.mat",
                                                   L"SPT_Branch.mat",
                                                   L"SPT_LeafCards.mat",
                                                   L"SPT_LeafMesh.mat",
                                                   L"ScreenSpace.mat",
                                                   L"GaussianBlur.mat",
                                                   L"GUIMaterial.mat",
                                                   L"GUIMaterial_MaxAlpha.mat",
                                                   L"GUIMaterial_MinAlpha.mat",
                                                   L"HairAlpha.mat",
                                                   L"Character.mat",
                                                   L""};

static inline wchar_t ResourceNameCharAt(const ECBase::ECString &name, unsigned i)
{
    if (i <= name.GetLength())
        return name.textref()[i];
    return 0;
}

namespace Graphics
{
// FUNCTION: 0x004F7AA0
bool __cdecl IsValidResourceName(const ECBase::ECString &name)
{
    unsigned length = name.GetLength();
    for (unsigned i = 0; i < length; ++i)
    {
        unsigned c = ResourceNameCharAt(name, i);
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_' || c == '-' ||
              c == '(' || c == ')' || c == '.'))
            return false;
    }
    return true;
}

} // namespace Graphics
// From src/Rendering/0x004F7B20_Graphics_MaterialManager_ReloadShaders.cpp
// FUNCTION: 0x004F7B20
void Graphics::MaterialManager::ReloadShaders()
{
    Multithreading::ScopedLock lk(&lock, true);
    MaterialShaderManager *m = MaterialShaderManager::Get();
    m->ReloadVertexShaders();
    m->ReloadPixelShaders();
    int n = (int)materials.size();
    for (int i = 0; i < n; ++i)
    {
        materials[i].Get()->RebindPasses();
    }
}

// From src/Rendering/0x004F7BF0_Graphics_MaterialManager_RebindMaterials.cpp
// FUNCTION: 0x004F7BF0
void Graphics::MaterialManager::RebindMaterials()
{
    Multithreading::ScopedLock lk(&lock, true);
    int n = (int)materials.size();
    for (int i = 0; i < n; ++i)
    {
        materials[i].Get()->SelectTechniques();
    }
}

// From src/Rendering/0x004F7CA0_Graphics_MaterialManager_GetMemoryFootprint.cpp
// FUNCTION: 0x004F7CA0
void Graphics::MaterialManager::GetMemoryFootprint(int *main, int *other)
{
    int a, b;
    Multithreading::ScopedLock guard(&lock, true);
    *main = 0;
    *other = 0;
    *main = *main + 0x34;
    *main = *main + (int)s_defaultMaterialName.length() * (int)sizeof(wchar_t);
    int count = (int)materials.size();
    for (int i = 0; i < count; ++i)
    {
        if (materials[i].IsValid())
        {
            Graphics::IMemoryFootprint *m = materials[i].Get();
            m->GetMemoryFootprint(&a, &b);
            *main = *main + a;
            *other = *other + b;
        }
    }
}

// From src/Rendering/0x004F7DB0_Graphics_MaterialManager_MaterialManager.cpp
// FUNCTION: 0x004F7DB0
Graphics::MaterialManager::~MaterialManager()
{
}

// From src/Rendering/0x004F7E40_Graphics_MaterialManager_PurgeExpired.cpp
// FUNCTION: 0x004F7E40
inline void Graphics::MaterialManager::PurgeExpired()
{
    Multithreading::ScopedLock guard(&lock, false);
    guard.Lock(-1);
    ECBase::ECDynArray<MaterialHandle> *vec = &this->materials;
    unsigned index = vec->size();
    _ReadWriteBarrier();
    while (index != 0)
    {
        --index;
        if (!(*vec)[index].IsValid())
            vec->RemoveAt(index);
    }
    guard.Unlock();
}

// FUNCTION: 0x004F7F00 ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Material> >::Clear

extern const unsigned int DAT_00AF046C;

// From src/Rendering/0x004F7FF0_Graphics_MaterialManager_MaterialManager.cpp
// FUNCTION: 0x004F7FF0
Graphics::MaterialManager::MaterialManager() : materials(0), lock(true, 0)
{
}

// From src/Rendering/0x004F8060_Graphics_MaterialManager_ReleaseAll.cpp
// FUNCTION: 0x004F8060
void Graphics::MaterialManager::ReleaseAll()
{
    materials.Clear(false);
    Graphics::MaterialStateManager *m = Graphics::MaterialStateManager::Get();
    m->Shutdown();
}

// From src/Rendering/0x004F8080_Graphics_MaterialManager_Get.cpp
// FUNCTION: 0x00AD59F0 `Graphics::MaterialManager::Get'::`2'::`dynamic atexit destructor for 's_instance''

// FUNCTION: 0x004F8080
Graphics::MaterialManager *Graphics::MaterialManager::Get()
{
    static MaterialManager s_instance;
    return &s_instance;
}

// From src/Rendering/0x004F80F0_Graphics_MaterialManager_AddMaterial.cpp
// FUNCTION: 0x004F80F0
void Graphics::MaterialManager::AddMaterial(MaterialHandle handle)
{
    materials.push_back(handle);
}

// FUNCTION: 0x004F8150
Graphics::MaterialHandle Graphics::MaterialManager::LoadMaterial(const ECBase::ECString *name,
                                                                 Graphics::GraphicsDriver *resourceContext)
{
    ECBase::ECString path = *name + L".xml";
    if (path.length() > 0x20)
    {
        path = s_defaultMaterialName + L".xml";
    }
    else if (!IsValidResourceName(path))
    {
        path = s_defaultMaterialName + L".xml";
    }

    MaterialHandle result(0);
    Resources res = Resources::Find(path, DAT_00AF046C);
    if (res.resource)
    {
        XMLParser2::IXMLParser *parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        MaterialBuilderXML2 *builder = new MaterialBuilderXML2(parser);
        parser->Parse();
        result = builder->TakeResult();
        delete builder;
        XMLParser2::DestroyXMLParser(parser);
    }

    if (result.IsValid())
    {
        if (*result.Get()->GetName() != name)
        {
            result.Get()->SetName(*name);
        }
        AddMaterial(result);
    }

    return result;
}

// From src/Rendering/0x004F8370_Graphics_MaterialManager_GetMaterial.cpp
// FUNCTION: 0x004F8370
Graphics::MaterialHandle Graphics::MaterialManager::GetMaterial(const ECBase::ECString *name,
                                                                Graphics::GraphicsDriver *resourceContext)
{
    unsigned i = 0;
    Multithreading::ScopedLock guard(&lock, true);
    unsigned count = materials.size();
    _ReadWriteBarrier();
    for (; i < count; ++i)
    {
        MaterialHandle &entry = materials[i];
        if (entry.IsValid())
        {
            Material *material = entry.Get();
            if (material->GetName()->EqualsNoCase(*name))
            {
                MaterialHandle found(entry);
                found.MakeStrong();
                return found;
            }
        }
    }

    MaterialHandle loaded = LoadMaterial(name, resourceContext);
    if (!loaded.IsValid() && !name->EqualsNoCase(s_defaultMaterialName))
        loaded = GetMaterial(&s_defaultMaterialName, resourceContext);
    loaded.MakeStrong();
    return loaded;
}

// From
// src/Rendering/0x004F8500_Graphics_MaterialManager_LoadStandardMaterials.cpp
// FUNCTION: 0x004F8500
void Graphics::MaterialManager::LoadStandardMaterials()
{
    Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    bool done = false;
    const wchar_t **p = s_standardMaterialNames;
    do
    {
        ECBase::ECString name(*p);
        if (name.empty())
        {
            done = true;
        }
        else
        {
            GetMaterial(&name, dev);
            ++p;
        }
    } while (!done);
}
