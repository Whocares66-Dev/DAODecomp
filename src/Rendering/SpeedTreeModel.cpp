#include "GraphicsStructures/SpeedTreeModel.h"
#include "SmartData/Attribute.h"
#include "Graphics/MaterialSemantic.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"           // verified class header (tools/adopt.py)
#include "Math/VectorUA4f.h"           // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "Math/Float4.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialPass.h"
#include "Graphics/MaterialTechnique.h"
#include <string.h>
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"

namespace Graphics
{
unsigned __int64 ParseMaterialCategory(const wchar_t *name);
}

extern float g_cutoffFade;

namespace String
{
void __cdecl StripPathAndExtension(ECBase::ECString *s);
}

namespace
{
__forceinline Graphics::MaterialObjectInstance *CreateMaterialInstance(Graphics::MaterialObjectManager *manager,
                                                                       const ECBase::ECString &name)
{
    return static_cast<Graphics::MaterialObjectInstance *>(
        manager->CreateInstance(const_cast<ECBase::ECString *>(&name)));
}

// These pointer tables are stored in the SpeedTree SDK map bank.
__forceinline const char **const &BranchMaps(const CSpeedTreeRT::SMapBank &bank)
{
    return *reinterpret_cast<const char **const *>(bank.pad00);
}

__forceinline const char ***const &LeafMaps(const CSpeedTreeRT::SMapBank &bank)
{
    return *reinterpret_cast<const char ***const *>(bank.pad00 + 0x8);
}

__forceinline const char ***const &FrondMaps(const CSpeedTreeRT::SMapBank &bank)
{
    return *reinterpret_cast<const char ***const *>(bank.pad00 + 0x10);
}

__forceinline const char **const &CompositeMaps(const CSpeedTreeRT::SMapBank &bank)
{
    return *reinterpret_cast<const char **const *>(bank.pad00 + 0x14);
}
} // namespace

__forceinline void CopyVector(Math::VectorUA4f *dst, const Math::VectorUA4f &src)
{
    dst->Math::VectorUA4f::VectorUA4f(&src);
}

template <> void std::vector<Math::Float4>::resize(size_type);

namespace GraphicsStructures
{

void GraphicsStructures::SpeedTreeModel::ScaleExtent(float *colors, float scale)
{
    if (colors)
    {
        colors[3] = scale * colors[3];
        colors[4] = scale * colors[4];
        colors[5] = scale * colors[5];
    }
}

// FUNCTION: 0x0052C070
void SpeedTreeModel::SetEnabled(bool enabled)
{
    if (enabled)
    {
        flags = flags & 0xfbffffff;
        return;
    }
    flags = flags | 0x4000000;
}

} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x0052C400
unsigned int SpeedTreeModel::GetVertexStride(int kind)
{
    switch (kind)
    {
    case 4:
        return leafCardGeometry.vertexSize;
    case 1:
        return branchGeometry.vertexSize;
    case 2:
        return frondGeometry.vertexSize;
    case 8:
        return leafMeshGeometry.vertexSize;
    case 0x100:
        return billboardGeometry.vertexSize;
    }
    return 0;
}
} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x0052C460
unsigned int SpeedTreeModel::GetVertexCount(int kind)
{
    switch (kind)
    {
    case 1:
        return branchGeometry.vertexCount;
    case 2:
        return frondGeometry.vertexCount;
    case 4:
        return leafCardGeometry.vertexCount;
    case 8:
        return leafMeshGeometry.vertexCount;
    case 0x100:
        return billboardGeometry.vertexCount;
    }
    return 0;
}
} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x0052CC50
bool SpeedTreeModel::IsEnabled() const
{
    unsigned char r = (unsigned char)(flags >> 0x1a);
    r = ~r;
    r = r & 1;
    return r;
}

} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x0052CC60
void SpeedTreeModel::UpdateAlphaMultiplier()
{
    if ((flags & 0x40000000) != 0)
    {
        static const double s_minAlphaMultiplierCompare = 0.12;
        static const float s_minAlphaMultiplier = 0.12f;
        float fVar1;
        if (g_cutoffFade < s_minAlphaMultiplierCompare)
        {
            fVar1 = s_minAlphaMultiplier;
        }
        else
        {
            fVar1 = g_cutoffFade;
        }
        alphaMultiplier = fVar1;
        static unsigned __int64 s_transparentCategory = Graphics::ParseMaterialCategory(L"transparent");
        if (alphaMultiplier < 1.0f)
        {
            ((SmartData::Attribute<Graphics::MaterialSemantic *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification> *)branchMaterial)
                ->Get()
                ->AddCategories((unsigned int)s_transparentCategory, (unsigned int)(s_transparentCategory >> 32));
            return;
        }
        ((SmartData::Attribute<Graphics::MaterialSemantic *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                               SmartData::ObserverNotification> *)branchMaterial)
            ->Get()
            ->RemoveCategories((unsigned int)s_transparentCategory, (unsigned int)(s_transparentCategory >> 32));
    }
}

} // namespace GraphicsStructures

