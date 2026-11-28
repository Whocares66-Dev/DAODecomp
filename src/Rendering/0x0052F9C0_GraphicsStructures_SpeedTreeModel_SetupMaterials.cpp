// Integer and character backing storage preserve VC8 /GS local placement.
// Every wrapper owns an engine pool string.
#include <windows.h>
#include "Math/VectorUA4f.h"
#include "ECBase/ECString.h"
// These wrappers own real strings without changing their verified class layout.
struct MaterialString
{
    int storage[7];
    __forceinline MaterialString(const wchar_t *s)
    {
        ((ECBase::ECString *)storage)->ECBase::ECString::ECString(s);
    }
    __forceinline MaterialString(const char *s)
    {
        ((ECBase::ECString *)storage)->ECBase::ECString::ECString(s);
    }
    __forceinline ~MaterialString()
    {
        ((ECBase::ECString *)storage)->~ECString();
    }
};
struct MaterialStringTemporary
{
    wchar_t storage[14];
    __forceinline MaterialStringTemporary(const wchar_t *s)
    {
        ((ECBase::ECString *)storage)->ECBase::ECString::ECString(s);
    }
    __forceinline ~MaterialStringTemporary()
    {
        ((ECBase::ECString *)storage)->~ECString();
    }
};
struct MaterialPath
{
    wchar_t storage[14];
    __forceinline MaterialPath()
    {
        ((ECBase::ECString *)storage)->ECBase::ECString::ECString();
    }
    __forceinline ~MaterialPath()
    {
        ((ECBase::ECString *)storage)->~ECString();
    }
};
namespace String
{
void __cdecl StripPathAndExtension(ECBase::ECString *);
}
namespace Math
{
}
namespace SpeedTree
{
extern Math::VectorUA4f CameraAngles;
}
class CSpeedTreeRT
{
  public:
    class SMapBank
    {
      public:
        int pad[7];
        char *shadow;
        SMapBank();
        ~SMapBank();
    };
    void GetMapBank(SMapBank *);
};
namespace Graphics
{
class MaterialObjectInstance
{
  public:
    void SetParameter(void *, void *, int);
    void SetFloatParameter(void *, float *, bool);
    void SetVector4ArrayParameter(void *, void *, bool);
    void SetTextureParameter(const void *, const void *);
};
} // namespace Graphics
namespace GraphicsStructures
{
class SpeedTreeModel : public CSpeedTreeRT
{
  public:
    char pad0[0xacc];
    float alphaMultiplier;
    char pad1[0xb90 - 0xad0];
    int irradianceParams[4];
    char pad2[8];
    Math::VectorUA4f lightDirection, lightDiffuse;
    float treeScale;
    Math::VectorUA4f treePos, branchAmbient, frondAmbient, leafMeshAmbient, leafCardAmbient, branchDiffuse,
        frondDiffuse, leafMeshDiffuse, leafCardDiffuse, colorMultiplier, leafAngleScalars, branchDiffuseScale,
        frondDiffuseScale, leafMeshDiffuseScale, leafCardDiffuseScale;
    float leafLightingAdjust;
    char pad3[0xd00 - 0xcc0];
    Math::VectorUA4f rotationTrigValues;
    float windMatrixOffset;
    char pad4[0xd28 - 0xd14];
    Graphics::MaterialObjectInstance *branchMaterial, *frondMaterial, *leafCardMaterial, *leafMeshMaterial;
    bool CreateMaterials();
    void SetBranchMaterialMaps(void *);
    void SetFrondMaterialMaps(void *);
    bool SetupMaterials();
};
// FUNCTION: 0x0052F9C0
bool SpeedTreeModel::SetupMaterials()
{
    if (!CreateMaterials())
        return false;
    CSpeedTreeRT::SMapBank map;
    GetMapBank(&map);
    SetBranchMaterialMaps(&map);
    if (map.shadow)
    {
        MaterialPath path;
        {
            MaterialString temp(map.shadow);
            *(ECBase::ECString *)&path = *(ECBase::ECString *)&temp;
        }
        String::StripPathAndExtension((ECBase::ECString *)&path);
        if (!((ECBase::ECString *)&path)->size())
            ((ECBase::ECString *)&path)->Assign(L"SPT_Default_Shadow");
        {
            MaterialString name(L"smpSelfShadowMap");
            branchMaterial->SetTextureParameter(&name, &path);
        }
        {
            MaterialString name(L"smpSelfShadowMap");
            frondMaterial->SetTextureParameter(&name, &path);
        }
    }
    SetFrondMaterialMaps(&map);
    {
        MaterialString name(L"g_fWindMatrixOffset");
        branchMaterial->SetFloatParameter(&name, &windMatrixOffset, true);
    }
    {
        MaterialString name(L"g_vLightDir");
        branchMaterial->SetParameter(&name, &lightDirection, true);
    }
    {
        MaterialString name(L"g_vLightDiffuse");
        branchMaterial->SetParameter(&name, &lightDiffuse, true);
    }
    {
        MaterialString name(L"g_fTreeScale");
        branchMaterial->SetFloatParameter(&name, &treeScale, true);
    }
    {
        MaterialString name(L"g_vTreePos");
        branchMaterial->SetParameter(&name, &treePos, true);
    }
    {
        MaterialString name(L"g_fAlphaMultiplier");
        branchMaterial->SetFloatParameter(&name, &alphaMultiplier, true);
    }
    {
        MaterialString name(L"g_vRotationTrigValues");
        branchMaterial->SetParameter(&name, &rotationTrigValues, true);
    }
    {
        MaterialString name(L"g_vColorMultiplier");
        branchMaterial->SetParameter(&name, &colorMultiplier, true);
    }
    {
        MaterialString name(L"g_mIrradianceParams");
        branchMaterial->SetVector4ArrayParameter(&name, &irradianceParams, true);
    }
    {
        MaterialString name(L"g_fWindMatrixOffset");
        frondMaterial->SetFloatParameter(&name, &windMatrixOffset, true);
    }
    {
        MaterialString name(L"g_vLightDir");
        frondMaterial->SetParameter(&name, &lightDirection, true);
    }
    {
        MaterialString name(L"g_vLightDiffuse");
        frondMaterial->SetParameter(&name, &lightDiffuse, true);
    }
    {
        MaterialString name(L"g_fTreeScale");
        frondMaterial->SetFloatParameter(&name, &treeScale, true);
    }
    {
        MaterialString name(L"g_vTreePos");
        frondMaterial->SetParameter(&name, &treePos, true);
    }
    {
        MaterialString name(L"g_fAlphaMultiplier");
        frondMaterial->SetFloatParameter(&name, &alphaMultiplier, true);
    }
    {
        MaterialString name(L"g_vRotationTrigValues");
        frondMaterial->SetParameter(&name, &rotationTrigValues, true);
    }
    {
        MaterialString name(L"g_vColorMultiplier");
        frondMaterial->SetParameter(&name, &colorMultiplier, true);
    }
    {
        MaterialString name(L"g_mIrradianceParams");
        frondMaterial->SetVector4ArrayParameter(&name, &irradianceParams, true);
    }
    {
        MaterialString name(L"g_fWindMatrixOffset");
        leafMeshMaterial->SetFloatParameter(&name, &windMatrixOffset, true);
    }
    {
        MaterialString name(L"g_vLightDir");
        leafMeshMaterial->SetParameter(&name, &lightDirection, true);
    }
    {
        MaterialString name(L"g_vLightDiffuse");
        leafMeshMaterial->SetParameter(&name, &lightDiffuse, true);
    }
    {
        MaterialString name(L"g_fTreeScale");
        leafMeshMaterial->SetFloatParameter(&name, &treeScale, true);
    }
    {
        MaterialString name(L"g_vTreePos");
        leafMeshMaterial->SetParameter(&name, &treePos, true);
    }
    {
        MaterialString name(L"g_vRotationTrigValues");
        leafMeshMaterial->SetParameter(&name, &rotationTrigValues, true);
    }
    {
        MaterialString name(L"g_fAlphaMultiplier");
        leafMeshMaterial->SetFloatParameter(&name, &alphaMultiplier, true);
    }
    {
        MaterialString name(L"g_mIrradianceParams");
        leafMeshMaterial->SetVector4ArrayParameter(&name, &irradianceParams, true);
    }
    {
        MaterialString name(L"g_vLeafAngleScalars");
        leafMeshMaterial->SetParameter(&name, &leafAngleScalars, true);
    }
    {
        MaterialString name(L"g_vColorMultiplier");
        leafMeshMaterial->SetParameter(&name, &colorMultiplier, true);
    }
    {
        MaterialString name(L"g_fWindMatrixOffset");
        leafCardMaterial->SetFloatParameter(&name, &windMatrixOffset, true);
    }
    {
        MaterialString name(L"g_vCameraAngles");
        leafCardMaterial->SetParameter(&name, &SpeedTree::CameraAngles, true);
    }
    {
        MaterialString name(L"g_vLightDir");
        leafCardMaterial->SetParameter(&name, &lightDirection, true);
    }
    {
        MaterialString name(L"g_vLightDiffuse");
        leafCardMaterial->SetParameter(&name, &lightDiffuse, true);
    }
    {
        MaterialString name(L"g_fTreeScale");
        leafCardMaterial->SetFloatParameter(&name, &treeScale, true);
    }
    {
        MaterialString name(L"g_vTreePos");
        leafCardMaterial->SetParameter(&name, &treePos, true);
    }
    {
        MaterialString name(L"g_vRotationTrigValues");
        leafCardMaterial->SetParameter(&name, &rotationTrigValues, true);
    }
    {
        MaterialString name(L"g_fAlphaMultiplier");
        leafCardMaterial->SetFloatParameter(&name, &alphaMultiplier, true);
    }
    {
        MaterialString name(L"g_mIrradianceParams");
        leafCardMaterial->SetVector4ArrayParameter(&name, &irradianceParams, true);
    }
    {
        MaterialString name(L"g_vLeafAngleScalars");
        leafCardMaterial->SetParameter(&name, &leafAngleScalars, true);
    }
    {
        MaterialString name(L"g_vColorMultiplier");
        leafCardMaterial->SetParameter(&name, &colorMultiplier, true);
    }
    branchMaterial->SetParameter(&MaterialStringTemporary(L"g_vMaterialAmbient"), &branchAmbient, true);
    branchMaterial->SetParameter(&MaterialStringTemporary(L"g_vMaterialDiffuse"), &branchDiffuse, true);
    branchMaterial->SetParameter(&MaterialStringTemporary(L"g_vDiffuseScale"), &branchDiffuseScale, true);
    branchMaterial->SetFloatParameter(&MaterialStringTemporary(L"g_fLeafLightingAdjust"), &leafLightingAdjust, true);
    frondMaterial->SetParameter(&MaterialStringTemporary(L"g_vMaterialAmbient"), &frondAmbient, true);
    frondMaterial->SetParameter(&MaterialStringTemporary(L"g_vMaterialDiffuse"), &frondDiffuse, true);
    frondMaterial->SetParameter(&MaterialStringTemporary(L"g_vDiffuseScale"), &frondDiffuseScale, true);
    frondMaterial->SetFloatParameter(&MaterialStringTemporary(L"g_fLeafLightingAdjust"), &leafLightingAdjust, true);
    leafMeshMaterial->SetParameter(&MaterialStringTemporary(L"g_vMaterialAmbient"), &leafMeshAmbient, true);
    leafMeshMaterial->SetParameter(&MaterialStringTemporary(L"g_vMaterialDiffuse"), &leafMeshDiffuse, true);
    leafMeshMaterial->SetParameter(&MaterialStringTemporary(L"g_vDiffuseScale"), &leafMeshDiffuseScale, true);
    leafMeshMaterial->SetFloatParameter(&MaterialStringTemporary(L"g_fLeafLightingAdjust"), &leafLightingAdjust, true);
    leafCardMaterial->SetParameter(&MaterialStringTemporary(L"g_vMaterialAmbient"), &leafCardAmbient, true);
    leafCardMaterial->SetParameter(&MaterialStringTemporary(L"g_vMaterialDiffuse"), &leafCardDiffuse, true);
    leafCardMaterial->SetParameter(&MaterialStringTemporary(L"g_vDiffuseScale"), &leafCardDiffuseScale, true);
    leafCardMaterial->SetFloatParameter(&MaterialStringTemporary(L"g_fLeafLightingAdjust"), &leafLightingAdjust, true);
    return true;
}
} // namespace GraphicsStructures
