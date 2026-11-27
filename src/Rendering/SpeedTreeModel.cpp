#include "GraphicsStructures/SpeedTreeModel.h"
#include "SmartData/Attribute.h"
#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)
#include <xstring>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeInstance.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "Math/Float4.h"
#include "Graphics/MaterialObjectInstance.h"
#include <string.h>

namespace Graphics {
class MaterialSemantic;
}

namespace Graphics {
unsigned __int64 ParseMaterialCategory(const wchar_t* name);
}

extern float g_cutoffFade;

namespace String {
void __cdecl StripPathAndExtension(ECBase::ECString* s);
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
}

__forceinline void CopyVector(Math::VectorUA4f* dst, const Math::VectorUA4f& src)
{
    dst->Math::VectorUA4f::VectorUA4f(&src);
}

namespace std {
template<> void vector<Math::Float4>::resize(size_type);
}


// From src/Rendering/0x0052C070_GraphicsStructures_SpeedTreeModel_SetEnabled.cpp
namespace GraphicsStructures {

void GraphicsStructures::SpeedTreeModel::ScaleExtent(float* colors, float scale)
{
    if (colors) {
        colors[3] = scale * colors[3];
        colors[4] = scale * colors[4];
        colors[5] = scale * colors[5];
    }
}

// FUNCTION: 0x0052C070
void SpeedTreeModel::SetEnabled(bool enabled)
{
    if (enabled) {
        flags = flags & 0xfbffffff;
        return;
    }
    flags = flags | 0x4000000;
    return;
}

}

// From src/Rendering/0x0052CC50_GraphicsStructures_SpeedTreeModel_IsEnabled.cpp
namespace GraphicsStructures {
// FUNCTION: 0x0052CC50
bool SpeedTreeModel::IsEnabled() const
{
    unsigned char r = (unsigned char)(flags >> 0x1a);
    r = ~r;
    r = r & 1;
    return r;
}

}

// From src/Rendering/0x0052CC60_GraphicsStructures_SpeedTreeModel_UpdateAlphaMultiplier.cpp
namespace GraphicsStructures {
// FUNCTION: 0x0052CC60
void SpeedTreeModel::UpdateAlphaMultiplier()
{
    if ((flags & 0x40000000) != 0) {
        static const double s_minAlphaMultiplierCompare = 0.12;
        static const float s_minAlphaMultiplier = 0.12f;
        float fVar1;
        if (g_cutoffFade < s_minAlphaMultiplierCompare) {
            fVar1 = s_minAlphaMultiplier;
        } else {
            fVar1 = g_cutoffFade;
        }
        alphaMultiplier = fVar1;
        static unsigned __int64 s_transparentCategory = Graphics::ParseMaterialCategory(L"transparent");
        if (alphaMultiplier < 1.0f) {
            ((SmartData::Attribute<Graphics::MaterialSemantic*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)branchMaterial)->Get()->AddCategories((unsigned int)s_transparentCategory, (unsigned int)(s_transparentCategory >> 32));
            return;
        }
        ((SmartData::Attribute<Graphics::MaterialSemantic*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)branchMaterial)->Get()->RemoveCategories((unsigned int)s_transparentCategory, (unsigned int)(s_transparentCategory >> 32));
    }
}

}

// From src/Rendering/0x0052DD20_GraphicsStructures_SpeedTreeModel_ReleaseAllGeometry.cpp
namespace GraphicsStructures {
// FUNCTION: 0x0052DD20
void SpeedTreeModel::ReleaseAllGeometry()
{
    ReleaseGeometry(1);
    ReleaseGeometry(2);
    ReleaseGeometry(4);
    ReleaseGeometry(8);
    ReleaseGeometry(0x100);
}

}