// FUNCTION: 0x0052D870
bool GraphicsStructures::SpeedTreeModel::CreateMaterials()
{
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    if (branchMaterial)
    {
        delete branchMaterial;
    }
    branchMaterial = CreateMaterialInstance(mgr, L"SPT_Branch");
    if (!branchMaterial)
    {
        return false;
    }
    field_0xD14 = branchMaterial->FindSemantic(L"PSSM");
    field_0xD20 = branchMaterial->FindSemantic(L"DepthWrite");
    if (frondMaterial)
    {
        delete frondMaterial;
    }
    frondMaterial = CreateMaterialInstance(mgr, L"SPT_Fronds");
    if (!frondMaterial)
    {
        return false;
    }
    if (((Graphics::MaterialSemantic *)frondMaterial->GetSemantic()))
    {
        if (((Graphics::MaterialSemantic *)frondMaterial->GetSemantic())->GetTechnique())
        {
            if (((Graphics::MaterialTechnique *)((Graphics::MaterialSemantic *)frondMaterial->GetSemantic())
                     ->GetTechnique())
                    ->GetPass(0))
            {
                field_0xD4C =
                    ((Graphics::MaterialPass *)((Graphics::MaterialTechnique *)((Graphics::MaterialSemantic *)
                                                                                    frondMaterial->GetSemantic())
                                                    ->GetTechnique())
                         ->GetPass(0))
                        ->FindStateBlockEntry(9);
            }
        }
    }
    if (leafCardMaterial)
    {
        delete leafCardMaterial;
    }
    leafCardMaterial = CreateMaterialInstance(mgr, L"SPT_LeafCards");
    if (!leafCardMaterial)
    {
        return false;
    }
    if (((Graphics::MaterialSemantic *)leafCardMaterial->GetSemantic()))
    {
        if (((Graphics::MaterialSemantic *)leafCardMaterial->GetSemantic())->GetTechnique())
        {
            if (((Graphics::MaterialTechnique *)((Graphics::MaterialSemantic *)leafCardMaterial->GetSemantic())
                     ->GetTechnique())
                    ->GetPass(0))
            {
                field_0xD50 = (unsigned int *)((Graphics::MaterialPass *)((Graphics::MaterialTechnique
                                                                               *)((Graphics::MaterialSemantic *)
                                                                                      leafCardMaterial->GetSemantic())
                                                                              ->GetTechnique())
                                                   ->GetPass(0))
                                  ->FindStateBlockEntry(9);
            }
        }
    }
    field_0xD18 = leafCardMaterial->FindSemantic(L"PSSM");
    field_0xD24 = leafCardMaterial->FindSemantic(L"DepthWrite");
    if (leafMeshMaterial)
    {
        delete leafMeshMaterial;
    }
    leafMeshMaterial = CreateMaterialInstance(mgr, L"SPT_LeafMeshes");
    if (!leafMeshMaterial)
    {
        return false;
    }
    field_0xD1C = leafMeshMaterial->FindSemantic(L"PSSM");
    {
        Graphics::MaterialStateOverride *so = &leafCardMaterial->stateOverride;
        so->Reset(2);
        so->AddState(0xb, 1);
        so->AddState(5, 0xc);
        so->AddState(6, 0xd);
        so->AddState(3, 0);
    }
    {
        Graphics::MaterialStateOverride *so = &leafMeshMaterial->stateOverride;
        so->Reset(2);
        so->AddState(0xb, 1);
        so->AddState(5, 0xc);
        so->AddState(6, 0xd);
        so->AddState(3, 0);
    }
    {
        Graphics::MaterialStateOverride *so = &frondMaterial->stateOverride;
        so->Reset(2);
        so->AddState(0xb, 1);
        so->AddState(5, 0xc);
        so->AddState(6, 0xd);
        so->AddState(3, 0);
    }
    {
        Graphics::MaterialStateOverride *so = &branchMaterial->stateOverride;
        so->Reset(2);
        so->AddState(0xb, 1);
        so->AddState(5, 0xc);
        so->AddState(6, 0xd);
        so->AddState(3, 0);
    }
    return true;
}

