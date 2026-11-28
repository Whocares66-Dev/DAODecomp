#include "Resources.h"
#include "EclipseGame.h"
#include "CClientExoApp.h"
#include "ECResMan/ResourceSource.h"

#include <stddef.h>
namespace
{
typedef Resources StdLayoutClass0;
typedef char StdOffset0_resource[offsetof(StdLayoutClass0, resource) == 0x0 ? 1 : -1];
} // namespace

// Literal temporaries use integer storage to preserve VC8's original /GS
// classification.
class ResourceStringTemporary
{
    int storage[7];

  public:
    __forceinline ResourceStringTemporary(const wchar_t *const &text)
    {
        reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString(text);
    }
    __forceinline ~ResourceStringTemporary()
    {
        reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::~ECString();
    }
    __forceinline ECBase::ECString *operator&()
    {
        return reinterpret_cast<ECBase::ECString *>(storage);
    }
};
// From src/Resources/0x00402100_Resources_LoadCoreRimFiles.cpp
// FUNCTION: 0x00402100
void __fastcall Resources::LoadCoreRimFiles(EclipseGame *)
{
    unsigned i = 0;
    if (s_coreRimCount > i)
    {
        do
        {
            Stub::NoOp(s_coreRimTags[i]);
            {
                ResourceStringTemporary name(s_coreRimNames[i]);
                ECResMan::Manager()->LoadRim(&name, true, 0, 0, 0x186a4, -1, -1);
            }
            Stub::NoOp(s_coreRimTags[i]);
            i++;
        } while (i < s_coreRimCount);
    }
}

// From src/Resources/0x004021C0_Resources_AreCoreRimFilesLoaded.cpp
// FUNCTION: 0x004021C0
bool Resources::AreCoreRimFilesLoaded()
{
    int state;
    bool result = true;
    unsigned i;
    for (i = 0; i < s_coreRimCount; i++)
    {
        const wchar_t *nm = s_coreRimNames[i];
        {
            ResourceStringTemporary name(nm);
            state = ECResMan::Manager()->GetRimLoadState(&name);
        }
        if (state == 1)
        {
            result = false;
            break;
        }
    }
    return result;
}

// From src/Resources/0x004D5530_Resources_State.cpp
// FUNCTION: 0x004D5530
int Resources::State()
{
    int result = 0;
    if (resource != 0)
        result = resource->UpdateLoadState();
    return result;
}

// From src/Resources/0x004D5540_Resources_LockSource.cpp
// FUNCTION: 0x004D5540
int Resources::LockSource()
{
    if (resource != 0)
    {
        ECResMan::ResourceSource *s = resource->source;
        if (s != 0)
        {
            if (s->Lock(false))
                return true;
        }
    }
    return false;
}

// From src/Resources/0x004D5570_Resources_UnlockSource.cpp
// FUNCTION: 0x004D5570
int Resources::UnlockSource()
{
    if (resource != 0)
    {
        if (resource->source != 0)
        {
            if (resource->source->Unlock())
                return 1;
        }
    }
    return 0;
}

// From src/Resources/0x004D55A0_Resources_GetSourceName.cpp
// FUNCTION: 0x004D55A0
ECBase::ECString Resources::GetSourceName()
{
    ECBase::ECString result;
    if (resource != 0 && resource->source != 0)
        result = resource->source->name;
    return result;
}

// From src/Resources/0x004D5630_Resources_SourceIsRim.cpp
// FUNCTION: 0x004D5630
bool Resources::SourceIsRim()
{
    if (resource != 0)
    {
        ECResMan::ResourceSource *w = resource->source;
        if (w != 0)
        {
            ResourceStringTemporary name(L".rim");
            bool r = w->name.EndsWithNoCase(*reinterpret_cast<const ECBase::ECString *>(&name), 4);
            return r;
        }
    }
    return false;
}

// From src/Resources/0x004D56D0_Resources_Data.cpp
// FUNCTION: 0x004D56D0
void *Resources::Data()
{
    void *result = 0;
    if ((unsigned char)LockSource())
    {
        result = resource->GetBuffer();
        UnlockSource();
        if (result != 0)
            return result;
    }
    ECBase::ECString name;
    int state = resource->UpdateLoadState();
    ECBase::ECString *str = (ECBase::ECString *)&name;
    switch (state)
    {
    case 0:
        str->Assign(L"Not Loaded");
        break;
    case 1:
        str->Assign(L"Loading");
        break;
    case 2:
        str->Assign(L"Loaded");
        break;
    case 3:
        str->Assign(L"Error On Load");
        break;
    }
    return result;
}

// From src/Resources/0x004D57B0_Resources_Size.cpp
// FUNCTION: 0x004D57B0
int Resources::Size()
{
    int result = 0;
    if ((unsigned char)LockSource())
    {
        result = resource->length;
        UnlockSource();
    }
    return result;
}

// From src/Resources/0x004D57D0_Resources_GetName.cpp
// FUNCTION: 0x004D57D0
ECBase::ECString Resources::GetName()
{
    ECBase::ECString result;
    if ((unsigned char)LockSource())
    {
        result = resource->name;
        UnlockSource();
    }
    return result;
}

