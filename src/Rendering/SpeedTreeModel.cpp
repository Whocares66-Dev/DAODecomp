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

template __declspec(noinline) void std::vector<Math::Float4>::resize(size_type);

namespace GraphicsStructures
{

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
        static const double s_minAlphaMultiplierCompare = 0.12f;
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

namespace GraphicsStructures
{

} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace GraphicsStructures
{

} // namespace GraphicsStructures

typedef std::map<int, int>::_Mybase IntMapTree;
template __declspec(noinline) IntMapTree::size_type IntMapTree::count(const int &) const;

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

} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace GraphicsStructures
{
} // namespace GraphicsStructures

namespace GraphicsStructures
{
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

namespace GraphicsStructures
{
namespace
{
struct BillboardTexCoord
{
    float u0, v0, u1, v1;
};
} // namespace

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
} // namespace GraphicsStructures

int GraphicsStructures::SpeedTreeModel::s_instanceCount;