namespace GraphicsStructures
{
// FUNCTION: 0x0052DD20
void SpeedTreeModel::ReleaseAllGeometry()
{
    ReleaseGeometry(1);
    ReleaseGeometry(2);
    ReleaseGeometry(4);
    ReleaseGeometry(8);
    ReleaseGeometry(0x100);
}

} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x0052DD60
bool SpeedTreeModel::SelectKind(int kind)
{
    void *mat;
    KindGeometry *geo;
    selectedKind = kind;
    if (!(kindMask & kind))
    {
        currentGeometry = 0;
        return false;
    }
    switch (kind)
    {
    case 1:
        mat = branchMaterial;
        geo = &branchGeometry;
        break;
    case 2:
        mat = frondMaterial;
        geo = &frondGeometry;
        break;
    default:
        goto check;
    case 4:
        mat = leafCardMaterial;
        geo = &leafCardGeometry;
        break;
    case 8:
        mat = leafMeshMaterial;
        geo = &leafMeshGeometry;
        break;
    }
    currentGeometry = geo;
    selectedMaterial = (Graphics::MaterialObjectInstance *)(mat);
check:
    if (!currentGeometry->indices.count)
    {
        currentGeometry = 0;
        return false;
    }
    return true;
}
} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x0052DFA0
void SpeedTreeModel::SetInstanceConstants(void *instance)
{
    char *src = (char *)instance;
    windMatrixOffset = *(float *)(src + 0x68);
    treeScale = *(float *)(src + 0x64);
    struct
    {
        float x, y, z, w;
    } local;
    local.x = *(float *)(src + 0x20);
    local.y = *(float *)(src + 0x24);
    local.z = *(float *)(src + 0x28);
    local.w = 1.0f;
    ((Math::VectorUA4f *)treePos)->Math::VectorUA4f::VectorUA4f(*(const Math::VectorUA4f *)&local);
    treePos[3] = *(float *)(src + 0x60);
    *(__m128 *)m0cc0 = *(__m128 *)(src + 0x90);
    *(__m128 *)m0cd0 = *(__m128 *)(src + 0xa0);
    *(__m128 *)m0ce0 = *(__m128 *)(src + 0xb0);
    *(__m128 *)m0cf0 = *(__m128 *)(src + 0xc0);
    ((Math::VectorUA4f *)rotationTrigValues)->Math::VectorUA4f::VectorUA4f(src + 0xd0);

    switch (selectedKind)
    {
    case 1:
        colorMultiplier.Set(*(float *)(src + 0x30), *(float *)(src + 0x34), *(float *)(src + 0x38),
                            *(float *)(src + 0x3c));
        return;
    case 2:
        colorMultiplier.Set(*(float *)(src + 0x40), *(float *)(src + 0x44), *(float *)(src + 0x48),
                            *(float *)(src + 0x4c));
        return;
    case 4:
    case 8:
    case 0x100:
        colorMultiplier.Set(*(float *)(src + 0x50), *(float *)(src + 0x54), *(float *)(src + 0x58),
                            *(float *)(src + 0x5c));
        return;
    }
}
} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x0052F400
void SpeedTreeModel::SetBranchMaterialMaps(void *mapBank)
{
    const CSpeedTreeRT::SMapBank &bank = *static_cast<const CSpeedTreeRT::SMapBank *>(mapBank);
    ECBase::ECString path;
    {
        ECBase::ECString tmp(BranchMaps(bank)[0]);
        path = tmp;
    }
    String::StripPathAndExtension(&path);
    if (path.size() != 0)
    {
        ECBase::ECString name(L"smpDiffuseMap");
        branchMaterial->SetTextureParameter(name, path);
    }
    else
    {
        ECBase::ECString defaultName(L"SPT_Default_Diffuse");
        ECBase::ECString name(L"smpDiffuseMap");
        branchMaterial->SetTextureParameter(name, defaultName);
    }
    {
        ECBase::ECString tmp(BranchMaps(bank)[2]);
        path = tmp;
    }
    String::StripPathAndExtension(&path);
    if (path.size() != 0)
    {
        ECBase::ECString name(L"smpNormalMap");
        branchMaterial->SetTextureParameter(name, path);
    }
    else
    {
        ECBase::ECString defaultName(L"Default_FlatNM");
        ECBase::ECString name(L"smpNormalMap");
        branchMaterial->SetTextureParameter(name, defaultName);
    }
    {
        ECBase::ECString tmp(BranchMaps(bank)[1]);
        path = tmp;
    }
    String::StripPathAndExtension(&path);
    if (path.size() != 0)
    {
        ECBase::ECString name(L"smpDetailMap");
        branchMaterial->SetTextureParameter(name, path);
    }
    else
    {
        ECBase::ECString defaultName(L"SPT_Default_Detail");
        ECBase::ECString name(L"smpDetailMap");
        branchMaterial->SetTextureParameter(name, defaultName);
    }
}
} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x0052F6D0
void SpeedTreeModel::SetFrondMaterialMaps(void *mapBank)
{
    const CSpeedTreeRT::SMapBank &bank = *static_cast<const CSpeedTreeRT::SMapBank *>(mapBank);
    ECBase::ECString path;
    {
        ECBase::ECString tmp(CompositeMaps(bank)[0]);
        path = tmp;
    }
    String::StripPathAndExtension(&path);
    if (path.size() != 0)
    {
        {
            ECBase::ECString name(L"smpDiffuseMap");
            frondMaterial->SetTextureParameter(name, path);
        }
        {
            ECBase::ECString name(L"smpDiffuseMap");
            leafCardMaterial->SetTextureParameter(name, path);
        }
        {
            ECBase::ECString name(L"smpDiffuseMap");
            leafMeshMaterial->SetTextureParameter(name, path);
        }
    }
    else
    {
        {
            ECBase::ECString tmp(LeafMaps(bank)[0][0]);
            path = tmp;
        }
        String::StripPathAndExtension(&path);
        if (path.size() == 0)
            path.Assign(L"SPT_Default_Diffuse");
        {
            ECBase::ECString name(L"smpDiffuseMap");
            leafCardMaterial->SetTextureParameter(name, path);
        }
        if (*reinterpret_cast<const unsigned int *>(bank.pad00 + 0x4) >= 3)
        {
            {
                ECBase::ECString tmp(LeafMaps(bank)[2][0]);
                path = tmp;
            }
            String::StripPathAndExtension(&path);
            if (path.size() == 0)
                path.Assign(L"SPT_Default_Diffuse");
        }
        {
            ECBase::ECString name(L"smpDiffuseMap");
            leafMeshMaterial->SetTextureParameter(name, path);
        }
        {
            ECBase::ECString tmp(FrondMaps(bank)[0][0]);
            path = tmp;
        }
        String::StripPathAndExtension(&path);
        if (path.size() == 0)
            path.Assign(L"SPT_Default_Diffuse");
        {
            ECBase::ECString name(L"smpDiffuseMap");
            frondMaterial->SetTextureParameter(name, path);
        }
    }
}
} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x00530960
void SpeedTreeModel::CreateLeafCardLodMeshes(void *buffer, unsigned int baseOffset)
{
    unsigned int count = GetNumLeafLodLevels();
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    int running = 0;
    leafCardGeometry.indices.Resize(count);
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            int n = lodCounts[i];
            void *r = 0;
            if (n != 0)
            {
                r = driver->CreateBatch(buffer, n * 3, 0, baseOffset + running, leafCardGeometry.vertexElements, 0);
            }
            running += lodCounts[i] * 3;
            void **p;
            if (i >= leafCardGeometry.indices.count)
            {
                p = &LodMeshArray::s_default;
            }
            else
            {
                p = (void **)leafCardGeometry.indices.data + i;
            }
            i = i + 1;
            *p = r;
        } while (i < count);
    }
}
} // namespace GraphicsStructures

