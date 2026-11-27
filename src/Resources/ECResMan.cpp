#include "ECBase/ECString.h"
#include <windows.h>
#include "Graphics/ISceneInstance.h"
#include <vector>
#include "ECResMan/ResMan.h"
#include "ECResMan/DirectorySource.h"
#include "ECResMan/ErfSource.h"
#include "ECResMan/RIMSource.h"
#include "EclipseGame.h"
#include "CClientOptions.h"

namespace ECResMan {
bool __cdecl IsValidResourceName(const ECBase::ECString& name, bool strictSingleDot);
}


namespace ECResMan {
ECBase::ECString GetFileExtension(ECBase::ECString* path);
}


extern ECBase::ECString g_emptyString;

namespace GraphicsStructures {
class GraphicsStructuresManager
{
public:
    static GraphicsStructuresManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual Graphics::IBaseObject* vf08(
        void* a, void* b, int c, int d, int e, const ECBase::ECString* f, const ECBase::ECString* g);
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24(Graphics::IBaseObject* o);
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual bool FillIds(void* resource, ECBase::ECDynArray<GraphicsStructures::Object*>* ids);
};
}


namespace Graphics {
class IGraphics
{
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual ISceneInstance* GetScene();
};
}


extern Graphics::IGraphics* g_graphics;

namespace ECResMan {
unsigned char __stdcall ReloadModelInstances(void* resource);
}


struct NameStorage {
    __declspec(align(4)) char bytes[sizeof(ECBase::ECString)];
    void FUN_004C0D90();
    ECBase::ECString& FUN_004C2AB0(const ECBase::ECString&);
    __forceinline ECBase::ECString& get() { return *reinterpret_cast<ECBase::ECString*>(bytes); }
    __forceinline NameStorage() { FUN_004C0D90(); }
    __forceinline ~NameStorage() { get().~ECString(); }
};

typedef Graphics::IBaseObject Model;

class ModelMethods
{
public:
    virtual void vf00();
    virtual void vf04();
    virtual const ECBase::ECString& GetName();
    virtual void vf0C();
    virtual void SetPosition(Math::Vector4f*);
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual Math::Vector4f* GetPosition(Math::Vector4f*);
    virtual Quaternion* GetOrientation(Quaternion*);
};

extern std::vector<ECBase::ECString> g_resourceSourceSkipNames;

extern CClientOptions* g_ClientOptions;

namespace ECResMan {
bool __fastcall SetUpSources(EclipseGame* game);
}


static __forceinline void AddNamedSource(const ECBase::ECString& name, unsigned flag, int priority, void* skip, int p6)
{
    ECResMan::Manager()->AddSource(const_cast<ECBase::ECString*>(&name), flag, (void*)priority, skip, 0, (void*)p6, 0);
}

namespace ECResMan {
class Manager {
public:
    static ResMan* s_manager;
};
}


ECResMan::ResMan* ECResMan::Manager::s_manager = 0;

// FUNCTION: 0x0040DFF0
bool __fastcall ECResMan::SetUpSources(EclipseGame* game)
{
    g_resourceSourceSkipNames.push_back(L"toolset");
    g_resourceSourceSkipNames.push_back(L"resmetrics");
    ECResMan::Manager()->RegisterSourceMaker(0, (void*)DirectorySource::CreateLoose);
    ECResMan::Manager()->RegisterSourceMaker(3, (void*)ErfSource::Create);
    ECResMan::Manager()->RegisterSourceMaker(1, (void*)DirectorySource::CreateTree);
    ECResMan::Manager()->RegisterSourceMaker(2, (void*)RIMSource::Create);
    void* skip = &g_resourceSourceSkipNames;
    AddNamedSource(L"AUDIO_SOUND:", 1, 0x186a8, skip, 0);
    AddNamedSource(L"AUDIO_VO:", 1, 0x186a6, skip, 0);
    AddNamedSource(L"DATA:", 1, 0x186a5, skip, 0);
    AddNamedSource(L"WRITE_DATA:", 1, 0x4e27, skip, 1);
    AddNamedSource(L"ENV:", 0, 0x186a2, 0, 0);
    if (g_ClientOptions)
        game->SetTextureQuality(g_ClientOptions->texturePack.Get());
    else
        game->SetTextureQuality(1);
    AddNamedSource(L"PATCH:", 1, 100000, skip, 1);
    AddNamedSource(L"WRITE_PATCH:", 1, 0x4e25, skip, 1);
    AddNamedSource(L"OVERRIDE:", 1, 1, 0, 1);
    AddNamedSource(L"WRITE_OVERRIDE:", 1, 0, 0, 1);
    ECBase::ECString loc(*g_ClientOptions->attr118.GetValueAddress());
    AddNamedSource(ECBase::operator+(L"LOCALE:", loc) + L"\\", 1, 0x186a1, 0, 0);
    AddNamedSource(ECBase::operator+(L"WRITE_LOCALE:", loc) + L"\\", 1, 0x4e26, 0, 0);
    return true;
}

