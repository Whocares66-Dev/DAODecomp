#include "ECResMan.h"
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

extern ECBase::ECString g_emptyString;

#include "Eclipse/IGraphicsInternal.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"

#include "AddInsManager.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "GdaStore.h"
#include "CRules.h"
#include "CSAreaList.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "TexManager/TextureManager.h"
#include "Stub.h"

extern CRules *g_rules;

extern Eclipse::IGraphicsInternal *g_graphics;

static __forceinline void CopyOrientation(Quaternion &out, const Quaternion &orientation)
{
    out.x = orientation.x;
    out.y = orientation.y;
    out.z = orientation.z;
    out.w = orientation.w;
}

std::vector<ECBase::ECString> g_resourceSourceSkipNames(0);

extern CClientOptions *g_ClientOptions;

static __forceinline void AddNamedSource(const ECBase::ECString &name, unsigned flag, int priority, void *skip, int p6)
{
    ECResMan::Manager()->AddSource(const_cast<ECBase::ECString *>(&name), flag, (void *)priority, skip, 0, (void *)p6,
                                   0);
}

// FUNCTION: 0x0040DFF0
bool __fastcall ECResMan::SetUpSources(EclipseGame *game)
{
    g_resourceSourceSkipNames.push_back(L"toolset");
    g_resourceSourceSkipNames.push_back(L"resmetrics");
    ECResMan::Manager()->RegisterSourceMaker(0, (void *)DirectorySource::CreateLoose);
    ECResMan::Manager()->RegisterSourceMaker(3, (void *)ErfSource::Create);
    ECResMan::Manager()->RegisterSourceMaker(1, (void *)DirectorySource::CreateTree);
    ECResMan::Manager()->RegisterSourceMaker(2, (void *)RIMSource::Create);
    void *skip = &g_resourceSourceSkipNames;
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
bool __cdecl ECResMan::IsValidResourceName(const ECBase::ECString &name, bool strictSingleDot)
{
    int length = name.GetLength();
    int lastDot = -1;
    if (length == 0 || length > 32)
        return false;

    for (int i = 0; i < length; ++i)
    {
        wchar_t c = name.CharAt(i);
        if (c == L'.')
        {
            if (lastDot > 0 && strictSingleDot == true)
                return false;
            lastDot = i;
        }
        else if ((c < L'a' || c > L'z') && (c < L'A' || c > L'Z') && (c < L'0' || c > L'9') && c != L'_' && c != L'-' &&
                 c != L'(' && c != L')' && c != L' ')
        {
            return false;
        }
    }
    if (lastDot >= 1 && length - lastDot <= 4)
        return true;
    return false;
}

// FUNCTION: 0x004C7990
ECResMan::ResMan *ECResMan::Manager()
{
    static ResMan *s_manager;
    if (s_manager == 0)
    {
        s_manager = new ResMan();
    }
    return s_manager;
}

// FUNCTION: 0x004CC230
void ECResMan::GpuRimName(ECBase::ECString *name)
{
    int start = name->find_last_of(L"\\:", ECBase::ECString::npos);
    if (start >= 0)
    {
        *name = name->CheckedSubstring(start + 1, ECBase::ECString::npos);
    }
    int dot = name->rfind(L'.');
    if (dot >= 0)
    {
        name->Insert(L".gpu", dot);
        return;
    }
    name->Assign(L"");
}

// FUNCTION: 0x004CC2F0
bool ECResMan::IsGpuRimName(const ECBase::ECString *name)
{
    return name->ToLowerAscii().Find(L".gpu.rim", 0) != -1;
}

// From src/Resources/0x004E6EE0_ECResMan_GetFileExtension.cpp
// FUNCTION: 0x004E6EE0
ECBase::ECString ECResMan::GetFileExtension(ECBase::ECString *path)
{
    int idx = path->rfind(L'.');
    if (idx != -1)
    {
        return path->CheckedSubstring(idx + 1, -1);
    }
    return g_emptyString;
}

// From src/Resources/0x00602B70_ECResMan_ReloadModelInstances.cpp
// FUNCTION: 0x00602B70
unsigned char __stdcall ECResMan::ReloadModelInstances(void *resource)
{
    struct Locals
    {
        int pad[3];
        Quaternion orientation;
        ECBase::ECDynArray<GraphicsStructures::Object *> ids;
        void *key;
        __forceinline Locals(void *p) : ids((key = p, 0))
        {
        }
    } ctx(resource);
    if (!GraphicsStructures::GraphicsStructuresManager::Get()->FindObjectsByModelName(resource, &ctx.ids))
    {
        return 0;
    }
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    int count = ctx.ids.RawFirst() == 0 ? 0 : (ctx.ids.RawLast() - ctx.ids.RawFirst());
    Quaternion &col = ctx.orientation;
    col.x = 0.0f;
    col.y = 0.0f;
    col.z = 0.0f;
    col.w = 1.0f;
    Math::Vector4f pos;
    pos.w = 1.0f;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    ECBase::ECString name;
    for (int i = 0; i < count; ++i)
    {
        Graphics::IBaseObject *obj;
        GraphicsStructures::Object **entry;
        GraphicsStructures::Object **first = ctx.ids.RawFirst();
        unsigned size = first ? ctx.ids.RawLast() - first : 0;
        if ((unsigned)i < size)
            entry = first + i;
        else
            entry = &ECBase::ECDynArray<GraphicsStructures::Object *>::s_default;
        obj = reinterpret_cast<Graphics::IBaseObject *>(*entry);
        pos = obj->GetPlace();
        CopyOrientation(col, obj->GetOrientation());
        name = *static_cast<const ECBase::ECString *>(obj->slot02());
        if (scene)
            scene->RemoveObject(obj, false);
        GraphicsStructures::GraphicsStructuresManager::Get()->UnregisterObject(obj);
        delete obj;
        Graphics::IBaseObject *n = static_cast<Graphics::IBaseObject *>(
            GraphicsStructures::GraphicsStructuresManager::Get()->CreateObjectFromArgs(ctx.key, &name, -1, -1, 0,
                                                                                       &g_emptyString, &g_emptyString));
        if (n)
        {
            n->SetPlace(&pos);
            n->SetOrientation(&col);
            scene->AddObject(n, true);
        }
    }
    return 1;
}

// This call site passes the module in ECX. The shared implementation uses only
// the stack argument.
typedef unsigned char(__thiscall *ReloadModelFn)(CCModule *, void *);

// FUNCTION: 0x006031C0
void __cdecl ECResMan::ReloadChangedResources(bool flag)
{
    ECBase::ECDynArray<ECBase::ECString> names(0);
    names.push_back(L"PATCH:");
    names.push_back(L"ADDINS:");
    names.push_back(L"BUILD_ADDINS:");
    reinterpret_cast<AddInsManager *>(EclipseGame::Get())->LoadAddInsXml(flag);
    if (flag && EclipseGame::Get())
    {
        OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
        reinterpret_cast<Stub *>(online)->NoOp();
    }
    ECBase::ECDynArray<ECBase::ECString> *changed =
        static_cast<ECBase::ECDynArray<ECBase::ECString> *>(Manager()->RescanDirectorySources(&names));
    if (changed)
    {
        bool reloadTextures = false;
        ECBase::ECString name;
        ECBase::ECString ext;
        const unsigned int count = changed->InlineSize();
        for (unsigned int i = 0; i < count; ++i)
        {
            name = (*changed)[i];
            unsigned int pos = name.find(L'.', 0);
            if (pos != ECBase::ECString::npos)
            {
                ext = name.CheckedSubstring(pos + 1, 3);
                if (ext == L"msh" || ext == L"mmh" || ext == L"phy" || ext == "skl")
                {
                    name = name.Left(pos);
                    if (g_clientExoApp && g_clientExoApp->GetModule())
                    {
                        ReloadModelFn reload = reinterpret_cast<ReloadModelFn>(&ECResMan::ReloadModelInstances);
                        reload(g_clientExoApp->GetModule(), &name);
                    }
                }
                else if (ext == L"dds" || ext == L"xds" || ext == L"tga")
                {
                    reloadTextures = true;
                }
                else
                {
                    (void)(ext == L"gda");
                }
            }
        }
        delete changed;
        if (reloadTextures == true)
        {
            TexManager::TextureManager *tm = TexManager::TextureManager::Get();
            tm->ReloadTextures(false);
        }
        if (g_rules)
        {
            g_rules->gdaStore->LoadEnvironmentTables();
            g_rules->gdaStore->Load();
        }
        if (EclipseGame::Get() && EclipseGame::Get()->GetOnlineFeatures()->offerMgr)
        {
            EclipseGame::Get()->GetOnlineFeatures()->offerMgr->ReloadOffers();
        }
        if (g_clientExoApp && g_clientExoApp->GetModule())
        {
            if (CSAreaList *area = g_clientExoApp->GetModule()->areaList)
            {
                area->CollectPRCScripts();
                area->RunPRCScripts();
            }
        }
    }
}