// FUNCTION: 0x00530A20
void GraphicsStructures::SpeedTreeModel::FillBillboardInstance(void *instancePtr, void *outPtr)
{
    SpeedTreeModel *model = this;
    SpeedTreeInstance *instance = static_cast<SpeedTreeInstance *>(instancePtr);
    Math::VectorUA4f *&out = reinterpret_cast<Math::VectorUA4f *&>(outPtr);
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

    const float &xLighting = model->lightShaderParams.billboardScalarX;
    const float &globalLighting = model->lightShaderParams.lightScalarGlobal;
    const float &yLighting = model->lightShaderParams.billboardScalarY;
    unsigned int i = 0;
    do
    {
        // The vertical billboard block starts at 0xC8 in the SDK geometry.
        const char *billboard = model->billboardGeometry.sdkGeometry._Bytes;
        float corner = static_cast<float>(i);
        CopyVector(out, Math::VectorUA4f(pos.x, pos.y, pos.z, corner));
        out[1].x = (*reinterpret_cast<const float *>(billboard + 0xC8));
        out[1].y = (*reinterpret_cast<const float *>(billboard + 0xCC));
        out[1].z = 0.0f;
        out[1].w = 0.0f;
        out[2].x = (*reinterpret_cast<const float *>(billboard + 0xF8));
        out[2].y = (float)(unsigned int)model->index;
        out[2].z = (float)(*reinterpret_cast<const int *>(billboard + 0xD0));
        out[2].w = yaw;
        float scalar = globalLighting;
        out[3].x = scalar * xLighting;
        out[3].y = yLighting * globalLighting;
        out[3].z = model->lightShaderParams.billboardScalarZ;
        out[3].w = scale;
        out[4].x = tint.x;
        out[4].y = tint.y;
        out[4].z = tint.z;
        out[4].w = tint.w;
        ++i;
        out += 5;
    } while (i < 4);
}

