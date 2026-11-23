#include "Resources.h"

// FUNCTION: 0x005D5DD0
std::wstring __stdcall Resources::BuildPackageFolder(const std::wstring& package, const std::wstring& alias)
{
    std::wstring path = BuildPackagePath(package);
    if (alias.size != 0)
        path.append(ECFileAccess::Aliases::Get()->Find(alias));
    else
        path.append(L"\\");
    return path;
}

