#pragma strict_gs_check(on)
#include <xstring>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace String { void __cdecl StripPathAndExtension(ECBase::ECString* s); }
namespace Graphics {
class MaterialObjectInstance {
public:
    void SetTextureParameter(const ECBase::ECString& name, const ECBase::ECString& resourceName);
};
}
namespace GraphicsStructures {
struct MapBank {
    const char** branch;
    unsigned int leafCount;
    const char*** leaves;
    unsigned int frondCount;
    const char*** fronds;
    const char** composite;
};
class SpeedTreeModel {
public:
    int pad0[0xd2c / 4];
    Graphics::MaterialObjectInstance* frondMaterial;
    Graphics::MaterialObjectInstance* leafCardMaterial;
    Graphics::MaterialObjectInstance* leafMeshMaterial;
    void SetFrondMaterialMaps(void* mapBank);
};
// FUNCTION: 0x0052F6D0
void SpeedTreeModel::SetFrondMaterialMaps(void* mapBank)
{
    const MapBank* bank = (const MapBank*)mapBank;
    ECBase::ECString path;
    { ECBase::ECString tmp(bank->composite[0]); path = tmp; }
    String::StripPathAndExtension(&path);
    if (path.size() != 0) {
        { ECBase::ECString name(L"smpDiffuseMap"); frondMaterial->SetTextureParameter(name, path); }
        { ECBase::ECString name(L"smpDiffuseMap"); leafCardMaterial->SetTextureParameter(name, path); }
        { ECBase::ECString name(L"smpDiffuseMap"); leafMeshMaterial->SetTextureParameter(name, path); }
    } else {
        { ECBase::ECString tmp(bank->leaves[0][0]); path = tmp; }
        String::StripPathAndExtension(&path);
        if (path.size() == 0) path.Assign(L"SPT_Default_Diffuse");
        { ECBase::ECString name(L"smpDiffuseMap"); leafCardMaterial->SetTextureParameter(name, path); }
        if (bank->leafCount >= 3) {
            { ECBase::ECString tmp(bank->leaves[2][0]); path = tmp; }
            String::StripPathAndExtension(&path);
            if (path.size() == 0) path.Assign(L"SPT_Default_Diffuse");
        }
        { ECBase::ECString name(L"smpDiffuseMap"); leafMeshMaterial->SetTextureParameter(name, path); }
        { ECBase::ECString tmp(bank->fronds[0][0]); path = tmp; }
        String::StripPathAndExtension(&path);
        if (path.size() == 0) path.Assign(L"SPT_Default_Diffuse");
        { ECBase::ECString name(L"smpDiffuseMap"); frondMaterial->SetTextureParameter(name, path); }
    }
}
}