namespace GraphicsStructures
{
// FUNCTION: 0x00532830
void *SpeedTreeModel::CreateInstance()
{
    SpeedTreeInstance *p = new SpeedTreeInstance(this, instanceCount);
    instanceCount = instanceCount + 1;
    return p;
}

} // namespace GraphicsStructures

// FUNCTION: 0x00533DA0
bool GraphicsStructures::SpeedTreeModel::Compute(CSpeedTreeRT::ELightingMethod *lightingMethods,
                                                 CSpeedTreeRT::EWindMethod *windMethods)
{
    if (flags & 0x2000000)
    {
        return false;
    }
    SetBranchLightingMethod(lightingMethods[0]);
    SetLeafLightingMethod(lightingMethods[1]);
    SetFrondLightingMethod(lightingMethods[2]);
    SetBranchWindMethod(windMethods[0]);
    SetLeafWindMethod(windMethods[1]);
    SetFrondWindMethod(windMethods[2]);
    SetTreeSize(unk1C0, unk1C4);
    if (CSpeedTreeRT::Compute(0, 1, true))
    {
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
        if (GetNumCollisionObjects() != 0)
        {
            flags |= 0x40000000;
        }
        if (name.Find(L"_bsh_", 0) >= 0 || name.Find(L"_gra_", 0) >= 0)
        {
            d58 = 1;
        }
        flags |= 0x2000000;
        return true;
    }
    return false;
}

