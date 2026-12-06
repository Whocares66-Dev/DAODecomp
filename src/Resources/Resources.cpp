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
