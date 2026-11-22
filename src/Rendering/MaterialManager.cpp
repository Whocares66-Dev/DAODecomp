#include "../../include/Graphics/MaterialManager.h"

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

namespace ECBase {
class ECString {
public:
    bool EqualsNoCase(ECString*);
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Graphics {
class MaterialShaderManager {
public:
    static MaterialShaderManager* Get();
    void ReloadVertexShaders();
    void ReloadPixelShaders();
};
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

class Stub {
public:
    Graphics::IMemoryFootprint* GetDword_0x0();
};

extern int DAT_00C30988;

namespace Graphics {
class MaterialStateManager {
public:
    static MaterialStateManager* Get();
    void Shutdown();
};
}

extern "C" void _ReadWriteBarrier();



namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void* vf1C();
};
}

// From src/Rendering/0x004F7B20_Graphics_MaterialManager_ReloadShaders.cpp
// FUNCTION: 0x004F7B20
void Graphics::MaterialManager::ReloadShaders()
{
    Multithreading::ScopedLock lk(&lock, true);
    MaterialShaderManager* m = MaterialShaderManager::Get();
    m->ReloadVertexShaders();
    m->ReloadPixelShaders();
    int n = (int)IMemoryFootprint_data.size();
    for (int i = 0; i < n; ++i) {
        IMemoryFootprint_data.AtOrDefault(i).Get()->RebindPasses();
    }
}

// From src/Rendering/0x004F7BF0_Graphics_MaterialManager_RebindMaterials.cpp
// FUNCTION: 0x004F7BF0
void Graphics::MaterialManager::RebindMaterials()
{
    Multithreading::ScopedLock lk(&lock, true);
    int n = (int)IMemoryFootprint_data.size();
    for (int i = 0; i < n; ++i) {
        IMemoryFootprint_data.AtOrDefault(i).Get()->SelectTechniques();
    }
}

// From src/Rendering/0x004F7CA0_Graphics_MaterialManager_GetMemoryFootprint.cpp
// FUNCTION: 0x004F7CA0
void Graphics::MaterialManager::GetMemoryFootprint(int* main, int* other)
{
    int a, b;
    Multithreading::ScopedLock guard(&lock, true);
    *main = 0;
    *other = 0;
    *main = *main + 0x34;
    *main = *main + DAT_00C30988 * 2;
    int count = (int)IMemoryFootprint_data.size();
    for (int i = 0; i < count; ++i) {
        if (IMemoryFootprint_data.AtOrDefault(i).target != 0) {
            Graphics::IMemoryFootprint* m = ((Stub*)&IMemoryFootprint_data.AtOrDefault(i))->GetDword_0x0();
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
void Graphics::MaterialManager::PurgeExpired()
{
    Multithreading::ScopedLock guard(&lock, false);
    guard.Lock(-1);
    std::vector<Multithreading::SynchSafePointer<Graphics::Material> >* vec = &this->IMemoryFootprint_data;
    unsigned index = vec->size();
    while (index != 0) {
        --index;
        if (vec->AtOrDefault(index).target == 0) vec->erase_at(index);
    }
    guard.Unlock();
}

// From src/Rendering/0x004F7FF0_Graphics_MaterialManager_MaterialManager.cpp
// FUNCTION: 0x004F7FF0
Graphics::MaterialManager::MaterialManager()
    : IMemoryFootprint_data(0), lock(true, 0)
{
}

// From src/Rendering/0x004F8060_Graphics_MaterialManager_ReleaseAll.cpp
// FUNCTION: 0x004F8060
void Graphics::MaterialManager::ReleaseAll()
{
    IMemoryFootprint_data.Clear(false);
    Graphics::MaterialStateManager* m = Graphics::MaterialStateManager::Get();
    m->Shutdown();
}

// From src/Rendering/0x004F8080_Graphics_MaterialManager_Get.cpp
// FUNCTION: 0x004F8080
Graphics::MaterialManager* Graphics::MaterialManager::Get()
{
    static MaterialManager s_instance;
    return &s_instance;
}

// From src/Rendering/0x004F80F0_Graphics_MaterialManager_AddMaterial.cpp
// FUNCTION: 0x004F80F0
void Graphics::MaterialManager::AddMaterial(MaterialHandle handle)
{
    IMemoryFootprint_data.push_back(&handle);
}

// From src/Rendering/0x004F8370_Graphics_MaterialManager_GetMaterial.cpp
namespace Graphics {
// FUNCTION: 0x004F8370
MaterialHandle MaterialManager::GetMaterial(ECBase::ECString* name, void* resourceContext)
{
    unsigned i = 0;
    Multithreading::ScopedLock guard(&lock, true);
    unsigned count = IMemoryFootprint_data.size();
    _ReadWriteBarrier();
    for (; i < count; ++i) {
        const MaterialHandle& entry = IMemoryFootprint_data.AtOrDefault(i);
        if (entry.target) {
            Material* material = entry.Get();
            if (material->vf08()->EqualsNoCase(name)) {
                MaterialHandle found(entry);
                found.CommitReference();
                return found;
            }
        }
    }

    MaterialHandle loaded = LoadMaterial(name, resourceContext);
    if (!loaded.target && !name->EqualsNoCase(&s_defaultMaterialName))
        loaded.ResourceHandle::operator=(GetMaterial(&s_defaultMaterialName, resourceContext));
    loaded.CommitReference();
    return loaded;
}
}

// From src/Rendering/0x004F8500_Graphics_MaterialManager_LoadStandardMaterials.cpp
// FUNCTION: 0x004F8500
void Graphics::MaterialManager::LoadStandardMaterials()
{
    static const wchar_t* s_standardMaterialNames[] = { 0 };
    void* dev = D3DDriver::D3DGraphicsDriverManager::Get()->vf1C();
    bool done = false;
    const wchar_t** p = s_standardMaterialNames;
    do {
        std::wstring name(*p);
        if (name.size == 0) {
            done = true;
        } else {
            Multithreading::SynchSafePointer<void> h;
            GetMaterial(&h, &name, dev);
            h.Release();
            ++p;
        }
    } while (!done);
}


