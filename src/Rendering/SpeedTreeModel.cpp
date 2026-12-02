#include "GraphicsStructures/SpeedTreeModel.h"
#include "GraphicsStructures/LeafLod.h"
#include "GraphicsStructures/VertexElement.h"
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
#include <d3d9.h>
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
template <> ECBase::ECDynArray<Math::Float4>::ECDynArray(unsigned int count);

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

static const unsigned int leafElementSize = 4 * sizeof(unsigned short);

// FUNCTION: 0x0052C0A0
void SpeedTreeModel::BuildLeafVertexElements(unsigned int kind)
{
    int lodCount = GetNumLeafLodLevels();
    KindGeometry *geometry = 0;
    int elementCount = 0;
    switch (kind)
    {
    case 4:
        geometry = &leafCardGeometry;
        elementCount = 7;
        break;
    case 8:
        geometry = &leafMeshGeometry;
        elementCount = 9;
        break;
    }

    GetGeometry(geometry->sdkGeometry, 4);
    geometry->vertexSize = 0;

    if ((flags & 0x08000000) == 0)
    {
        leafCardGeometry.vertexCount = 0;
        leafMeshGeometry.vertexCount = 0;
        field_0xAB8 = 0;
        lodCounts = new int[lodCount];

        for (int lod = 0; lod < lodCount; ++lod)
        {
            const LeafLod &leaves = geometry->sdkGeometry.leafLods[lod];
            lodCounts[lod] = 0;
            for (int leaf = 0; leaf < static_cast<int>(leaves.numLeaves); ++leaf)
            {
                const LeafCard *card = &leaves.cards[leaves.cardIndices[leaf]];
                const LeafMesh *mesh = card->mesh;
                if (mesh == 0 || mesh->indexCount <= 2)
                {
                    leafCardGeometry.vertexCount += 6;
                    lodCounts[lod] += 2;
                }
                else
                {
                    leafMeshGeometry.vertexCount += mesh->vertexCount;
                    field_0xAB8 += mesh->indexCount;
                }
            }
        }

        flags |= 0x08000000;
        if (leafMeshGeometry.vertexCount != 0)
        {
            field_0xABC = new int[field_0xAB8];
            field_0xAC0 = new int[lodCount];
        }
    }

    if (geometry->vertexCount != 0)
    {
        kindMask |= kind;
        VertexElement *elements = new VertexElement[elementCount];

        int offset = 0;
        int texCoord = 0;
        elements[0].type = D3DDECLTYPE_FLOAT16_4;
        elements[0].usage = D3DDECLUSAGE_POSITION;
        elements[0].method = D3DDECLMETHOD_DEFAULT;
        elements[0].offset = offset;
        elements[0].stream = 0;
        elements[0].usageIndex = 0;
        offset += leafElementSize;
        geometry->vertexSize += leafElementSize;

        elements[1].type = D3DDECLTYPE_FLOAT16_4;
        elements[1].usage = D3DDECLUSAGE_NORMAL;
        elements[1].method = D3DDECLMETHOD_DEFAULT;
        elements[1].offset = offset;
        elements[1].stream = 0;
        elements[1].usageIndex = 0;
        offset += leafElementSize;
        geometry->vertexSize += leafElementSize;

        if (kind == 8)
        {
            elements[2].type = D3DDECLTYPE_FLOAT16_4;
            elements[2].usage = D3DDECLUSAGE_TEXCOORD;
            elements[2].method = D3DDECLMETHOD_DEFAULT;
            elements[2].offset = offset;
            elements[2].stream = 0;
            elements[2].usageIndex = texCoord;
            offset += leafElementSize;
            ++texCoord;
            geometry->vertexSize += leafElementSize;

            elements[3].type = D3DDECLTYPE_FLOAT16_4;
            elements[3].usage = D3DDECLUSAGE_TEXCOORD;
            elements[3].method = D3DDECLMETHOD_DEFAULT;
            elements[3].offset = offset;
            elements[3].stream = 0;
            elements[3].usageIndex = texCoord;
            offset += leafElementSize;
            ++texCoord;
            geometry->vertexSize += leafElementSize;

            elements[4].type = D3DDECLTYPE_FLOAT16_4;
            elements[4].usage = D3DDECLUSAGE_TEXCOORD;
            elements[4].method = D3DDECLMETHOD_DEFAULT;
            elements[4].offset = offset;
            elements[4].stream = 0;
            elements[4].usageIndex = texCoord;
            offset += leafElementSize;
            ++texCoord;
            geometry->vertexSize += leafElementSize;

            elements[5].type = D3DDECLTYPE_FLOAT16_4;
            elements[5].usage = D3DDECLUSAGE_TEXCOORD;
            elements[5].method = D3DDECLMETHOD_DEFAULT;
            elements[5].offset = offset;
            elements[5].stream = 0;
            elements[5].usageIndex = texCoord;
            offset += leafElementSize;
            ++texCoord;
            geometry->vertexSize += leafElementSize;

            elements[6].type = D3DDECLTYPE_FLOAT16_4;
            elements[6].usage = D3DDECLUSAGE_TEXCOORD;
            elements[6].method = D3DDECLMETHOD_DEFAULT;
            elements[6].offset = offset;
            elements[6].stream = 0;
            elements[6].usageIndex = texCoord;
            offset += leafElementSize;
            ++texCoord;
            geometry->vertexSize += leafElementSize;
        }
        else
        {
            elements[2].type = D3DDECLTYPE_FLOAT16_4;
            elements[2].usage = D3DDECLUSAGE_TEXCOORD;
            elements[2].method = D3DDECLMETHOD_DEFAULT;
            elements[2].offset = offset;
            elements[2].stream = 0;
            elements[2].usageIndex = texCoord;
            offset += leafElementSize;
            ++texCoord;
            geometry->vertexSize += leafElementSize;

            elements[3].type = D3DDECLTYPE_FLOAT16_4;
            elements[3].usage = D3DDECLUSAGE_TEXCOORD;
            elements[3].method = D3DDECLMETHOD_DEFAULT;
            elements[3].offset = offset;
            elements[3].stream = 0;
            elements[3].usageIndex = texCoord;
            offset += leafElementSize;
            ++texCoord;
            geometry->vertexSize += leafElementSize;

            elements[4].type = D3DDECLTYPE_FLOAT16_4;
            elements[4].usage = D3DDECLUSAGE_TEXCOORD;
            elements[4].method = D3DDECLMETHOD_DEFAULT;
            elements[4].offset = offset;
            elements[4].stream = 0;
            elements[4].usageIndex = texCoord;
            offset += leafElementSize;
            ++texCoord;
            geometry->vertexSize += leafElementSize;
        }

        elements[elementCount - 2].type = D3DDECLTYPE_FLOAT16_4;
        elements[elementCount - 2].stream = 0;
        elements[elementCount - 2].usage = D3DDECLUSAGE_TEXCOORD;
        elements[elementCount - 2].method = D3DDECLMETHOD_DEFAULT;
        elements[elementCount - 2].offset = offset;
        elements[elementCount - 2].usageIndex = texCoord;
        geometry->vertexSize += leafElementSize;

        elements[elementCount - 1].stream = -1;
        geometry->vertexElements = elements;
    }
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

template <> std::map<int, int>::size_type std::map<int, int>::count(const int &) const;

namespace GraphicsStructures
{
static __forceinline const VertexElement &ElementAt(const SpeedTreeModel::KindGeometry &geom, int index)
{
    return static_cast<const VertexElement *>(geom.vertexElements)[index];
}

static __forceinline void WriteWindAttribute(void *dest, const SpeedTreeModel::KindGeometry &geom,
                                             const CSpeedTreeRT::SGeometry::IndexedGeometry &sdk, int e)
{
    for (unsigned int i = 0; i < geom.vertexCount; ++i)
    {
        float *v =
            reinterpret_cast<float *>(static_cast<char *>(dest) + (ElementAt(geom, e).offset + geom.vertexSize * i));
        v[0] = static_cast<float>(sdk.windMatrixIndices[0][i]);
        v[1] = sdk.windWeights[0][i];
        v[2] = static_cast<float>(sdk.windMatrixIndices[1][i]);
        v[3] = sdk.windWeights[1][i];
    }
}

static __forceinline void CopyAttribute(void *dest, const SpeedTreeModel::KindGeometry &geom, const void *source,
                                        unsigned int size, int e)
{
    for (unsigned int i = 0; i < geom.vertexCount; ++i)
    {
        memcpy(static_cast<char *>(dest) + (ElementAt(geom, e).offset + geom.vertexSize * i),
               static_cast<const char *>(source) + size * i, size);
    }
}

static __forceinline bool IsMapped(const Map<int, int> &kinds, int index)
{
    return static_cast<unsigned char>(kinds.entries.count(index)) != 0;
}

// Unmapped texture-coordinate elements carry the two wind matrix indices and their weights.
// FUNCTION: 0x00533F70
void SpeedTreeModel::WriteVertices(void *destBuffer, const CSpeedTreeRT::SGeometry::IndexedGeometry *geometry,
                                   KindGeometry *vertexLayout)
{
    void *dest = destBuffer;
    const CSpeedTreeRT::SGeometry::IndexedGeometry *sdk = geometry;
    KindGeometry *geom = vertexLayout;
    const CSpeedTreeRT::SGeometry::IndexedGeometry &indexed = *sdk;
    const KindGeometry &layout = *geom;
    char *vertexBytes = static_cast<char *>(dest);
    if (geom->vertexCount == 0)
    {
        return;
    }
    ECBase::ECDynArray<unsigned short *> packed(0);
    for (int e = 0; ElementAt(*geom, e).stream != -1; ++e)
    {
        if (layout.vertexSize != geom->vertexSize)
        {
            break;
        }
        const void *source;
        unsigned int size;
        switch (ElementAt(*geom, e).usage)
        {
        case D3DDECLUSAGE_POSITION: {
            unsigned short *half = new unsigned short[geom->vertexCount * 4];
            SpeedTree::PackVec3ToHalf4(half, const_cast<float *>(sdk->positions), geom->vertexCount);
            source = half;
            size = 8;
            packed.push_back(half);
            break;
        }
        case D3DDECLUSAGE_COLOR:
            source = sdk->colors;
            size = 4;
            break;
        case D3DDECLUSAGE_NORMAL: {
            unsigned short *half = new unsigned short[geom->vertexCount * 4];
            SpeedTree::PackVec3ToHalf4(half, const_cast<float *>(sdk->normals), geom->vertexCount);
            source = half;
            size = 8;
            packed.push_back(half);
            break;
        }
        case D3DDECLUSAGE_BINORMAL: {
            unsigned short *half = new unsigned short[geom->vertexCount * 4];
            SpeedTree::PackVec3ToHalf4(half, const_cast<float *>(sdk->binormals), geom->vertexCount);
            source = half;
            size = 8;
            packed.push_back(half);
            break;
        }
        case D3DDECLUSAGE_TANGENT: {
            unsigned short *half = new unsigned short[geom->vertexCount * 4];
            SpeedTree::PackVec3ToHalf4(half, const_cast<float *>(sdk->tangents), geom->vertexCount);
            source = half;
            size = 8;
            packed.push_back(half);
            break;
        }
        case D3DDECLUSAGE_TEXCOORD: {
            if (!IsMapped(geom->elementKinds, ElementAt(*geom, e).usageIndex))
            {
                WriteWindAttribute(dest, *geom, *sdk, e);
                continue;
            }
            int slot = ElementAt(*geom, e).usageIndex;
            source = sdk->texCoords[geom->elementKinds.FindValue(slot)];
            size = 8;
            break;
        }
        default:
            continue;
        }
        if (source != 0)
        {
            CopyAttribute(dest, *geom, source, size, e);
        }
    }
    for (unsigned int i = 0; i < packed.InlineSize(); ++i)
    {
        delete[] packed[i];
    }
}
} // namespace GraphicsStructures

template <> unsigned short *ECBase::ECDynArray<unsigned short *>::s_default = 0;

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

namespace GraphicsStructures
{
namespace
{
struct BillboardTexCoord
{
    float u0, v0, u1, v1;
};
} // namespace

// FUNCTION: 0x00530B70
void SpeedTreeModel::AppendBillboardTexCoords(SpeedTreeLibrary *library)
{
    unsigned int texCoordIndex = library->billboardTexCoordCount;
    SpeedTreeLibrary *billboards = library;
    index = texCoordIndex;
    if (billboardGeometry.sdkGeometry.billboardCount > 0)
    {
        unsigned int outputOffset = texCoordIndex * sizeof(Math::Float4);
        unsigned int inputOffset = 0;
        // Reuse the incoming argument's stack slot for the countdown in VC8.
        library = reinterpret_cast<SpeedTreeLibrary *>(billboardGeometry.sdkGeometry.billboardCount);
        do
        {
            Math::VectorUA4f *dst;
            BillboardTexCoord coords;
            const char *dataBytes = reinterpret_cast<const char *>(billboardGeometry.sdkGeometry.billboardData);
            const float *data = reinterpret_cast<const float *>(dataBytes + inputOffset);
            coords.u0 = data[4];
            Math::Float4 *begin = billboards->billboardTexCoords.RawFirst();
            coords.v0 = data[5];
            coords.u1 = data[0];
            coords.v1 = data[1];
            int available = billboards->billboardTexCoords.RawLast() - begin;
            if (begin == 0 || texCoordIndex >= static_cast<unsigned int>(available))
            {
                dst = &ECBase::ECDynArray<Math::VectorUA4f>::s_default;
            }
            else
            {
                dst = reinterpret_cast<Math::VectorUA4f *>(reinterpret_cast<char *>(begin) + outputOffset);
            }
            texCoordIndex = texCoordIndex + 1;
            outputOffset = outputOffset + sizeof(Math::Float4);
            dst->VectorUA4f::VectorUA4f(static_cast<const void *>(&coords));
            billboards->billboardTexCoordCount = billboards->billboardTexCoordCount + 1;
            inputOffset += 8 * sizeof(float);
            library = reinterpret_cast<SpeedTreeLibrary *>(reinterpret_cast<size_t>(library) - 1);
        } while (library != 0);
    }
}
} // namespace GraphicsStructures

// FUNCTION: 0x00533880
template <> inline __declspec(noinline) bool Map<int, int>::Insert(const int &key, const int &value)
{
    return entries.insert(std::pair<const int, int>(key, value)).second;
}

namespace GraphicsStructures
{
__forceinline int SetVertexElement(VertexElement &element, int off, int format, int semantic, const int &index = 0)
{
    element.type = format;
    element.usage = semantic;
    element.method = 0;
    element.offset = off;
    element.stream = 0;
    element.usageIndex = index;
    switch (format)
    {
    case 1:
        return 8;
    case 3:
        return 16;
    case 4:
        return 4;
    case 16:
        return 8;
    default:
        return 0;
    }
}
__forceinline int SetTextureVertexElement(VertexElement &element, int off, int format, int semantic, const int &index)
{
    element.method = 0;
    element.stream = 0;
    element.type = format;
    element.usageIndex = index;
    element.usage = semantic;
    element.offset = off;
    return 8;
}
// FUNCTION: 0x005339E0
void SpeedTreeModel::BuildGeometry(int kind)
{
    KindGeometry *geom;
    const CSpeedTreeRT::SGeometry::IndexedGeometry *sdk;
    int texCoord;
    VertexElement *elements;
    VertexElement *elem;
    unsigned int count;
    int size;
    int offset;
    switch ((volatile int &)kind)
    {
    case 1:
        GetGeometry(branchGeometry.sdkGeometry, 1);
        geom = &branchGeometry;
        sdk = &branchGeometry.sdkGeometry.indexed[0];
        goto common;
    case 2:
        GetGeometry(frondGeometry.sdkGeometry, 2);
        geom = &frondGeometry;
        sdk = &frondGeometry.sdkGeometry.indexed[1];
    common:
        geom->vertexSize = 0;
        count = sdk->vertexCount;
        offset = 0;
        texCoord = 0;
        geom->vertexCount = count;
        if (!count)
            break;
        kindMask |= (volatile int &)kind;
        elements = new VertexElement[14];
        count = 0;
        if (sdk->positions)
        {
            size = SetVertexElement(elements[count], offset, 16, 0);
            ++count;
            offset += size;
            geom->vertexSize += size;
        }
        if (GetBranchLightingMethod() == 1)
        {
            size = SetVertexElement(elements[count], offset, 4, 10);
            ++count;
            offset += size;
            geom->vertexSize += size;
        }
        else
        {
            if (sdk->normals)
            {
                size = SetVertexElement(elements[count], offset, 16, 3);
                ++count;
                offset += size;
                geom->vertexSize += size;
            }
            if (sdk->binormals)
            {
                size = SetVertexElement(elements[count], offset, 16, 7);
                ++count;
                offset += size;
                geom->vertexSize += size;
            }
            if (sdk->tangents)
            {
                size = SetVertexElement(elements[count], offset, 16, 6);
                ++count;
                offset += size;
                geom->vertexSize += size;
            }
        }
        if (GetBranchWindMethod() == 0)
        {
            size = SetVertexElement(elements[count], offset, 3, 5);
            ++count;
            offset += size;
            geom->vertexSize += size;
            texCoord = 1;
        }
        if (sdk->texCoords[0])
        {
            size = SetVertexElement(elements[count], offset, 1, 5, texCoord);
            kind = 0;
            geom->elementKinds.Insert(texCoord, kind);
            ++texCoord;
            geom->vertexSize += size;
            ++count;
            offset += size;
        }
        if (sdk->texCoords[2])
        {
            size = SetTextureVertexElement(elements[count], offset, 1, 5, texCoord);
            kind = 2;
            geom->elementKinds.Insert(texCoord, kind);
            ++texCoord;
            geom->vertexSize += size;
            ++count;
            offset += size;
        }
        if (sdk->texCoords[1])
        {
            size = SetTextureVertexElement(elements[count], offset, 1, 5, texCoord);
            kind = 1;
            geom->elementKinds.Insert(texCoord, kind);
            ++texCoord;
            geom->vertexSize += size;
            ++count;
            offset += size;
        }
        elem = elements + count;
        size = SetVertexElement(*elem, offset, 1, 5, texCoord);
        kind = 7;
        geom->elementKinds.Insert(texCoord, kind);
        geom->vertexSize += size;
        elem[1].stream = -1;
        geom->vertexElements = elements;
        break;
    case 4:
        BuildLeafVertexElements(4);
        break;
    case 8:
        BuildLeafVertexElements(8);
        break;
    case 0x100:
        GetGeometry(billboardGeometry.sdkGeometry, 8);
        kindMask |= 0x100;
        break;
    }
}
} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x0052C8E0
void SpeedTreeModel::FillLeafMeshVertices(void *dest, const LeafLod *geometry)
{
    SpeedTreeModel *self = this;
    if ((self->kindMask & 8) == 0)
    {
        return;
    }
    unsigned int numLod = self->GetNumLeafLodLevels();
    int indexOffset = 0;
    unsigned int numAngles = self->library->winds[0].GetNumLeafAngleMatrices();
    int lodOffset = 0;
    unsigned int lod = 0;
    if (numLod > 0)
    {
        const LeafLod *leaves = geometry;
        do
        {
            field_0xAC0[lod] = indexOffset;
            int leafOffset = 0;
            int i = 0;
            if (0 < static_cast<int>(leaves->numLeaves))
            {
                do
                {
                    const LeafMesh *mesh =
                        leaves->cards[static_cast<const unsigned char *const volatile &>(leaves->cardIndices)[i]].mesh;
                    if (mesh != 0 && 2 < mesh->indexCount)
                    {
                        int meshBytes = 0;
                        unsigned int j = 0;
                        int indexVertexOffset = leafOffset;
                        if (mesh->vertexCount > 0)
                        {
                            do
                            {
                                char *dst = static_cast<char *>(dest) + meshBytes + leafOffset + lodOffset;
                                SpeedTree::PackVec3ToHalf4(dst, const_cast<float *>(mesh->positions[j]), 1);
                                SpeedTree::PackVec3ToHalf4(dst + 8, const_cast<float *>(mesh->normals[j]), 1);
                                float tangentFrameX[4];
                                tangentFrameX[0] = leaves->tangents[i * 12];
                                tangentFrameX[1] = leaves->binormals[i * 12];
                                tangentFrameX[2] = leaves->cornerCoords[i * 12];
                                tangentFrameX[3] = 1.0f;
                                Math::FloatsToHalfFloats(reinterpret_cast<unsigned short *>(dst + 0x10), tangentFrameX,
                                                         4);
                                float tangentFrameY[4];
                                tangentFrameY[0] =
                                    static_cast<const float *const volatile &>(leaves->tangents)[i * 12 + 1];
                                tangentFrameY[1] = leaves->binormals[i * 12 + 1];
                                tangentFrameY[2] =
                                    static_cast<const float *const volatile &>(leaves->cornerCoords)[i * 12 + 1];
                                tangentFrameY[3] = 1.0f;
                                Math::FloatsToHalfFloats(reinterpret_cast<unsigned short *>(dst + 0x18), tangentFrameY,
                                                         4);
                                float tangentFrameZ[4];
                                tangentFrameZ[0] =
                                    static_cast<const float *const volatile &>(leaves->tangents)[i * 12 + 2];
                                tangentFrameZ[1] = leaves->binormals[i * 12 + 2];
                                tangentFrameZ[2] =
                                    static_cast<const float *const volatile &>(leaves->cornerCoords)[i * 12 + 2];
                                tangentFrameZ[3] = 1.0f;
                                Math::FloatsToHalfFloats(reinterpret_cast<unsigned short *>(dst + 0x20), tangentFrameZ,
                                                         4);
                                SpeedTree::PackVec3ToHalf4(dst + 0x28,
                                                           const_cast<float *>(leaves->centerCoords + i * 3), 1);
                                float texAndAngle[4];
                                texAndAngle[0] = mesh->texCoords[j][0];
                                texAndAngle[1] = mesh->texCoords[j][1];
                                texAndAngle[2] = (float)(i % (int)numAngles);
                                texAndAngle[3] = static_cast<const float *const volatile &>(leaves->windWeights)[i];
                                Math::FloatsToHalfFloats(reinterpret_cast<unsigned short *>(dst + 0x30), texAndAngle,
                                                         4);
                                const int leafIndex = i;
                                float wind[4];
                                wind[0] = (float)leaves->windMatrices1[leafIndex];
                                wind[1] = leaves->windWeights1[i];
                                wind[2] = (float)static_cast<const unsigned char *const volatile &>(
                                    leaves->windMatrices2)[leafIndex];
                                wind[3] = leaves->windWeights2[i];
                                Math::FloatsToHalfFloats(reinterpret_cast<unsigned short *>(dst + 0x38), wind, 4);
                                meshBytes = meshBytes + leafMeshGeometry.vertexSize;
                                j = j + 1;
                                indexVertexOffset = leafOffset;
                            } while (j < mesh->vertexCount);
                        }
                        unsigned int indexBase =
                            (unsigned int)(lodOffset + indexVertexOffset) / leafMeshGeometry.vertexSize;
                        int k = 0;
                        if (0 < mesh->indexCount)
                        {
                            int index = indexOffset;
                            do
                            {
                                field_0xABC[index] = mesh->indices[k] + indexBase;
                                k = k + 1;
                                index = index + 1;
                            } while (k < mesh->indexCount);
                        }
                        indexOffset = indexOffset + mesh->indexCount;
                        leafOffset = leafOffset + meshBytes;
                    }
                    i = i + 1;
                } while (i < static_cast<int>(leaves->numLeaves));
            }
            lodOffset = lodOffset + leafOffset;
            lod = lod + 1;
            ++leaves;
        } while (lod < numLod);
    }
}
} // namespace GraphicsStructures

