#include "GraphicsStructures/SpeedTreeModel.h"
#include "CSpeedWind.h"
#include "Resources.h"

extern unsigned int DAT_00AF046C;

// FUNCTION: 0x00531B80
bool GraphicsStructures::SpeedTreeModel::LoadTree(const ECBase::ECString& name, CSpeedWind* speedWind, float width, float height)
{
    if ((flags & 0x1000000) != 0) {
        return false;
    }
    this->name = name;
    ECBase::ECString path(name);
    EnsureSptExtension(&path);
    Resources res = Resources::Find(&path, DAT_00AF046C);
    if (!res.resource) {
        return false;
    }
    if (speedWind) {
        CSpeedTreeRT::SetNumWindMatrices(speedWind->GetNumWindMatrices());
    }
    unk1C0 = width;
    unk1C4 = height;
    bool failed = false;
    if (CSpeedTreeRT::LoadTree(res.Data(), res.Size())) {
        failed = !SetupMaterials();
    } else {
        failed = true;
    }
    if (failed) {
        ECBase::ECString err(CSpeedTreeRT::GetCurrentError());
        return false;
    }
    flags |= 0x1000000;
    return true;
}
