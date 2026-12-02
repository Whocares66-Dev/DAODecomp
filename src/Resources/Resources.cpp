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
// FUNCTION: 0x00402100
void EclipseGame::LoadCoreRimFiles()
{
    unsigned i = 0;
    if (Resources::s_coreRimCount > i)
    {
        do
        {
            Stub::NoOp(Resources::s_coreRimTags[i]);
            {
                ResourceStringTemporary name(Resources::s_coreRimNames[i]);
                ECResMan::Manager()->LoadRim(&name, true, 0, 0, 0x186a4, -1, -1);
            }
            Stub::NoOp(Resources::s_coreRimTags[i]);
            i++;
        } while (i < Resources::s_coreRimCount);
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

const wchar_t *Resources::s_coreRimNames[4] = {L"global.rim", L"designerscripts.rim", L"guiglobal.rim",
                                               L"globalvfx.rim"};
int Resources::s_coreRimTags[4] = {5, 5, 2, 12};
unsigned Resources::s_coreRimCount = 4;