namespace SpeedTree
{
extern Math::VectorUA4f CameraAngles;
}

namespace
{
__forceinline const Math::VectorUA4f &ShaderVector(const float (&components)[4])
{
    return reinterpret_cast<const Math::VectorUA4f &>(components);
}

__forceinline const Math::VectorUA4f &ShaderVector(const Math::VectorUA4f &value)
{
    return value;
}

// VC8 places these strings in two different regions of the EH frame.
// The storage element types retain the original /GS classification.
template <class Unit> class StackMaterialString
{
  public:
    __forceinline StackMaterialString()
    {
        Get().ECBase::ECString::ECString();
    }
    explicit __forceinline StackMaterialString(const wchar_t *text)
    {
        Get().ECBase::ECString::ECString(text);
    }
    explicit __forceinline StackMaterialString(const char *text)
    {
        Get().ECBase::ECString::ECString(text);
    }
    __forceinline ~StackMaterialString()
    {
        Get().~ECString();
    }
    __forceinline ECBase::ECString &Get()
    {
        return *reinterpret_cast<ECBase::ECString *>(storage);
    }

  private:
    StackMaterialString(const StackMaterialString &);
    StackMaterialString &operator=(const StackMaterialString &);
    Unit storage[sizeof(ECBase::ECString) / sizeof(Unit)];
};
} // namespace