// From src/Resources/0x004C55F0_ECResMan_IsValidResourceName.cpp
// FUNCTION: 0x004C55F0
bool __cdecl ECResMan::IsValidResourceName(const ECBase::ECString& name, bool strictSingleDot)
{
    int length = name.GetLength();
    int lastDot = -1;
    if (length == 0 || length > 32)
        return false;

    for (int i = 0; i < length; ++i) {
        wchar_t c = name.CharAt(i);
        if (c == L'.') {
            if (lastDot > 0 && strictSingleDot == true)
                return false;
            lastDot = i;
        } else if ((c < L'a' || c > L'z') && (c < L'A' || c > L'Z') && (c < L'0' || c > L'9') && c != L'_' && c != L'-'
            && c != L'(' && c != L')' && c != L' ') {
            return false;
        }
    }
    if (lastDot >= 1 && length - lastDot <= 4)
        return true;
    return false;
}

// FUNCTION: 0x004C7990
ECResMan::ResMan* __cdecl Manager()
{
    if (ECResMan::Manager::s_manager == 0) {
        ECResMan::Manager::s_manager = new ECResMan::ResMan();
    }
    return ECResMan::Manager::s_manager;
}

// From src/Resources/0x004E6EE0_ECResMan_GetFileExtension.cpp
// FUNCTION: 0x004E6EE0
ECBase::ECString ECResMan::GetFileExtension(ECBase::ECString* path)
{
    int idx = path->rfind(L'.');
    if (idx != -1) {
        return path->CheckedSubstring(idx + 1, -1);
    }
    return g_emptyString;
}

// From src/Resources/0x00602B70_ECResMan_ReloadModelInstances.cpp
// FUNCTION: 0x00602B70
unsigned char __stdcall ECResMan::ReloadModelInstances(void* resource)
{
    struct Locals {
        int pad[3];
        Quaternion orientation;
        ECBase::ECDynArray<GraphicsStructures::Object*> ids;
        void* key;
        Math::Vector4f transform;
        Quaternion color;
        __forceinline Locals(void* p)
            : ids((key = p, 0))
        {
        }
    } ctx(resource);
    if (!GraphicsStructures::GraphicsStructuresManager::Get()->FillIds(resource, &ctx.ids)) {
        return 0;
    }
    Graphics::ISceneInstance* scene = g_graphics->GetScene();
    int count = ctx.ids.RawFirst() == 0 ? 0 : (ctx.ids.RawLast() - ctx.ids.RawFirst());
    Quaternion& col = ctx.orientation;
    col.x = 0.0f;
    col.y = 0.0f;
    col.z = 0.0f;
    col.w = 1.0f;
    Math::Vector4f pos;
    pos.w = 1.0f;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    NameStorage name;
    for (int i = 0; i < count; ++i) {
        Model* obj;
        GraphicsStructures::Object** entry;
        GraphicsStructures::Object** first = ctx.ids.RawFirst();
        unsigned size = first ? ctx.ids.RawLast() - first : 0;
        if ((unsigned)i < size)
            entry = first + i;
        else
            entry = &ECBase::ECDynArray<GraphicsStructures::Object*>::s_default;
        obj = reinterpret_cast<Model*>(*entry);
        Math::Vector4f* r = reinterpret_cast<ModelMethods*>(obj)->GetPosition(&ctx.transform);
        if (&pos != r) {
            pos = *r;
        }
        Quaternion* c = reinterpret_cast<ModelMethods*>(obj)->GetOrientation(&ctx.color);
        col.x = c->x;
        col.y = c->y;
        col.z = c->z;
        col.w = c->w;
        name.FUN_004C2AB0(reinterpret_cast<ModelMethods*>(obj)->GetName());
        if (scene)
            scene->RemoveObject(obj, false);
        GraphicsStructures::GraphicsStructuresManager::Get()->vf24(obj);
        delete obj;
        Model* n = GraphicsStructures::GraphicsStructuresManager::Get()->vf08(
            ctx.key, &name.get(), -1, -1, 0, &g_emptyString, &g_emptyString);
        if (n) {
            reinterpret_cast<ModelMethods*>(n)->SetPosition(&pos);
            n->SetOrientation(&col);
            scene->AddObject(n, true);
        }
    }
    return 1;
}