// From src/Resources/0x004D5860_Resources_Release.cpp
// FUNCTION: 0x004D5860
void Resources::Release()
{
    if (resource != 0)
    {
        if ((unsigned char)LockSource())
        {
            void *r = resource;
            ECResMan::Manager()->ReleaseResource(r);
            UnlockSource();
            resource = 0;
        }
    }
}

// From src/Resources/0x004D58A0_Resources_Assign.cpp
// FUNCTION: 0x004D58A0
void Resources::Assign(void *other)
{
    if (*(Resource **)other != resource)
    {
        if (resource != 0)
            Release();
        resource = *(Resource **)other;
        if ((unsigned char)LockSource())
        {
            resource->AddReference();
            UnlockSource();
        }
    }
}

// From src/Resources/0x004D58E0_Resources_Resources_copy.cpp
// FUNCTION: 0x004D58E0
void *Resources::Resources_copy(void *other)
{
    resource = 0;
    Assign(other);
    return this;
}

// From src/Resources/0x004D5900_Resources_operator.cpp
// FUNCTION: 0x004D5900
Resources &Resources::operator=(const Resources &other)
{
    Assign(const_cast<Resources *>(&other));
    return *this;
}

// From src/Resources/0x004D5960_Resources_WaitLoaded.cpp
// FUNCTION: 0x004D5960
bool Resources::WaitLoaded(Resources *self)
{
    int s = self->State();
    if (s == 1)
    {
        do
        {
            Multithreading::Yield();
            s = self->State();
        } while (s == 1);
    }
    if (s == 2)
        return true;
    self->Release();
    return false;
}

// From src/Resources/0x004D5A50_Resources_FindNoWait.cpp
// FUNCTION: 0x004D5A50
void *Resources::FindNoWait(void *out, void *name, unsigned int mode)
{
    volatile int guard = 0;
    void *value = 0;
    if (((ResName *)name)->unk14 != 0)
    {
        value = ECResMan::Manager()->FindResource(name, (void *)mode, 0, false);
    }
    ((Stub *)out)->SetDword_0x0((unsigned int)value);
    return out;
}

// From src/Resources/0x004D5A90_Resources_FindFast.cpp
// FUNCTION: 0x004D5A90
void *Resources::FindFast(void *out, void *name)
{
    volatile int slot = 0;
    void *result = 0;
    if (*(int *)((char *)name + 0x14) != 0)
    {
        int type = DAT_00AF0464;
        ECResMan::ResMan *mgr = ECResMan::Manager(name, type, 0, 1);
        result = mgr->FindResource();
    }
    ((Stub *)out)->SetDword_0x0((unsigned int)result);
    return out;
}

// From src/Resources/0x004D5BA0_Resources_Find.cpp
// FUNCTION: 0x004D5BA0
Resources Resources::Find(void *name, unsigned int mode)
{
    bool graphics = Multithreading::GetCurrentThreadId() == g_graphicsThreadId;
    if (graphics && g_clientExoApp)
    {
        if (g_clientExoApp->GetGameMode() == 0 || g_clientExoApp->GetGameMode() == 1)
            return FindFast(name);
    }
    Resources local = FindNoWait(name, mode);
    if (local.resource != 0)
        WaitLoaded(&local);
    return local;
}

// From src/Resources/0x005D4550_Resources_BuildModulePath.cpp
// FUNCTION: 0x005D4550
ECBase::ECString __stdcall Resources::BuildModulePath(const ECBase::ECString &name, unsigned char forWrite)
{
    ECBase::ECString result;
    AddInsManager *mgr = EclipseGame::Get()->GetAddInManager();
    if (mgr->IsModuleAddInEnabled(name) == true)
    {
        bool a, b, flag;
        mgr->FindAddInFolder(name, &a, &b, &flag);
        if (flag)
            result = (L"BUILD_ADDINS:" + name) + L"\\" + L"Module";
        else
            result = (L"ADDINS:" + name) + L"\\" + L"Module";
    }
    else
    {
        if (forWrite)
            result = (L"WRITE_MODULES:" + name);
        else
            result = (L"MODULES:" + name);
    }
    return result;
}

// From src/Resources/0x005D4740_Resources_BuildPackagePath.cpp
// FUNCTION: 0x005D4740
void *__stdcall Resources::BuildPackagePath(void *out, void *name)
{
    volatile int state = 0;
    FUN_004C35F0(out, L"PACKAGES:", name);
    return out;
}

// From src/Resources/0x005D5DD0_Resources_BuildPackageFolder.cpp
// FUNCTION: 0x005D5DD0
ECBase::ECString __stdcall Resources::BuildPackageFolder(const ECBase::ECString &package, const ECBase::ECString &alias)
{
    ECBase::ECString path = BuildPackagePath(package);
    if (alias.size() != 0)
        path.append(ECFileAccess::Aliases::Get()->Find(alias));
    else
        path.append(L"\\");
    return path;
}

// From src/Resources/0x00A3D200_Resources_Resources.cpp
// FUNCTION: 0x00A3D200
Resources::Resources()
{
    reinterpret_cast<Stub *>(this)->ClearDword_0x0();
}