// FUNCTION: 0x005355B0
GraphicsStructures::SpeedTreeModel::SpeedTreeModel(int modelId, void *lib)
    : library(lib), index(-1), irradianceParams(0), colorMultiplier(1.0f, 1.0f, 1.0f, 1.0f), branchMaterial(0),
      frondMaterial(0), leafCardMaterial(0), leafMeshMaterial(0), selectedMaterial(0), indexBufferHandles(0)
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
    CopyVector(reinterpret_cast<Math::VectorUA4f *>(branchDiffuseScale), Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    CopyVector(reinterpret_cast<Math::VectorUA4f *>(frondDiffuseScale), Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    CopyVector(reinterpret_cast<Math::VectorUA4f *>(leafMeshDiffuseScale), Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    CopyVector(reinterpret_cast<Math::VectorUA4f *>(leafCardDiffuseScale), Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    leafLightingAdjust = 0.0f;
    s_instanceCount = s_instanceCount + 1;
    irradianceParams.resize(0xc);
}

namespace GraphicsStructures
{
// FUNCTION: 0x00535850
SpeedTreeModel::~SpeedTreeModel()
{
    if (branchMaterial != 0)
        delete branchMaterial;
    Graphics::MaterialObjectInstance *m = frondMaterial;
    branchMaterial = 0;
    if (m != 0)
        delete m;
    m = leafCardMaterial;
    frondMaterial = 0;
    if (m != 0)
        delete m;
    m = leafMeshMaterial;
    leafCardMaterial = 0;
    if (m != 0)
        delete m;
    leafMeshMaterial = 0;
    s_instanceCount--;
    ReleaseAllGeometry();
    Graphics::GraphicsDriver *volatile driver = Graphics::GetSubmitDriver();
    unsigned int count = indexBufferHandles.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        void **h = indexBufferHandles.GetOrDefault(i);
        driver->DestroyStream((Graphics::RenderStream *)(*h));
    }
}
} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x005359F0
void SpeedTreeModel::FillVertexBuffer(void *dest, int kind)
{
    switch (kind)
    {
    case 1:
        WriteVertices(dest, branchGeometry.sdkGeometry._Bytes, &branchGeometry);
        break;
    case 2:
        WriteVertices(dest, frondGeometry.sdkGeometry._Bytes + 0x60, &frondGeometry);
        return;
    case 4:
        FillLeafCardVertices(dest, *(const LeafLod **)(leafCardGeometry.sdkGeometry._Bytes + 0xC4));
        return;
    case 8:
        FillLeafMeshVertices(dest, *(void **)(leafMeshGeometry.sdkGeometry._Bytes + 0xC4));
        return;
    }
}
} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x00535A80
void SpeedTreeModel::CreateLeafMeshLodMeshes(void *buffer, unsigned int baseOffset)
{
    unsigned int count = GetNumLeafLodLevels();
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    leafMeshGeometry.indices.Resize(count);
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            unsigned int mesh = 0;
            if (field_0xAC0 != 0)
            {
                int n;
                if (i < count - 1)
                {
                    n = field_0xAC0[i + 1] - field_0xAC0[i];
                }
                else
                {
                    n = field_0xAB8 - field_0xAC0[i];
                }
                if (n != 0)
                {
                    mesh = (unsigned int)driver->CreateIndexStream(field_0xABC + field_0xAC0[i], n * 4, 2, 1);
                    indexBufferHandles.push_back((void *)mesh);
                    mesh = (unsigned int)driver->CreateIndexedBatch((void *)mesh, buffer, n, 0, baseOffset, 0, 0,
                                                                    leafMeshGeometry.vertexElements,
                                                                    leafMeshGeometry.vertexCount, 0, 0);
                }
            }
            unsigned int *dest;
            if (i >= leafMeshGeometry.indices.count)
            {
                dest = reinterpret_cast<unsigned int *>(&LodMeshArray::s_default);
            }
            else
            {
                dest = (unsigned int *)leafMeshGeometry.indices.data + i;
            }
            *dest = mesh;
            i = i + 1;
        } while (i < count);
    }
}
} // namespace GraphicsStructures

