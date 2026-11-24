#include <windows.h>
#include "ECBase/ECString.h"



namespace String {
void __cdecl StripPathAndExtension(ECBase::ECString* s);
}

namespace Graphics {
class MaterialObjectInstance {
public:
    void SetTextureParameter(const void* name, const void* resourceName);
};
}

namespace GraphicsStructures {

class SpeedTreeModel {
public:
    int pad0[0xd28 / 4];
    Graphics::MaterialObjectInstance* branchMaterial;
    void SetBranchMaterialMaps(void* mapBank);
};

// FUNCTION: 0x0052F400
void SpeedTreeModel::SetBranchMaterialMaps(void* mapBank)
{
    ECBase::ECString path;
    {
        ECBase::ECString tmp(**(char***)mapBank);
        path = tmp;
    }
    String::StripPathAndExtension(&path);
    if (path.size() != 0) {
        ECBase::ECString name(L"smpDiffuseMap");
        branchMaterial->SetTextureParameter(&name, &path);
    } else {
        ECBase::ECString defaultName(L"SPT_Default_Diffuse");
        ECBase::ECString name(L"smpDiffuseMap");
        branchMaterial->SetTextureParameter(&name, &defaultName);
    }

    {
        ECBase::ECString tmp((*(char***)mapBank)[2]);
        path = tmp;
    }
    String::StripPathAndExtension(&path);
    if (path.size() != 0) {
        ECBase::ECString name(L"smpNormalMap");
        branchMaterial->SetTextureParameter(&name, &path);
    } else {
        ECBase::ECString defaultName(L"Default_FlatNM");
        ECBase::ECString name(L"smpNormalMap");
        branchMaterial->SetTextureParameter(&name, &defaultName);
    }

    {
        ECBase::ECString tmp((*(char***)mapBank)[1]);
        path = tmp;
    }
    String::StripPathAndExtension(&path);
    if (path.size() != 0) {
        ECBase::ECString name(L"smpDetailMap");
        branchMaterial->SetTextureParameter(&name, &path);
    } else {
        ECBase::ECString defaultName(L"SPT_Default_Detail");
        ECBase::ECString name(L"smpDetailMap");
        branchMaterial->SetTextureParameter(&name, &defaultName);
    }
}

}
