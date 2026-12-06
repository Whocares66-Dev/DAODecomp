#include "PCH/ResourcesPCH.h"
#include "Resources.h"
#include "CClientExoApp.h"
#include "ECFileAccess/Aliases.h"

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

// Folded default constructor (0x00451780): initializes resource to null.
Resources::Resources()
{
    resource = 0;
}

// Folded with every other "store the argument at [this]" constructor (0x008C9290).
Resources::Resources(Resource *raw)
{
    resource = raw;
}
