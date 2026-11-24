#include "Resources.h"

// FUNCTION: 0x005D5DD0
ECBase::ECString __stdcall Resources::BuildPackageFolder(const ECBase::ECString& package, const ECBase::ECString& alias)
{
    ECBase::ECString path = BuildPackagePath(package);
    if (!alias.empty())
        path.append(ECFileAccess::Aliases::Get()->Find(alias));
    else
        path.append(L"\\");
    return path;
}