namespace GraphicsStructures
{
// FUNCTION: 0x0052F9C0
bool SpeedTreeModel::SetupMaterials()
{
    if (!CreateMaterials())
        return false;
    CSpeedTreeRT::SMapBank map;
    GetMapBank(map);
    SetBranchMaterialMaps(&map);
    if (map.shadow)
    {
        StackMaterialString<wchar_t> path;
        {
            StackMaterialString<unsigned int> temp(map.shadow);
            path.Get() = temp.Get();
        }
        String::StripPathAndExtension(&path.Get());
        if (!path.Get().size())
            path.Get().Assign(L"SPT_Default_Shadow");
        {
            StackMaterialString<unsigned int> name(L"smpSelfShadowMap");
            branchMaterial->SetTextureParameter(name.Get(), path.Get());
        }
        {
            StackMaterialString<unsigned int> name(L"smpSelfShadowMap");
            frondMaterial->SetTextureParameter(name.Get(), path.Get());
        }
    }
    SetFrondMaterialMaps(&map);
    {
        StackMaterialString<unsigned int> name(L"g_fWindMatrixOffset");
        branchMaterial->SetFloatParameter(&name.Get(), &windMatrixOffset, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLightDir");
        branchMaterial->SetParameter(name.Get(), ShaderVector(lightDirection), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLightDiffuse");
        branchMaterial->SetParameter(name.Get(), ShaderVector(lightDiffuse), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fTreeScale");
        branchMaterial->SetFloatParameter(&name.Get(), &treeScale, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vTreePos");
        branchMaterial->SetParameter(name.Get(), ShaderVector(treePos), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fAlphaMultiplier");
        branchMaterial->SetFloatParameter(&name.Get(), &alphaMultiplier, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vRotationTrigValues");
        branchMaterial->SetParameter(name.Get(), ShaderVector(rotationTrigValues), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vColorMultiplier");
        branchMaterial->SetParameter(name.Get(), ShaderVector(colorMultiplier), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_mIrradianceParams");
        branchMaterial->SetVector4ArrayParameter(&name.Get(), &irradianceParams, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fWindMatrixOffset");
        frondMaterial->SetFloatParameter(&name.Get(), &windMatrixOffset, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLightDir");
        frondMaterial->SetParameter(name.Get(), ShaderVector(lightDirection), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLightDiffuse");
        frondMaterial->SetParameter(name.Get(), ShaderVector(lightDiffuse), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fTreeScale");
        frondMaterial->SetFloatParameter(&name.Get(), &treeScale, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vTreePos");
        frondMaterial->SetParameter(name.Get(), ShaderVector(treePos), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fAlphaMultiplier");
        frondMaterial->SetFloatParameter(&name.Get(), &alphaMultiplier, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vRotationTrigValues");
        frondMaterial->SetParameter(name.Get(), ShaderVector(rotationTrigValues), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vColorMultiplier");
        frondMaterial->SetParameter(name.Get(), ShaderVector(colorMultiplier), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_mIrradianceParams");
        frondMaterial->SetVector4ArrayParameter(&name.Get(), &irradianceParams, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fWindMatrixOffset");
        leafMeshMaterial->SetFloatParameter(&name.Get(), &windMatrixOffset, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLightDir");
        leafMeshMaterial->SetParameter(name.Get(), ShaderVector(lightDirection), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLightDiffuse");
        leafMeshMaterial->SetParameter(name.Get(), ShaderVector(lightDiffuse), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fTreeScale");
        leafMeshMaterial->SetFloatParameter(&name.Get(), &treeScale, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vTreePos");
        leafMeshMaterial->SetParameter(name.Get(), ShaderVector(treePos), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vRotationTrigValues");
        leafMeshMaterial->SetParameter(name.Get(), ShaderVector(rotationTrigValues), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fAlphaMultiplier");
        leafMeshMaterial->SetFloatParameter(&name.Get(), &alphaMultiplier, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_mIrradianceParams");
        leafMeshMaterial->SetVector4ArrayParameter(&name.Get(), &irradianceParams, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLeafAngleScalars");
        leafMeshMaterial->SetParameter(name.Get(), ShaderVector(leafAngleScalars), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vColorMultiplier");
        leafMeshMaterial->SetParameter(name.Get(), ShaderVector(colorMultiplier), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fWindMatrixOffset");
        leafCardMaterial->SetFloatParameter(&name.Get(), &windMatrixOffset, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vCameraAngles");
        leafCardMaterial->SetParameter(name.Get(), ShaderVector(SpeedTree::CameraAngles), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLightDir");
        leafCardMaterial->SetParameter(name.Get(), ShaderVector(lightDirection), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLightDiffuse");
        leafCardMaterial->SetParameter(name.Get(), ShaderVector(lightDiffuse), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fTreeScale");
        leafCardMaterial->SetFloatParameter(&name.Get(), &treeScale, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vTreePos");
        leafCardMaterial->SetParameter(name.Get(), ShaderVector(treePos), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vRotationTrigValues");
        leafCardMaterial->SetParameter(name.Get(), ShaderVector(rotationTrigValues), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_fAlphaMultiplier");
        leafCardMaterial->SetFloatParameter(&name.Get(), &alphaMultiplier, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_mIrradianceParams");
        leafCardMaterial->SetVector4ArrayParameter(&name.Get(), &irradianceParams, true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vLeafAngleScalars");
        leafCardMaterial->SetParameter(name.Get(), ShaderVector(leafAngleScalars), true);
    }
    {
        StackMaterialString<unsigned int> name(L"g_vColorMultiplier");
        leafCardMaterial->SetParameter(name.Get(), ShaderVector(colorMultiplier), true);
    }
    branchMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vMaterialAmbient").Get(), ShaderVector(branchAmbient),
                                 true);
    branchMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vMaterialDiffuse").Get(), ShaderVector(branchDiffuse),
                                 true);
    branchMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vDiffuseScale").Get(),
                                 ShaderVector(branchDiffuseScale), true);
    branchMaterial->SetFloatParameter(&StackMaterialString<wchar_t>(L"g_fLeafLightingAdjust").Get(),
                                      &leafLightingAdjust, true);
    frondMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vMaterialAmbient").Get(), ShaderVector(frondAmbient),
                                true);
    frondMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vMaterialDiffuse").Get(), ShaderVector(frondDiffuse),
                                true);
    frondMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vDiffuseScale").Get(), ShaderVector(frondDiffuseScale),
                                true);
    frondMaterial->SetFloatParameter(&StackMaterialString<wchar_t>(L"g_fLeafLightingAdjust").Get(), &leafLightingAdjust,
                                     true);
    leafMeshMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vMaterialAmbient").Get(),
                                   ShaderVector(leafMeshAmbient), true);
    leafMeshMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vMaterialDiffuse").Get(),
                                   ShaderVector(leafMeshDiffuse), true);
    leafMeshMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vDiffuseScale").Get(),
                                   ShaderVector(leafMeshDiffuseScale), true);
    leafMeshMaterial->SetFloatParameter(&StackMaterialString<wchar_t>(L"g_fLeafLightingAdjust").Get(),
                                        &leafLightingAdjust, true);
    leafCardMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vMaterialAmbient").Get(),
                                   ShaderVector(leafCardAmbient), true);
    leafCardMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vMaterialDiffuse").Get(),
                                   ShaderVector(leafCardDiffuse), true);
    leafCardMaterial->SetParameter(StackMaterialString<wchar_t>(L"g_vDiffuseScale").Get(),
                                   ShaderVector(leafCardDiffuseScale), true);
    leafCardMaterial->SetFloatParameter(&StackMaterialString<wchar_t>(L"g_fLeafLightingAdjust").Get(),
                                        &leafLightingAdjust, true);
    return true;
}
} // namespace GraphicsStructures
