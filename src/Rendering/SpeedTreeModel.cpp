#include "GraphicsStructures/SpeedTreeModel.h"
#include "GraphicsStructures/LeafLod.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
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
#include "Math/Vector3.h"
#include "SpeedTree.h"
#include <math.h>

namespace Math
{
void FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count);
}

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
// FUNCTION: 0x0052C5B0
void SpeedTreeModel::FillLeafCardVertices(void *dest, const LeafLod *leaves)
{
    if ((kindMask & 4) != 0)
    {
        unsigned int numLods = GetNumLeafLodLevels();
        unsigned int numWindAngles = library->winds[0].GetNumLeafAngleMatrices();
        leafRockScalar = leaves->leafRockScalar;
        leafRustleScalar = leaves->leafRustleScalar;
        unsigned int outputOffset = 0;
        for (unsigned int lod = 0; lod < numLods; ++lod)
        {
            const LeafLod &leaf = leaves[lod];
            unsigned int lodBytes = 0;
            unsigned int count = leaf.numLeaves;
            int cornerOrder[6] = {0, 1, 2, 0, 2, 3};
            lodBytes = cornerOrder[0];
            for (unsigned int i = 0; i < count; ++i)
            {
                const LeafCard *card = &leaf.cards[leaf.cardIndices[i]];
                if (card->mesh == 0)
                {
                    unsigned int cardBytes = 0;
                    unsigned int vertexIndex = 0;
                    do
                    {
                        unsigned short *vertex = reinterpret_cast<unsigned short *>(
                            static_cast<char *>(dest) + cardBytes + lodBytes + outputOffset);
                        int cornerIndex = cornerOrder[vertexIndex];
                        float position[4];
                        position[0] = leaf.centerCoords[i * 3];
                        position[1] = leaf.centerCoords[i * 3 + 1];
                        position[2] = leaf.centerCoords[i * 3 + 2];
                        position[3] = 1.0f;
                        Math::FloatsToHalfFloats(vertex, position, 4);
                        const float *nrm = &leaf.cornerCoords[(cornerIndex + i * 4) * 3];
                        float normal[4];
                        normal[0] = nrm[0];
                        normal[1] = nrm[1];
                        normal[2] = nrm[2];
                        normal[3] = 1.0f;
                        Math::FloatsToHalfFloats(vertex + 4, normal, 4);
                        const float *uv = &card->texCoords[cornerIndex * 2];
                        float texture[4];
                        texture[0] = uv[0];
                        texture[1] = uv[1];
                        texture[2] = (float)cornerIndex;
                        texture[3] = 1.0f;
                        Math::FloatsToHalfFloats(vertex + 8, texture, 4);
                        float dimensions[4];
                        dimensions[0] = card->width;
                        dimensions[1] = card->height;
                        dimensions[2] = card->pivotX - 0.5;
                        dimensions[3] = card->pivotY - 0.5;
                        Math::FloatsToHalfFloats(vertex + 12, dimensions, 4);
                        float angles[4];
                        angles[0] = card->angleX * 0.01745328f;
                        angles[1] = card->angleY * 0.01745328f;
                        angles[2] = (float)(i % numWindAngles);
                        angles[3] = leaf.windWeights[i];
                        Math::FloatsToHalfFloats(vertex + 16, angles, 4);
                        float wind[4];
                        wind[0] = (float)leaf.windMatrices1[i];
                        wind[1] = leaf.windWeights1[i];
                        wind[2] = (float)leaf.windMatrices2[i];
                        wind[3] = leaf.windWeights2[i];
                        Math::FloatsToHalfFloats(vertex + 20, wind, 4);
                        cardBytes += leafCardGeometry.vertexSize;
                        ++vertexIndex;
                    } while (vertexIndex < 6);
                    lodBytes += cardBytes;
                }
            }
            outputOffset += lodBytes;
        }
    }
}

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
    const SpeedTreeInstance *src = static_cast<const SpeedTreeInstance *>(instance);
    windMatrixOffset = src->windMatrixOffset;
    treeScale = src->scale;
    Math::Float4 local;
    local.x = src->position.x;
    local.y = src->position.y;
    local.z = src->position.z;
    local.w = 1.0f;
    ((Math::VectorUA4f *)treePos)->Math::VectorUA4f::VectorUA4f(*(const Math::VectorUA4f *)&local);
    treePos[3] = src->yaw;
    *(__m128 *)m0cc0 = src->renderTransform[0];
    *(__m128 *)m0cd0 = src->renderTransform[1];
    *(__m128 *)m0ce0 = src->renderTransform[2];
    *(__m128 *)m0cf0 = src->renderTransform[3];
    ((Math::VectorUA4f *)rotationTrigValues)->Math::VectorUA4f::VectorUA4f(src->yawVector);

    switch (selectedKind)
    {
    case 1:
        colorMultiplier.Set(src->tint.x, src->tint.y, src->tint.z, src->tint.w);
        return;
    case 2:
        colorMultiplier.Set(src->tintFrond.x, src->tintFrond.y, src->tintFrond.z, src->tintFrond.w);
        return;
    case 4:
    case 8:
    case 0x100:
        colorMultiplier.Set(src->tintLeaf.x, src->tintLeaf.y, src->tintLeaf.z, src->tintLeaf.w);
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
        ECBase::ECString tmp(bank.branchMaps[0]);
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
        ECBase::ECString tmp(bank.branchMaps[2]);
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
        ECBase::ECString tmp(bank.branchMaps[1]);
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
        ECBase::ECString tmp(bank.compositeMaps[0]);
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
            ECBase::ECString tmp(bank.leafMaps[0][0]);
            path = tmp;
        }
        String::StripPathAndExtension(&path);
        if (path.size() == 0)
            path.Assign(L"SPT_Default_Diffuse");
        {
            ECBase::ECString name(L"smpDiffuseMap");
            leafCardMaterial->SetTextureParameter(name, path);
        }
        if (bank.leafMapCount >= 3)
        {
            {
                ECBase::ECString tmp(bank.leafMaps[2][0]);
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
            ECBase::ECString tmp(bank.frondMaps[0][0]);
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
        const CSpeedTreeRT::SGeometry &billboard = model->billboardGeometry.sdkGeometry;
        float corner = static_cast<float>(i);
        CopyVector(out, Math::VectorUA4f(pos.x, pos.y, pos.z, corner));
        out[1].x = billboard.billboardWidth;
        out[1].y = billboard.billboardHeight;
        out[1].z = 0.0f;
        out[1].w = 0.0f;
        out[2].x = billboard.billboardScale;
        out[2].y = (float)(unsigned int)model->index;
        out[2].z = (float)(int)billboard.billboardCount;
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
GraphicsStructures::SpeedTreeModel::SpeedTreeModel(int modelId, SpeedTreeLibrary *lib)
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
        WriteVertices(dest, &branchGeometry.sdkGeometry.indexed[0], &branchGeometry);
        break;
    case 2:
        WriteVertices(dest, &frondGeometry.sdkGeometry.indexed[1], &frondGeometry);
        return;
    case 4:
        FillLeafCardVertices(dest, leafCardGeometry.sdkGeometry.leafLods);
        return;
    case 8:
        FillLeafMeshVertices(dest, leafMeshGeometry.sdkGeometry.leafLods);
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
// FUNCTION: 0x00536E80
void SpeedTreeModel::BuildIndexBuffers(void *vertexBuffers, unsigned int baseVertex, unsigned int kind)
{
    if ((kindMask & kind) == 0)
    {
        return;
    }
    const CSpeedTreeRT::SGeometry::IndexedGeometry *lists = 0;
    KindGeometry *volatile geom = 0;
    unsigned int count = 0;
    CSpeedTreeRT::SGeometry scratch;
    switch ((int)kind)
    {
    case 1:
        geom = &branchGeometry;
        lists = &branchGeometry.sdkGeometry.indexed[0];
        count = GetNumBranchLodLevels();
        break;
    case 2:
        geom = &frondGeometry;
        lists = &frondGeometry.sdkGeometry.indexed[1];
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
            if (lists->stripCounts[i] != 0)
            {
                int n = lists->stripLengths[i][0];
                void *buf = dev->CreateIndexStream(lists->strips[i][0], n * 4, 2, 1);
                unsigned int tmpBuf = (unsigned int)buf;
                indexBufferHandles.push_back((void *)tmpBuf);
                KindGeometry *current = geom;
                value = dev->CreateIndexedBatch(buf, vertexBuffers, n, 1, baseVertex, 0, 0, current->vertexElements,
                                                current->vertexCount, 0, 0);
            }
            Core::PointerArray *array = &geom->indices;
            void **dest = i >= array->count ? &LodMeshArray::s_default : &static_cast<void **>(array->data)[i];
            *dest = value;
        }
    }
}
} // namespace GraphicsStructures

