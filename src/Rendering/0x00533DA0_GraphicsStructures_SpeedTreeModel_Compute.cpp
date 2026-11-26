#include "GraphicsStructures/SpeedTreeModel.h"
#include <string.h>

void GraphicsStructures::SpeedTreeModel::ScaleExtent(float* colors, float scale)
{
    if (colors) {
        colors[3] = scale * colors[3];
        colors[4] = scale * colors[4];
        colors[5] = scale * colors[5];
    }
}

// FUNCTION: 0x00533DA0
bool GraphicsStructures::SpeedTreeModel::Compute(CSpeedTreeRT::ELightingMethod* lightingMethods, CSpeedTreeRT::EWindMethod* windMethods)
{
    if (flags & 0x2000000) {
        return false;
    }
    SetBranchLightingMethod(lightingMethods[0]);
    SetLeafLightingMethod(lightingMethods[1]);
    SetFrondLightingMethod(lightingMethods[2]);
    SetBranchWindMethod(windMethods[0]);
    SetLeafWindMethod(windMethods[1]);
    SetFrondWindMethod(windMethods[2]);
    SetTreeSize(unk1C0, unk1C4);
    if (CSpeedTreeRT::Compute(0, 1, true)) {
        memcpy(branchMaterialColors, GetBranchMaterial(), sizeof(branchMaterialColors));
        memcpy(leafMaterialColors, GetLeafMaterial(), sizeof(leafMaterialColors));
        memcpy(frondMaterialColors, GetFrondMaterial(), sizeof(frondMaterialColors));
        GetLightShaderParams(lightShaderParams);
        ScaleExtent(branchMaterialColors, lightShaderParams.materialAmbientScalar);
        ScaleExtent(leafMaterialColors, lightShaderParams.materialAmbientScalar);
        ScaleExtent(frondMaterialColors, lightShaderParams.materialAmbientScalar);
        SetLeafRockingState(true);
        CSpeedTreeRT::SetDropToBillboard(true);
        BuildGeometry(1);
        BuildGeometry(2);
        BuildGeometry(4);
        BuildGeometry(8);
        BuildGeometry(0x100);
        if (GetNumCollisionObjects() != 0) {
            flags |= 0x40000000;
        }
        if (name.Find(L"_bsh_", 0) >= 0 || name.Find(L"_gra_", 0) >= 0) {
            d58 = 1;
        }
        flags |= 0x2000000;
        return true;
    }
    return false;
}