namespace GraphicsStructures
{
// The SDK's SGeometry scratch for the call, held in dword storage: the SDK's
// own type has no byte arrays, so VC8 puts no /GS cookie in this frame (the
// header models its bytes as a char array).
class ScopedGeometry
{
    unsigned int storage[sizeof(CSpeedTreeRT::SGeometry) / sizeof(unsigned int)];

  public:
    __forceinline ScopedGeometry()
    {
        reinterpret_cast<CSpeedTreeRT::SGeometry *>(storage)->CSpeedTreeRT::SGeometry::SGeometry();
    }
    __forceinline ~ScopedGeometry()
    {
        reinterpret_cast<CSpeedTreeRT::SGeometry *>(storage)->~SGeometry();
    }
};

// FUNCTION: 0x00536E80
void SpeedTreeModel::BuildIndexBuffers(void *vertexBuffers, unsigned int baseVertex, unsigned int kind)
{
    if ((kindMask & kind) == 0)
    {
        return;
    }
    int **lists = 0;
    KindGeometry *volatile geom = 0;
    unsigned int count = 0;
    ScopedGeometry scratch;
    switch ((int)kind)
    {
    case 1:
        geom = &branchGeometry;
        lists = reinterpret_cast<int **>(branchGeometry.sdkGeometry._Bytes);
        count = GetNumBranchLodLevels();
        break;
    case 2:
        geom = &frondGeometry;
        lists = reinterpret_cast<int **>(frondGeometry.sdkGeometry._Bytes + 0x60);
        count = GetNumFrondLodLevels();
        break;
    case 4:
        CreateLeafCardLodMeshes(vertexBuffers, baseVertex);
        return;
    case 8:
        CreateLeafMeshLodMeshes(vertexBuffers, baseVertex);
        return;
    case 0x100:
        return;
    }
    {
        FixedArray<unsigned int> *indices = &geom->indices;
        indices->Resize(count);
        D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *dev = mgr->GetCurrentDriver();
        for (unsigned int i = 0; i < count; ++i)
        {
            void *value = 0;
            if (lists[1][i] != 0)
            {
                int n = *((int **)lists[2])[i];
                void *buf = dev->CreateIndexStream((const void *)*((int **)lists[3])[i], n * 4, 2, 1);
                unsigned int tmpBuf = (unsigned int)buf;
                indexBufferHandles.push_back((void *)tmpBuf);
                KindGeometry *current = geom;
                value = dev->CreateIndexedBatch(buf, vertexBuffers, n, 1, baseVertex, 0, 0, current->vertexElements,
                                                current->vertexCount, 0, 0);
            }
            LodMeshArray *array = reinterpret_cast<LodMeshArray *>(&geom->indices);
            void **dest = i >= array->count ? &LodMeshArray::s_default : &array->data[i];
            *dest = value;
        }
    }
}
} // namespace GraphicsStructures