// From src/Rendering/0x0052F6D0_GraphicsStructures_SpeedTreeModel_SetFrondMaterialMaps.cpp
namespace GraphicsStructures {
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

// From src/Rendering/0x00530A20_GraphicsStructures_SpeedTreeModel_FillBillboardInstance.cpp
// FUNCTION: 0x00530A20
void GraphicsStructures::SpeedTreeModel::FillBillboardInstance(void* instancePtr, void* outPtr)
{
    struct BillboardModelData {
    int pad0[0xfc / 4];
    unsigned int index;
    int pad1[(0x19c - 0x100) / 4];
    float lightScalarGlobal;
    int pad2[(0x1b0 - 0x1a0) / 4];
    float billboardScalarY;
    float billboardScalarX;
    float billboardScalarZ;
    int pad3[(0x9dc - 0x1bc) / 4];
    float unk9DC;
    float unk9E0;
    int billboardCount;
    int pad4[(0xa0c - 0x9e8) / 4];
    float unkA0C;
    };
    BillboardModelData* modelData = reinterpret_cast<BillboardModelData*>(this);
    SpeedTreeInstance* instance = static_cast<SpeedTreeInstance*>(instancePtr);
    Math::VectorUA4f*& out = reinterpret_cast<Math::VectorUA4f*&>(outPtr);
    float yaw;
    float scale;
    __declspec(align(16)) Math::Vector4f pos;
    Math::Vector4f tint;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    tint.x = 0.0f;
    tint.y = 0.0f;
    tint.z = 0.0f;
    tint.w = 0.0f;
    {
        int drawDistance;
        instance->GetBillboardParams(&pos.x, &yaw, &scale, &tint.x, &drawDistance);
    }

    const float& xLighting = modelData->billboardScalarX;
    const float& globalLighting = modelData->lightScalarGlobal;
    const float& yLighting = modelData->billboardScalarY;
    unsigned int i = 0;
    do {
        float corner = static_cast<float>(i);
        CopyVector(out, Math::VectorUA4f(pos.x, pos.y, pos.z, corner));
        out[1].x = modelData->unk9DC;
        out[1].y = modelData->unk9E0;
        out[1].z = 0.0f;
        out[1].w = 0.0f;
        out[2].x = modelData->unkA0C;
        out[2].y = (float)modelData->index;
        out[2].z = (float)modelData->billboardCount;
        out[2].w = yaw;
        float scalar = globalLighting;
        out[3].x = scalar * xLighting;
        out[3].y = yLighting * globalLighting;
        out[3].z = modelData->billboardScalarZ;
        out[3].w = scale;
        out[4].x = tint.x;
        out[4].y = tint.y;
        out[4].z = tint.z;
        out[4].w = tint.w;
        ++i;
        out += 5;
    } while (i < 4);
}

// From src/Rendering/0x00532830_GraphicsStructures_SpeedTreeModel_CreateInstance.cpp
namespace GraphicsStructures {
// FUNCTION: 0x00532830
void* SpeedTreeModel::CreateInstance()
{
    SpeedTreeInstance* p = new SpeedTreeInstance(this, instanceCount);
    instanceCount = instanceCount + 1;
    return p;
}

}

// From src/Rendering/0x005355B0_GraphicsStructures_SpeedTreeModel_SpeedTreeModel.cpp
// FUNCTION: 0x005355B0
GraphicsStructures::SpeedTreeModel::SpeedTreeModel(int modelId, void* lib)
    : library(lib), index(-1), irradianceParams(0), colorMultiplier(1.0f, 1.0f, 1.0f, 1.0f), branchMaterial(0), frondMaterial(0), leafCardMaterial(0), leafMeshMaterial(0), selectedMaterial(0), indexBufferHandles(0)
{
    unk1C0 = -1.0f;
    unk1C4 = -1.0f;
    field_0xD4C = 0;
    leafRockScalar = 0.0f;
    field_0xD50 = 0;
    leafRustleScalar = 0.0f;
    d58 = 0;
    cameraAzimuth = 0.0f;
    flags = 0;
    this->modelId = modelId;
    alphaMultiplier = 1.0f;
    instanceCount = 0;
    kindMask = 0;
    field_0xAB8 = 0;
    field_0xABC = 0;
    field_0xAC0 = 0;
    lodCounts = 0;
    currentGeometry = 0;
    windMatrixOffset = 0.0f;
    treeScale = 0.0f;
    field_0xD14 = 0;
    field_0xD18 = 0;
    field_0xD1C = 0;
    field_0xD20 = 0;
    field_0xD24 = 0;
    int local[4];
    ((Math::VectorUA4f*)branchDiffuseScale)->Math::VectorUA4f::VectorUA4f((const void*)&(((Math::VectorUA4f*)local)->Math::VectorUA4f::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f)));
    ((Math::VectorUA4f*)frondDiffuseScale)->Math::VectorUA4f::VectorUA4f((const void*)&(((Math::VectorUA4f*)local)->Math::VectorUA4f::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f)));
    ((Math::VectorUA4f*)leafMeshDiffuseScale)->Math::VectorUA4f::VectorUA4f((const void*)&(((Math::VectorUA4f*)local)->Math::VectorUA4f::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f)));
    ((Math::VectorUA4f*)leafCardDiffuseScale)->Math::VectorUA4f::VectorUA4f((const void*)&(((Math::VectorUA4f*)local)->Math::VectorUA4f::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f)));
    leafLightingAdjust = 0.0f;
    s_instanceCount = s_instanceCount + 1;
    irradianceParams.resize(0xc);
}

// From src/Rendering/0x00533DA0_GraphicsStructures_SpeedTreeModel_Compute.cpp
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
