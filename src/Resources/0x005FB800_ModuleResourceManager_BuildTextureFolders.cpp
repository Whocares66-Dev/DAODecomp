#include "ECBase/ECString.h"

class ModuleResourceManager {
public:
    static void __stdcall BuildTextureFolders(int quality, ECBase::ECString& texturesFolder, ECBase::ECString& patchTexturesFolder);
};

// FUNCTION: 0x005FB800
void __stdcall ModuleResourceManager::BuildTextureFolders(int quality, ECBase::ECString& texturesFolder, ECBase::ECString& patchTexturesFolder)
{
    ECBase::ECString qualityName;
    switch (quality) {
    case 2:
        qualityName.Assign(L"high");
        break;
    default:
        qualityName.Assign(L"medium");
        break;
    }
    {
        texturesFolder = ECBase::ECString(L"textures") + "\\" + qualityName + L"\\";
    }
    {
        patchTexturesFolder = ECBase::ECString(L"textures") + "\\" + L"patch_" + qualityName + L"\\";
    }
}
