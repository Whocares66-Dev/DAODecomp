#include "PCH/ResourcesPCH.h"
#include "Resources.h"
#include "EclipseGame.h"
#include "CClientExoApp.h"
#include "ECResMan/ResourceSource.h"

void ProfileLoadTag(int);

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

// From src/Resources/0x005D5DD0_Resources_BuildPackageFolder.cpp
// FUNCTION: 0x005D5DD0
ECBase::ECString CClientExoApp::BuildPackageFolder(const ECBase::ECString &package, const ECBase::ECString &alias)
{
    ECBase::ECString path = Resources::BuildPackagePath(package);
    if (alias.size() != 0)
        path.append(ECFileAccess::Aliases::Get()->Find(alias));
    else
        path.append(L"\\");
    return path;
}

const wchar_t *Resources::s_coreRimNames[4] = {L"global.rim", L"designerscripts.rim", L"guiglobal.rim",
                                               L"globalvfx.rim"};
int Resources::s_coreRimTags[4] = {5, 5, 2, 12};
unsigned Resources::s_coreRimCount = 4;

// folded in the exe with Stub::ClearDword_0x0 (0x00451780)
__declspec(noinline) ResourceSlot::ResourceSlot() throw() : ptr(0)
{
}