// FUNCTION: 0x0052C4C0
void GraphicsStructures::SpeedTreeModel::ReleaseGeometry(unsigned int kind)
{
    unsigned int *p;
    switch (kind)
    {
    case 1:
        DeleteBranchGeometry();
        break;
    case 2:
        DeleteFrondGeometry();
        break;
    case 4:
        flags = flags | 0x10000;
        break;
    case 8:
        flags = flags | 0x20000;
        break;
    }
    if ((flags & 0x30000) == 0x30000)
    {
        DeleteLeafGeometry();
        if (field_0xABC != 0)
        {
            delete[] field_0xABC;
            field_0xABC = 0;
        }
        if (field_0xAC0 != 0)
        {
            delete[] field_0xAC0;
            field_0xAC0 = 0;
        }
        if (lodCounts != 0)
        {
            delete[] lodCounts;
            lodCounts = 0;
        }
        p = &flags;
        *p = *p & 0xfdfcffff;
        return;
    }
    p = &flags;
    *p = *p & 0xfdffffff;
    return;
}

extern Math::Vector4f g_treeColorLevelTint;

// FUNCTION: 0x00530DB0
void GraphicsStructures::SpeedTreeModel::UpdateShaderConstants()
{
    reinterpret_cast<Math::VectorUA4f *>(lightDirection)->VectorUA4f::VectorUA4f(&SpeedTree::LightDirection);
    reinterpret_cast<Math::VectorUA4f *>(lightDiffuse)->VectorUA4f::VectorUA4f(&SpeedTree::LightDiffuse);
    SpeedTree::GetShaderMatrices(&irradianceParams);
    Math::VectorUA4f tint(&g_treeColorLevelTint);
    tint.x = tint.w * tint.x;
    tint.y = tint.y * tint.w;
    tint.z = tint.w * tint.z;
    reinterpret_cast<Math::VectorUA4f *>(branchDiffuseScale)->VectorUA4f::VectorUA4f((const void *)&tint);
    reinterpret_cast<Math::VectorUA4f *>(frondDiffuseScale)->VectorUA4f::VectorUA4f((const void *)&tint);
    reinterpret_cast<Math::VectorUA4f *>(leafMeshDiffuseScale)->VectorUA4f::VectorUA4f((const void *)&tint);
    reinterpret_cast<Math::VectorUA4f *>(leafCardDiffuseScale)->VectorUA4f::VectorUA4f((const void *)&tint);
    reinterpret_cast<Math::VectorUA4f *>(branchAmbient)
        ->Set(branchMaterialColors[3], branchMaterialColors[4], branchMaterialColors[5], 0.0f);
    float scale = lightShaderParams.lightScalarBranch * lightShaderParams.lightScalarGlobal;
    static_cast<volatile float &>(branchDiffuseScale[0]) = scale * static_cast<volatile float &>(branchDiffuseScale[0]);
    this->branchDiffuseScale[1] = this->branchDiffuseScale[1] * scale;
    this->branchDiffuseScale[2] = scale * this->branchDiffuseScale[2];
    reinterpret_cast<Math::VectorUA4f *>(frondAmbient)
        ->Set(frondMaterialColors[3], frondMaterialColors[4], frondMaterialColors[5], 0.0f);
    frondDiffuseScale[0] *= (double)(float)(lightShaderParams.lightScalarFrond * lightShaderParams.lightScalarGlobal);
    const double frondScale = (double)(float)(lightShaderParams.lightScalarFrond * lightShaderParams.lightScalarGlobal);
    frondDiffuseScale[1] *= frondScale;
    frondDiffuseScale[2] *= frondScale;
    Vector3 cameraPosition, cameraDirection;
    CSpeedTreeRT::GetCamera(&cameraPosition.x, &cameraDirection.x);
    __declspec(align(16)) Vector3 cameraVector;
    cameraVector.x = cameraDirection.x;
    cameraVector.y = cameraDirection.y;
    cameraVector.z = cameraDirection.z;
    cameraDirection.x = -cameraDirection.x;
    cameraDirection.y = -cameraDirection.y;
    cameraDirection.z = -cameraDirection.z;
    float cameraX = cameraDirection.x, cameraY = cameraDirection.y;
    scale = (float)atan2((double)cameraY, (double)cameraX);
    cameraAzimuth = scale;
    if (scale < 0.0f)
    {
        cameraAzimuth = (float)(scale + 6.2831854820251465);
    }
    else if (scale >= 6.2831854820251465)
    {
        volatile float wrapped = (float)fmod((double)scale, 6.2831854820251465);
        cameraAzimuth = wrapped;
    }
    __declspec(align(16)) Vector3 lightXY, cameraXY;
    __declspec(align(16)) Vector3 normalized;
    Vector3::Normalized(&cameraXY, &cameraVector);
    lightXY.x = lightDirection[0];
    lightXY.y = lightDirection[1];
    lightXY.z = 0.0f;
    cameraXY.x = cameraVector.x;
    cameraXY.y = cameraVector.y;
    cameraXY.z = 0.0f;
    Vector3::Normalized(&normalized, &lightXY);
    Vector3::Normalized(&normalized, &cameraXY);
    float zero = 0.0f;
    float dot = lightXY.x * cameraVector.x + lightXY.y * cameraVector.y + zero * zero;
    float half = (float)((dot + 1.0f) * 0.5);
    lightDiffuse[3] = 1.0f - half;
    CSpeedTreeRT::SGeometry::S360Billboard billboard;
    CSpeedTreeRT::UpdateBillboardLighting(billboard);
    float *p = billboard.normals;
    billboardNormals[0] = p[0];
    billboardNormals[1] = p[1];
    billboardNormals[2] = p[2];
    billboardNormals[3] = 0.0f;
    billboardNormals[4] = p[3];
    billboardNormals[5] = p[4];
    billboardNormals[6] = p[5];
    billboardNormals[7] = 0.0f;
    billboardNormals[8] = p[6];
    billboardNormals[9] = p[7];
    billboardNormals[10] = p[8];
    billboardNormals[11] = 0.0f;
    billboardNormals[12] = p[9];
    billboardNormals[13] = p[10];
    billboardNormals[14] = p[11];
    billboardNormals[15] = 0.0f;
    p = billboard.binormals;
    billboardBinormals[0] = p[0];
    billboardBinormals[1] = p[1];
    billboardBinormals[2] = p[2];
    billboardBinormals[3] = 0.0f;
    billboardBinormals[4] = p[3];
    billboardBinormals[5] = p[4];
    billboardBinormals[6] = p[5];
    billboardBinormals[7] = 0.0f;
    billboardBinormals[8] = p[6];
    billboardBinormals[9] = p[7];
    billboardBinormals[10] = p[8];
    billboardBinormals[11] = 0.0f;
    billboardBinormals[12] = p[9];
    billboardBinormals[13] = p[10];
    billboardBinormals[14] = p[11];
    billboardBinormals[15] = 0.0f;
    p = billboard.tangents;
    billboardTangents[0] = p[0];
    billboardTangents[1] = p[1];
    billboardTangents[2] = p[2];
    billboardTangents[3] = 0.0f;
    billboardTangents[4] = p[3];
    billboardTangents[5] = p[4];
    billboardTangents[6] = p[5];
    billboardTangents[7] = 0.0f;
    billboardTangents[8] = p[6];
    billboardTangents[9] = p[7];
    billboardTangents[10] = p[8];
    billboardTangents[11] = 0.0f;
    billboardTangents[12] = p[9];
    billboardTangents[13] = p[10];
    billboardTangents[14] = p[11];
    billboardTangents[15] = 0.0f;
    UpdateAlphaMultiplier();
    leafLightingAdjust = GetLeafLightingAdjustment();
    reinterpret_cast<Math::VectorUA4f *>(leafMeshAmbient)
        ->Set(leafMaterialColors[3], leafMaterialColors[4], leafMaterialColors[5], 0.0f);
    reinterpret_cast<Math::VectorUA4f *>(leafMeshDiffuse)
        ->Set(leafMaterialColors[0], leafMaterialColors[1], leafMaterialColors[2], 0.0f);
    reinterpret_cast<Math::VectorUA4f *>(leafCardAmbient)
        ->Set(leafMaterialColors[3], leafMaterialColors[4], leafMaterialColors[5], 0.0f);
    reinterpret_cast<Math::VectorUA4f *>(leafCardDiffuse)
        ->Set(leafMaterialColors[0], leafMaterialColors[1], leafMaterialColors[2], 0.0f);
    scale = lightShaderParams.lightScalarLeaf * lightShaderParams.lightScalarGlobal;
    leafMeshDiffuseScale[0] = scale * leafMeshDiffuseScale[0];
    leafMeshDiffuseScale[1] = leafMeshDiffuseScale[1] * scale;
    leafMeshDiffuseScale[2] = scale * leafMeshDiffuseScale[2];
    static_cast<volatile float &>(leafCardDiffuseScale[0]) =
        static_cast<volatile float &>(leafCardDiffuseScale[0]) * scale;
    leafCardDiffuseScale[1] = leafCardDiffuseScale[1] * scale;
    leafCardDiffuseScale[2] = scale * leafCardDiffuseScale[2];
    reinterpret_cast<Math::VectorUA4f *>(leafAngleScalars)->Set(leafRockScalar, leafRustleScalar, 0.0f, 0.0f);
}
