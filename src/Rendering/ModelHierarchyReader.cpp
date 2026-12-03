// The original translation unit of the object 0x0058C1A0..0x00596940 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/ModelHierarchyReader.h"
#include "Math/Vector4f.h"
#include "Math/Float4.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "Math/VectorUA4f.h"
#include <windows.h>
#include <string.h>
#include <xmmintrin.h>
#include "Math/Matrix4x4f.h"
#include "Gff4/ImageView.h"
#include "Gff4/Field.h"
#include "Gff4/StructReader.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/SpawnVolumeSphere.h"
#include "GraphicsStructures/SpawnVolumeCylinder.h"
#include "GraphicsStructures/SpawnVolumeBox.h"
#include "GraphicsStructures/SpawnVolumeMesh.h"
#include "Gff4/ListPtr.h"
#include "Gff4/ListReader.h"
#include "Resources.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/ObjectNodeMeshBlueprint.h"
#include "GraphicsStructures/ObjectNodeClothBlueprint.h"
#include "GraphicsStructures/AgeMapKey.h"
#include "GraphicsStructures/ModelExport.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "Gff4/TemplateView.h"
#include "Gff4/GenericRef.h"
#include <intrin.h>
#include "Math/Vector3.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include <new>
#include "GraphicsStructures/ObjectNodeWeapontrailBlueprint.h"
#include "GraphicsStructures/ObjectNodeSnaptoPointBlueprint.h"
#include "GraphicsStructures/ObjectNodeUsePointBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitterGroupBlueprint.h"
#include "GraphicsStructures/ObjectNodeCrustBlueprint.h"
#include "GraphicsStructures/ObjectNodeTerrainBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitterTargetBlueprint.h"
#include "GraphicsStructures/ObjectNodeBone.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "GraphicsStructures/ObjectNodeAmbientLight.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/ClothDescription.h"
#include "GraphicsStructures/ClothAttachment.h"
#include "Physics/MemoryStream.h"
#include "Gff4/FieldIds.h"
#pragma intrinsic(_ReadWriteBarrier)

namespace GraphicsStructures
{
// What Gff4::StructReader::GetListPtrById writes: the list's data and the image it lives in.
struct ChildListPtr
{
    unsigned *data;
    Block *block;
    unsigned imageSize;
};

// One element of the list's data: a type word and the offset of the struct.
struct ChildListEntry
{
    unsigned short type;
    unsigned short pad;
    int offset;
};

struct ChildRef : Gff4::GenericRef
{
    __forceinline ChildRef(Block *b, unsigned size, int offset, unsigned type)
    {
        block = b;
        a = offset;
        imageSize = size;
        unkC = type;
    }
};

} // namespace GraphicsStructures

using namespace GraphicsStructures;

#pragma intrinsic(_WriteBarrier, _ReadBarrier)

// The list header GetListPtrById fills in: the count-prefixed (type, offset) table and its image.
struct ListPtr_58FAC0
{
    const unsigned int *data;
    Block *block;
    unsigned int size;
    unsigned int Count() const
    {
        return data ? *data : 0;
    }
    __forceinline Gff4::GenericRef GetElement(const unsigned int *p) const
    {
        unsigned int offset = p[1];
        _ReadBarrier();
        Gff4::GenericRef r;
        r.block = block;
        r.imageSize = size;
        r.a = offset;
        r.unkC = (unsigned short)p[0];
        return r;
    }
    __forceinline Gff4::GenericRef GetElement(const unsigned int *p, unsigned int imageSize) const
    {
        unsigned int offset = p[1];
        _ReadBarrier();
        Gff4::GenericRef r;
        r.block = block;
        r.imageSize = imageSize;
        r.a = offset;
        r.unkC = (unsigned short)p[0];
        return r;
    }
};

typedef ECBase::ECString (Gff4::StructReader::*StringReader_58FAC0)(unsigned int, const ECBase::ECString &);

// ReadWStringById exposes the hidden ECString result pointer in the shared
// header.
typedef ECBase::ECString (Gff4::StructReader::*StringValueReader)(unsigned int, const ECBase::ECString &);

template __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int &val);

extern const unsigned int DAT_00AF046C;

#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeTerrain.h"
#include "GraphicsStructures/ModelNodeRecord.h"
#include <string>
#include "GraphicsStructures/ObjectNodeCrust.h"
#include "GraphicsStructures/CrustHookMap.h"
#include "Math/PointUA4f.h"
#include "SmartData/Attribute.h"
#include "GroupHostility.h"
#include "Journal.h"
#include "ArmyControl.h"
#include "CAmbientDialogManager.h"
#include "ScriptVariableTable.h"
#include "CGameObject.h"
#include "MapObject.h"
#include "SaveSchema.h"
#include "Endian.h"
#include "ECBase/ECDynArray.h"

namespace Gff4
{
struct StructBuf
{
    int a, b, c, d;
};

void *__cdecl ReadWString(void *out, void *base, int fieldOffset);

} // namespace Gff4

#include "Gff4/ValueRef.h"

typedef std::wstring WideString;

namespace Gff4
{
__declspec(noinline) float ReadFloat(void *base, int fieldOffset);

}

#include <math.h>

template __declspec(noinline) unsigned int std::vector<GraphicsStructures::AgeMapKey>::size() const;

#include "GraphicsStructures/ConstructCrustObjectTask.h"
#include "Multithreading/ThreadManager.h"
#include "IntLimits.h"

namespace ECMemory
{
unsigned int GetCurrentPoolId();

}

#include "Math/Vector3f.h"
#include "GraphicsStructures/SpawnVolume.h"
#include <vector>
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/TriangleIndices16.h"

extern unsigned g_randomState;

static __forceinline Vector3f Scale(const Math::Vector4f *v, const float &s)
{
    Vector3f r;
    r.x = s * v->x;
    r.y = v->y * s;
    r.z = s * v->z;
    return r;
}

static __forceinline unsigned Rand15(unsigned &s)
{
    s = s * 0x343fd + 0x269ec3;
    return (s >> 16) & 0x7fff;
}

__forceinline void GraphicsStructures::ClothDescription::SetDefaults()
{
    unk00 = 0.0f;
    unk04 = 0.0f;
    unk08 = 0.0f;
    unk10 = 0.0f;
    unk14 = 0.0f;
    unk18 = 0.0f;
    unk1c = 1.0f;
    thickness = 0.01f;
    solverIterations = 5;
    density = 1.0f;
    bendingStiffness = 1.0f;
    stretchingStiffness = 1.0f;
    dampingCoefficient = 0.5f;
    friction = 0.5f;
    pressure = 1.0f;
    tearFactor = 1.5f;
    collisionResponseCoefficient = 0.2f;
    attachmentResponseCoefficient = 0.2f;
    attachmentTearFactor = 1.5f;
    externalAccelerationX = 0.0f;
    externalAccelerationY = 0.0f;
    externalAccelerationZ = 0.0f;
    unk68 = 2;
    groupsMaskBits = 0;
    wakeUpCounter = 0.3999999761581421f;
    flags = 0;
    unk74 = 0;
    sleepLinearVelocity = -1.0f;
    windEnabled = 1;
    windSpace = 0;
    windDirectionX = 1.0f;
    windDirectionY = 0.0f;
    windDirectionZ = 0.0f;
    windChannelResponse = 0.0f;
    windChannelRateLimit = 0.0f;
    windStrength = 0.0f;
    gustStrengthMin = 0.0f;
    gustStrengthMax = 0.0f;
    gustDurationMin = 0.0f;
    gustDurationMax = 0.0f;
    gustIntervalMin = 0.0f;
    gustIntervalMax = 0.0f;
    gustDirectionChange = 0.0f;
    gustAxisRatioX = 0.0f;
    gustAxisRatioY = 0.0f;
    gustAxisRatioZ = 0.0f;
    scaleStrengthByWorldWind = 1;
    useWorldWindDirection = 1;
    worldWindSamplePeriod = 10000.0f;
    useWorldWindParameters = 1;
}

#pragma intrinsic(_ReadBarrier)

static __forceinline unsigned int ReadEntryDword(Gff4::StructReader *reader, unsigned int id,
                                                 const unsigned int &fallback)
{
    Gff4::TemplateView view;
    void *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadDword(field, const_cast<unsigned int *>(&fallback));
}

static __forceinline unsigned char ReadEntryByte(Gff4::StructReader *reader, unsigned int id,
                                                 const unsigned char &fallback)
{
    Gff4::TemplateView view;
    void *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadByte(field, const_cast<unsigned char *>(&fallback));
}

#include "ECMemory/Pools.h"

extern ECBase::ECString g_emptyString;

static __forceinline unsigned char ReadSpawnByte(Gff4::StructReader *reader, unsigned id, const unsigned char &fallback)
{
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadByte(field, const_cast<unsigned char *>(&fallback));
}

static __forceinline float ReadSpawnFloat(Gff4::StructReader *reader, unsigned id, const float &fallback)
{
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadFloat(field, const_cast<float *>(&fallback));
}

static __forceinline Math::Vector4f ReadSpawnVector(Gff4::StructReader *reader, unsigned id,
                                                    const Math::Vector4f &fallback)
{
    Math::Vector4f value;
    reader->ReadFloatVector3(&value, reader->GetTemplateView().FindFieldById(id), &fallback.x);
    return value;
}

static __forceinline unsigned ReadEmitterDword(Gff4::StructReader *reader, unsigned id, const unsigned &fallback)
{
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadDword(field, const_cast<unsigned *>(&fallback));
}

static __forceinline Graphics::IBaseObject *CreateParticleModel(GraphicsStructures::GraphicsStructuresManager *mgr,
                                                                ECBase::ECString &meshName,
                                                                const ECBase::ECString &objectName)
{
    return static_cast<Graphics::IBaseObject *>(
        mgr->CreateObjectDirect(&meshName, const_cast<ECBase::ECString *>(&objectName), GetMaxInt(),
                                ECMemory::GetCurrentPoolId(), -1, -1, 0, &g_emptyString, &g_emptyString, 0));
}

// FUNCTION: 0x0058C1A0
bool GraphicsStructures::ModelHierarchyReader::VisitChildNodeAndFinish(void *node)
{
    VisitNodeChildren(static_cast<ObjectNodeBlueprint *>(node));
    static_cast<ObjectNodeEmitterBlueprint *>(node)->FinishLoading();
    return true;
}

// FUNCTION: 0x0058C1C0
bool GraphicsStructures::ModelHierarchyReader::VisitChildNode(ObjectNodeBlueprint *node)
{
    VisitNodeChildren(node);
    return true;
}

// From
// src/Rendering/0x0058C230_GraphicsStructures_ModelNodeRecord_ModelNodeRecord_constGraphicsStructures_Model.cpp
// FUNCTION: 0x0058C230
GraphicsStructures::ModelNodeRecord::ModelNodeRecord(const GraphicsStructures::ModelNodeRecord &other)
    : unk0(other.unk0), unk4(other.unk4), name(other.name), unk24(other.unk24), vec(other.vec)
{
}

extern "C" void _ReadWriteBarrier(void);

namespace GraphicsStructures
{
__forceinline void CopyRows(float *d, const void *s)
{
    __m128 *o = (__m128 *)d;
    const __m128 *p = (const __m128 *)s;
    o[0] = p[0];
    o[1] = p[1];
    o[2] = p[2];
    o[3] = p[3];
}

// FUNCTION: 0x0058C320
void *__cdecl ReadMatrix4x4(float *__restrict dst, const void *base, int offset)
{
    if (offset != -1)
    {
        Math::Matrix4x4f tmp;
        _ReadWriteBarrier();
        memcpy((void *)&tmp, (const char *)base + offset, 64);
        *(__m128 *)(dst + 0) = *(__m128 *)(tmp.m + 0);
        *(__m128 *)(dst + 4) = *(__m128 *)(tmp.m + 4);
        *(__m128 *)(dst + 8) = *(__m128 *)(tmp.m + 8);
        *(__m128 *)(dst + 12) = *(__m128 *)(tmp.m + 12);
        return dst;
    }
    CopyRows(dst, Math::Matrix4x4f::GetIdentity());
    return dst;
}

} // namespace GraphicsStructures

// FUNCTION: 0x0058C460
GraphicsStructures::ObjectNodeTerrainBlueprint::ObjectNodeTerrainBlueprint()
{
}

// FUNCTION: 0x0058C4E0
GraphicsStructures::ObjectNodeTerrainBlueprint::~ObjectNodeTerrainBlueprint()
{
}

// FUNCTION: 0x0058C590 GraphicsStructures::SpawnVolume::~SpawnVolume
// FUNCTION: 0x00590740
bool GraphicsStructures::ModelHierarchyReader::ReadSpawnVolume(Gff4::StructReader *reader,
                                                               ObjectNodeEmitterBlueprint *emitter)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 11;
        path = &fieldIds;
        path->push_back(tag);
    }
    emitter->b130_6 = true;
    emitter->b130_7 = ReadSpawnByte(reader, Gff4::FieldId::MMHNodeSpawnVolumeOptionsSpawnWithinVolume, 0) != 0;
    emitter->b131_0 = ReadSpawnByte(reader, Gff4::FieldId::MMHNodeSpawnVolumeOptionsInvertSpawnVolumeNorms, 0) != 0;
    emitter->b131_4 = ReadSpawnByte(reader, Gff4::FieldId::MMHNodeSpawnVolumeOptionsNormalsAsDirection, 1) != 0;
    float radius = ReadSpawnFloat(reader, Gff4::FieldId::MMHNodeSpawnVolumeRadius, 1.0f);
    float height = ReadSpawnFloat(reader, Gff4::FieldId::MMHNodeSpawnVolumeCylinderLength, 1.0f);
    Math::Vector4f axis, minimum, maximum;
    axis = ReadSpawnVector(reader, Gff4::FieldId::MMHNodeSpawnVolumeCylinderAxis, Math::Vector4f(0.0f, 0.0f, 0.0f));
    minimum = ReadSpawnVector(reader, Gff4::FieldId::MMHNodeSpawnVolumeBoxMin, Math::Vector4f(0.0f, 0.0f, 0.0f));
    maximum = ReadSpawnVector(reader, Gff4::FieldId::MMHNodeSpawnVolumeBoxMax, Math::Vector4f(0.0f, 0.0f, 0.0f));
    unsigned char kind = ReadSpawnByte(reader, Gff4::FieldId::MMHNodeSpawnVolumeType, 0);
    SpawnVolumeMesh *mesh = 0;
    SpawnVolume *volume;
    switch (kind)
    {
    case 1:
        volume = new SpawnVolumeSphere(radius);
        break;
    case 2:
        volume = new SpawnVolumeCylinder(radius, height, axis.x, axis.y, axis.z);
        break;
    case 3:
        volume = new SpawnVolumeBox(minimum.x, minimum.y, minimum.z, maximum.x, maximum.y, maximum.z);
        break;
    default:
        mesh = new SpawnVolumeMesh;
        volume = mesh;
        break;
    }
    emitter->spawnVolume = volume;

    Gff4::ListPtr list;
    reader->GetListPtrById(&list, Gff4::FieldId::MMHChildren);
    unsigned count = list.list ? *list.list : 0;
    _ReadBarrier();
    if (count > 0)
    {
        Block *block = list.block;
        unsigned imageSize = list.imageSize;
        const unsigned short *element = reinterpret_cast<const unsigned short *>(list.list + 1);
        unsigned remaining = count;
        do
        {
            int dataOffset = *reinterpret_cast<const int *>(element + 2);
            _ReadBarrier();
            Gff4::StructReader child;
            ChildRef(block, imageSize, dataOffset, *element).GetStructReader(reinterpret_cast<unsigned *>(&child));
            if (child.GetTemplateView().GetLabel() == 'atad' && mesh)
                ReadSpawnVolumeMeshData(&child, mesh);
            element += 4;
        } while (--remaining);
    }
    path->pop_back();
    return true;
}

// From
// src/Rendering/0x0058C5C0_GraphicsStructures_ObjectNodeCrustBlueprint_GetHookID.cpp
// FUNCTION: 0x0058C5C0
int GraphicsStructures::ObjectNodeCrustBlueprint::GetHookID()
{
    return hookId;
}

#include "Gff4/Template.h" // verified class header (tools/adopt.py)
#include "Gff4/TypeWord.h" // verified class header (tools/adopt.py)
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include "Gff4/RootedFile.h"
#include "StringTable.h"

// GFF4 primitive field type codes (low 16 bits of a type word).

namespace
{
enum FieldTypeCode
{
    kFieldTypeUint8 = 0,
    kFieldTypeSint8 = 1,
    kFieldTypeUint16 = 2,
    kFieldTypeSint16 = 3,
    kFieldTypeUint32 = 4,
    kFieldTypeSint32 = 5,
    kFieldTypeUint64 = 6,
    kFieldTypeSint64 = 7,
    kFieldTypeFloat32 = 8,
    kFieldTypeFloat64 = 9,
    kFieldTypeVector3f = 10,
    kFieldTypeVector4f = 12,
    kFieldTypeQuaternionf = 13,
    kFieldTypeString = 14,
    kFieldTypeColor4f = 15,
    kFieldTypeMatrix4x4f = 16,
    kFieldTypeTlkString = 17
};

} // namespace

namespace Gff4
{
int __fastcall DefineSaveprofileProfileStruct(void *context, void *, RootedFile *file);

void *ReadStringPtrAt(void *base, int offset);

int __fastcall DefineSaveprofileAchievementStruct(void *context, void *, RootedFile *file);

unsigned int __cdecl DefineMapTravelPointStruct(void *builder);

unsigned int __cdecl DefinePlayerStruct(void *builder);

unsigned int __cdecl DefineWorldMapStruct(RootedFile *file);

unsigned int __cdecl DefineMapLocationStruct(RootedFile *file);

unsigned int __cdecl DefineModuleStruct(RootedFile *file);

int __fastcall DefineSaveprofileAddinStruct(void *context, void *, RootedFile *file);

int __fastcall DefineSaveprofileAddinTokenStruct(void *context, void *, RootedFile *file);

int __fastcall DefineSaveprofileOfferStruct(void *context, void *, RootedFile *file);

} // namespace Gff4

static __forceinline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int value)
{
    t.AddField(id, Gff4::FieldType(value));
}

namespace Gff4
{
void *__cdecl ReadChildString(void *out, void *block, unsigned int offset);

// Retain the original nontrivial value-copy calling convention.

namespace
{
// Preserve the original argument construction ABI using the verified field
// value.

}

unsigned int GetPrimitiveSize(unsigned int type);

unsigned int ReadDwordAt(void *base, unsigned int offset);

float ReadFloat(void *base, int fieldOffset);

unsigned char ReadByte(void *base, int fieldOffset);

float *CopyFloatVector3(float *__restrict dst, const void *base, int offset);

void *__cdecl CopyFloatVector4At(void *out, void *data, int offset);

unsigned short ReadUInt16At(unsigned char *base, int offset);

} // namespace Gff4

// FUNCTION: 0x0058C600
namespace Gff4
{
unsigned short ReadUInt16At(unsigned char *base, int offset)
{
    return *(unsigned short *)(base + offset);
}
} // namespace Gff4

namespace GraphicsStructures
{
void *__cdecl ReadMatrix4x4(void *out, unsigned char *base, int offset);

}

namespace Gff4
{
// FUNCTION: 0x0058C660
void *__cdecl ReadMatrix4At(void *out, unsigned char *base, int offset)
{
    GraphicsStructures::ReadMatrix4x4(out, base, offset);
    return out;
}

// FUNCTION: 0x0058C680
void *CopyVector4At(void *out, unsigned char *base, int offset)
{
    unsigned int *dst = static_cast<unsigned int *>(out);
    const unsigned int *src = reinterpret_cast<const unsigned int *>(base + offset);
    dst[0] = src[0];
    dst[1] = src[1];
    unsigned int z = src[2];
    unsigned int w = src[3];
    dst[3] = w;
    dst[2] = z;
    return out;
}

} // namespace Gff4

// out of line in the exe (0x0058E340)
template __declspec(noinline) void std::vector<GraphicsStructures::AgeMapKey>::resize(unsigned int count);

// out of line in the exe (0x0058E290)
template __declspec(noinline) void std::vector<GraphicsStructures::TriangleIndices16>::resize(unsigned int count);

// FUNCTION: 0x0058C850
bool GraphicsStructures::ModelHierarchyReader::VisitMeshNode(void *meshNode)
{
    ObjectNodeMeshBlueprint *node = static_cast<ObjectNodeMeshBlueprint *>(meshNode);
    VisitNodeChildren(node);
    if (node->name2.length() > 0)
    {
        unsigned int count = blueprint.Get()->meshes.InlineSize();
        unsigned int index = node->meshIndex;
        if (!(count > index && blueprint.Get()->meshes[index].IsValid()))
            return false;
    }
    if (node->name2.length() > 0)
    {
        Mesh *mesh = blueprint.Get()->meshes[node->meshIndex].Get();
        MeshChunk *chunk = mesh->FindChunk(&node->name2);
        node->boundingShape = chunk;
        if (chunk == 0)
            return false;
        node->vertexCount = chunk->vertexCount;
    }
    return true;
}

// FUNCTION: 0x0058C940
bool GraphicsStructures::ModelHierarchyReader::VisitLightProbeNode(ObjectNodeLightProbeBlueprint *probeNode)
{
    VisitNodeChildren(probeNode);
    if (probeNode->envMapName.length() != 0)
        probeNode->LoadEnvMap(probeNode->envMapName);
    return true;
}

// From src/Resources/0x0058C970_Gff4_ListReader_GetElement.cpp
// FUNCTION: 0x0058C970
void *Gff4::ListReader::GetElement(void *out, unsigned int index)
{
    volatile int local = 0;
    Gff4::ReadWString(out, base, fieldBase + index * 4 + 4);
    return out;
}

// The executable calls the VC8 string copy constructor out of line.
#pragma inline_depth(0)
#pragma inline_depth()

// From src/Resources/0x0058C9D0_Gff4_StructReader_ReadMatrix4.cpp
// FUNCTION: 0x0058C9D0
void *Gff4::StructReader::ReadMatrix4(void *out, void *field, void *defaultValue)
{
    if (field != 0)
    {
        unsigned int local[2];
        int *r = (int *)GetQword_0x0(local);
        unsigned char *base = (unsigned char *)(*r + *(int *)(*r + 0x18));
        int offset = ((Field *)field)->unk08 + (int)dataPtr - (int)base;
        ReadMatrix4At(out, base, offset);
        return out;
    }
    __m128 *d = (__m128 *)defaultValue;
    __m128 *o = (__m128 *)out;
    o[0] = d[0];
    o[1] = d[1];
    o[2] = d[2];
    o[3] = d[3];
    return out;
}

namespace Gff4
{
// FUNCTION: 0x0058CA80
void *__cdecl ReadVector4At(void *out, unsigned char *base, int offset)
{
    CopyVector4At(out, base, offset);
    return out;
}

} // namespace Gff4

// From src/Resources/0x00A2A430_Gff4_SwapPrimitiveArray.cpp
void __cdecl FUN_004E9AD0(short *data, int count);

void __cdecl FUN_004E9A90(int *data, int count);

void __cdecl FUN_004E9A50(long long *data, int count);

void __cdecl FUN_004E9A90(float *data, int count);

void __cdecl FUN_004E9A50(double *data, int count);

namespace Gff4
{
void __cdecl SwapMatrix4x4fArray(void *data, int count);

}

// FUNCTION: 0x0058CB40
bool GraphicsStructures::ModelHierarchyReader::ReadNodeTranslation(Gff4::StructReader *reader,
                                                                   ObjectNodeBlueprint *node)
{
    Math::Vector4f buf;
    Math::Vector4f out;
    Math::Vector4f def;
    def.x = 0.0f;
    def.y = 0.0f;
    def.z = 0.0f;
    def.w = 1.0f;
    Gff4::StructReader *r = reader;
    r->ReadFloatVector4(
        &out, ((Gff4::TemplateView *)r->GetTemplateView(&buf))->FindFieldById(Gff4::FieldId::MMHTranslation), &def);
    def.x = out.x;
    def.y = out.y;
    def.z = out.z;
    def.w = out.w;
    def.NormalizeW();
    node->translation.v = def.v;
    return true;
}

// FUNCTION: 0x0058CBD0
bool GraphicsStructures::ModelHierarchyReader::VisitNodeChildren(ObjectNodeBlueprint *volatile node)
{
    ObjectNodeBlueprint *self = node;
    unsigned int count = self->children.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        ObjectNodeBlueprint *child = self->children[i];
        if (child->IsMesh())
            VisitMeshNode(child->GetMeshBlueprint());
        else if (child->IsBone())
            VisitNodeChildren(child);
        else if (child->IsPointLight())
            VisitChildNode(child->GetPointLightBlueprint());
        else if (child->IsAmbientLight())
            VisitChildNode(child->GetAmbientLightBlueprint());
        else if (child->IsLightProbe())
            VisitLightProbeNode(static_cast<ObjectNodeLightProbeBlueprint *>(child->GetLightProbeBlueprint()));
        else if (child->IsEmitter())
            VisitChildNodeAndFinish(child->GetEmitterBlueprint());
        else if (child->IsEmitterGroup())
            VisitChildNode(child->GetEmitterGroupBlueprint());
        else if (child->IsTerrain())
            VisitChildNode(child->GetTerrainBlueprint());
        else if (child->IsCloth())
            VisitChildNode(child->GetClothBlueprint());
        else if (child->IsCrust())
            VisitChildNode(child->GetCrustBlueprint());
        else if (child->IsUsePoint())
            VisitChildNode(child->GetUsePointBlueprint());
        else if (child->IsSnaptoPoint())
            VisitChildNode(child->GetSnaptoPointBlueprint());
        else if (child->IsEmitterTarget())
            VisitChildNode(child->GetEmitterTargetBlueprint());
        else if (child->IsWeapontrail())
            VisitNodeChildren(child);
    }
    return true;
}

// From src/Resources/0x0058CE20_Gff4_StructReader_ReadVector4.cpp
// FUNCTION: 0x0058CE20
void *Gff4::StructReader::ReadVector4(void *out, void *field, void *defaultValue)
{
    unsigned int local[2];
    if (field != 0)
    {
        unsigned int *r = GetQword_0x0(local);
        unsigned char *obj = (unsigned char *)*r;
        unsigned char *base = obj + *(int *)(obj + 0x18);
        ReadVector4At(out, base, (int)((int)dataPtr + *(int *)((int)field + 8) - (int)base));
        return out;
    }
    *(unsigned int *)out = *(unsigned int *)defaultValue;
    *((unsigned int *)out + 1) = *((unsigned int *)defaultValue + 1);
    *((unsigned int *)out + 2) = *((unsigned int *)defaultValue + 2);
    *((unsigned int *)out + 3) = *((unsigned int *)defaultValue + 3);
    return out;
}

// FUNCTION: 0x0058CF60
bool GraphicsStructures::ModelHierarchyReader::ReadNodeRotation(Gff4::StructReader *reader, ObjectNodeBlueprint *node)
{
    Math::Float4 tmp;
    Math::Float4 buf;
    Math::VectorUA4f *def = &reinterpret_cast<Math::VectorUA4f *>(&tmp)->Math::VectorUA4f::VectorUA4f(true);
    float *p = static_cast<float *>(reader->ReadFloatVector4ById(&buf, Gff4::FieldId::MMHRotation, def));
    node->rotation.x = p[0];
    node->rotation.y = p[1];
    node->rotation.z = p[2];
    node->rotation.w = p[3];
    return true;
}

// FUNCTION: 0x0058CFB0
bool GraphicsStructures::ModelHierarchyReader::ReadNodeScale(Gff4::StructReader *reader, ObjectNodeBlueprint *node)
{
    Gff4::StructReader *r = reader;
    float def = 1.0f;
    Math::Vector4f s;
    void *field = r->GetTemplateView(&s.x)->FindFieldById(Gff4::FieldId::MMHScale);
    float f = r->ReadFloat(field, &def);
    s.x = f;
    s.y = f;
    s.z = f;
    node->scale.v = s.v;
    return true;
}

// From src/Resources/0x0058D060_Gff4_StructReader_ReadVector4ById.cpp
// FUNCTION: 0x0058D060
void *Gff4::StructReader::ReadVector4ById(void *out, unsigned int fieldId, void *defaultValue)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    ReadVector4(out, GetTemplateView(&buf)->FindFieldById(fieldId), defaultValue);
    return out;
}

namespace GraphicsStructures
{
bool __stdcall ReadAgeMapElement(Gff4::StructReader *volatile reader, AgeMapKey *element);

}

// FUNCTION: 0x0058D0A0
bool __stdcall GraphicsStructures::ReadAgeMapElement(Gff4::StructReader *volatile reader, AgeMapKey *element)
{
    Gff4::StructReader *self = reader;
    float def0 = 0.0f;
    Math::Float4 vec;
    Math::Float4 buf;
    void *f1 = ((Gff4::TemplateView *)self->GetTemplateView(&vec.x))->FindFieldById(0x1798);
    element->percentLifeElapsed = self->ReadFloat(f1, &def0);
    *(float *)&reader = 0.0f;
    void *f2 = ((Gff4::TemplateView *)self->GetTemplateView(&vec.x))->FindFieldById(0x1799);
    element->scaleX = self->ReadFloat(f2, (float *)&reader);
    *(float *)&reader = 0.0f;
    void *f3 = ((Gff4::TemplateView *)self->GetTemplateView(&vec.x))->FindFieldById(0x179a);
    element->scaleY = self->ReadFloat(f3, (float *)&reader);
    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = 0.0f;
    vec.w = 0.0f;
    Math::Float4 *p = (Math::Float4 *)self->ReadVector4ById(&buf, 0x179b, &vec);
    memcpy((void *)&element->color, p, sizeof(*p));
    return true;
}

template <> inline __declspec(noinline) int ECBase::ECDynArray<unsigned int>::IndexOf(const unsigned int &value)
{
    std::vector<unsigned int>::iterator it = std::find(this->begin(), this->end(), value);
    if (it == this->end())
    {
        return -1;
    }
    return (int)(it - this->begin());
}

template <> inline __declspec(noinline) int ECBase::ECDynArray<unsigned int>::FindOrAppend(const unsigned int &value)
{
    int index = IndexOf(value);
    if (index != -1)
    {
        return index;
    }
    int result = this->RawFirst() == 0 ? 0 : (int)(this->RawLast() - this->RawFirst());
    this->push_back(value);
    return result;
}

inline __declspec(noinline) Math::Vector4f *Vector3::Normalized(Math::Vector4f *__restrict out, const Math::Vector4f *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq <= 0.000001f)
    {
        Vector3 *u = Vector3::UnitX();
        out->x = u->x;
        out->y = u->y;
        out->z = u->z;
        return out;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out->x = v->x * r;
    out->y = v->y * r;
    out->z = v->z * r;
    return out;
}

namespace GraphicsStructures
{
template <> Array<Math::Vector4f>::~Array() throw();

template <> inline __declspec(noinline) Math::Vector4f &Array<Math::Vector4f>::operator[](unsigned int index)
{
    return data[index];
}

static __forceinline void CrossEdges(Math::Vector4f &faceOrVertexNormal, const Math::Vector4f &edgeCB,
                                     const Math::Vector4f &edgeAB)
{
    const float &qy = edgeCB.y, &pz = edgeAB.z;
    const float &qz = edgeCB.z, &py = edgeAB.y;
    const float &px = edgeAB.x, &qx = edgeCB.x;
    faceOrVertexNormal.x = qy * pz - qz * py;
    faceOrVertexNormal.y = qz * px - qx * pz;
    faceOrVertexNormal.z = qx * py - qy * px;
}

} // namespace GraphicsStructures

template __declspec(noinline) void std::vector<GraphicsStructures::ModelExport>::resize(unsigned int count);

// FUNCTION: 0x0058D1E0 ECBase::ECDynArray<GraphicsStructures::ModelExport>::Back
template <>
__declspec(noinline) GraphicsStructures::ModelExport &ECBase::ECDynArray<GraphicsStructures::ModelExport>::Back()
{
    return this->Count() ? this->back() : s_default;
}

#include "Multithreading/SynchSafePointer.h"
#include "GraphicsStructures/ObjectNode.h"

// The legacy signature uses an opaque global type. The implementation uses the engine class.
class ObjectNode;

namespace GraphicsStructures
{
bool __stdcall ReadNodeBoundingBox(Gff4::StructReader *reader, Multithreading::SynchSafePointer< ::ObjectNode> nodePtr);

}

// From src/Rendering/0x0058D2F0_GraphicsStructures_ReadNodeBoundingBox.cpp
// FUNCTION: 0x0058D2F0
bool __stdcall GraphicsStructures::ReadNodeBoundingBox(Gff4::StructReader *reader,
                                                       Multithreading::SynchSafePointer< ::ObjectNode> nodePtr)
{
    Gff4::StructReader *sr = reader;
    Gff4::TemplateView view;
    Math::Float4 def;
    def.x = 0.0f;
    def.y = 0.0f;
    def.z = 0.0f;
    def.w = 1.0f;
    Math::Vector4f val;
    sr->ReadFloatVector4(&val, ((Gff4::TemplateView *)sr->GetTemplateView(&view))->FindFieldById(0x17a6), &def);
    ObjectNode *node = reinterpret_cast<ObjectNode *>(nodePtr.Get());
    if ((void *)(&node->localRotation) != (void *)&val)
    {
        unsigned *__restrict d = (unsigned *)(&node->localRotation);
        unsigned *s = (unsigned *)&val;
        unsigned a = s[0];
        unsigned b = s[1];
        d[0] = a;
        unsigned c = s[2];
        d[1] = b;
        unsigned e = s[3];
        d[2] = c;
        d[3] = e;
    }
    def.x = 0.0f;
    def.y = 0.0f;
    def.z = 0.0f;
    def.w = 1.0f;
    sr->ReadFloatVector4(&val, ((Gff4::TemplateView *)sr->GetTemplateView(&view))->FindFieldById(0x17a7), &def);
    if ((void *)(&node->faceRotation) != (void *)&val)
    {
        unsigned *__restrict d = (unsigned *)(&node->faceRotation);
        unsigned *s = (unsigned *)&val;
        unsigned a = s[0];
        unsigned b = s[1];
        d[0] = a;
        unsigned c = s[2];
        d[1] = b;
        unsigned e = s[3];
        d[2] = c;
        d[3] = e;
    }
    return true;
}

#include "Renderer/FrameBufferInstruction.h"
#include "Renderer/FBIBindTarget.h"
#include "Renderer/FBIRunSemantic.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Renderer/FBIAssignFloat32.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/ShadowMaps.h"
#include "Renderer/ShadowMaps/Partition.h"

namespace Renderer
{
void *__cdecl CreateFrameBufferResource(const wchar_t *, int);

namespace ShadowMaps
{
extern Partition *s_partitions;

extern int s_partitionCount;

extern FrameBufferEffect *s_effect;

extern FBRenderTargetResource *s_temporaryTarget;

extern int s_mapSize;

extern int s_mapFormat;

extern PartitionDescription *s_partitionDescriptions;

} // namespace ShadowMaps

} // namespace Renderer

static __forceinline ECBase::ECString *EffectName(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}

// FUNCTION: 0x0058E2B0
namespace GraphicsStructures
{
void __fastcall AssignUIntVectorFromArray(std::vector<unsigned int> *vec, void *, unsigned int *array,
                                          unsigned int count)
{
    if (array != 0)
    {
        vec->assign(array, array + count);
    }
}
} // namespace GraphicsStructures

// From
// src/Rendering/0x0058E3A0_GraphicsStructures_SpawnVolumeMesh_SpawnVolumeMesh.cpp
// FUNCTION: 0x0058E3A0
GraphicsStructures::SpawnVolumeMesh::SpawnVolumeMesh() : verts(0), normals(0), tris(0)
{
}

// FUNCTION: 0x0058E460
GraphicsStructures::ClothDescription::ClothDescription() : attachments((SetDefaults(), 0)), clothMeshStream(0)
{
}

// FUNCTION: 0x0058E5D0
bool GraphicsStructures::ModelHierarchyReader::ReadLightProbeEnvMapNode(Gff4::StructReader *structReader,
                                                                        ObjectNodeLightProbeBlueprint *blueprint)
{
    fieldIds.push_back(7);
    blueprint->envMapName = (structReader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::EnvLightProbeEnvMap, ECBase::ECString());
    fieldIds.pop_back();
    return true;
}

// FUNCTION: 0x0058E6B0
bool GraphicsStructures::ModelHierarchyReader::ReadLightProbeIrradianceNode(Gff4::StructReader *structReader,
                                                                            ObjectNodeLightProbeBlueprint *blueprint)
{
    unsigned int six = 6;
    Gff4::TemplateView tv;
    Math::Matrix4x4f m;
    Math::Matrix4x4f d;
    ECBase::ECDynArray<unsigned int> *v = &fieldIds;
    v->push_back(six);
    if (structReader->GetTemplateView(&tv)->FindFieldById(Gff4::FieldId::MMHLightProbeIrradianceRed) != 0)
    {
        structReader->ReadMatrix4(
            &m, structReader->GetTemplateView(&tv)->FindFieldById(Gff4::FieldId::MMHLightProbeIrradianceRed), &d);
        blueprint->irradianceRed.row[0] = m.row[0];
        blueprint->irradianceRed.row[1] = m.row[1];
        blueprint->irradianceRed.row[2] = m.row[2];
        blueprint->irradianceRed.row[3] = m.row[3];
        structReader->ReadMatrix4(
            &m, structReader->GetTemplateView(&tv)->FindFieldById(Gff4::FieldId::MMHLightProbeIrradianceGreen), &d);
        blueprint->irradianceGreen.row[0] = m.row[0];
        blueprint->irradianceGreen.row[1] = m.row[1];
        blueprint->irradianceGreen.row[2] = m.row[2];
        blueprint->irradianceGreen.row[3] = m.row[3];
        structReader->ReadMatrix4(
            &m, structReader->GetTemplateView(&tv)->FindFieldById(Gff4::FieldId::MMHLightProbeIrradianceBlue), &d);
        blueprint->irradianceBlue.row[0] = m.row[0];
        blueprint->irradianceBlue.row[1] = m.row[1];
        blueprint->irradianceBlue.row[2] = m.row[2];
        blueprint->irradianceBlue.row[3] = m.row[3];
    }
    else
    {
        ECBase::ECString path =
            structReader->ReadWStringById(Gff4::FieldId::MMHLightprobeIrradianceRes, ECBase::ECString());
        blueprint->LoadIrradianceFile(path);
    }
    if (v->InlineSize() != 0)
        v->RawLastRef() = v->RawLast() - 1;
    return true;
}

// FUNCTION: 0x0058E8F0
bool GraphicsStructures::ModelHierarchyReader::ReadEmitterAttachments(Gff4::StructReader *reader,
                                                                      ObjectNodeEmitterBlueprint *node)
{
    ECBase::ECDynArray<unsigned int> *v;
    {
        unsigned int tag = 0x1b;
        (v = &fieldIds)->push_back(tag);
    }
    Gff4::ListPtr list;
    reader->GetListPtrById(&list, 0x1b57);

    const unsigned int *data = list.list;
    unsigned int count = data ? *data : 0;
    for (unsigned int i = 0; i < count; ++i)
    {
        const unsigned int *p = data + 2 + i * 2;
        unsigned int type = p[-1];
        unsigned int offset = p[0];
        _ReadBarrier();
        Gff4::GenericRef ref;
        ref.block = list.block;
        ref.unkC = static_cast<unsigned short>(type);
        ref.imageSize = list.imageSize;
        ref.a = offset;
        Gff4::StructReader entry;
        ref.GetStructReader(reinterpret_cast<unsigned int *>(&entry));
        Gff4::TemplateView label;
        if (entry.GetTemplateView(&label)->GetLabel() == 'tame')
        {
            EmitterPhysicsBindRule attachment;
            attachment.type = ReadEntryDword(&entry, 0x1866, 0);
            attachment.name = entry.ReadWStringById(0x1867, ECBase::ECString());
            attachment.spawnOnSurface = ReadEntryByte(&entry, 0x18c6, 0) != 0;
            attachment.useNormalForVelocity = ReadEntryByte(&entry, 0x18c7, 0) != 0;
            node->physicsBindRules.push_back(attachment);
        }
    }
    if (v->InlineSize() != 0)
        v->RawLastRef() = v->RawLast() - 1;
    return true;
}

// FUNCTION: 0x0058EB90
bool GraphicsStructures::ModelHierarchyReader::ReadNodeAgeMaps(Gff4::StructReader *reader,
                                                               ObjectNodeEmitterBlueprint *node, void *ageMapVector)
{
    ECBase::ECDynArray<AgeMapKey> *ages = static_cast<ECBase::ECDynArray<AgeMapKey> *>(ageMapVector);
    unsigned int value = 9;
    ECBase::ECDynArray<unsigned int> *path = &fieldIds;
    path->push_back(value);

    value = 0;
    // one 16-byte buffer serves as the node's template view and then as each element's reader
    Gff4::StructReader elementReader;
    unsigned int *field = static_cast<unsigned int *>(
        static_cast<void *>(reader->GetTemplateView(&elementReader)->FindFieldById(Gff4::FieldId::MMHNodeAgeMapCount)));
    unsigned int keyCount = reader->ReadDword(field, &value);
    ages->resize(keyCount);

    ChildListPtr list;
    reader->GetListPtrById(&list, Gff4::FieldId::MMHChildren);
    unsigned int entryCount;
    if (list.data)
        static_cast<volatile unsigned int &>(entryCount) = *list.data;
    else
        static_cast<volatile unsigned int &>(entryCount) = 0;

    unsigned int i = 0;
    if (entryCount > 0)
    {
        const ChildListEntry *entry = reinterpret_cast<const ChildListEntry *>(list.data + 1);
        do
        {
            int dataOffset = entry->offset;
            _ReadBarrier();
            Gff4::GenericRef ref;
            ref.block = list.block;
            ref.imageSize = list.imageSize;
            ref.a = dataOffset;
            ref.unkC = entry->type;

            ref.GetStructReader(reinterpret_cast<unsigned int *>(&elementReader));
            Gff4::TemplateView view;
            if (elementReader.GetTemplateView(&view)->GetLabel() == 'lema')
            {
                unsigned int size = ages->InlineSize();
                AgeMapKey *element;
                if (i < size)
                    element = &ages->CheckedAt(i);
                else
                    element = &ECBase::ECDynArray<AgeMapKey>::s_default;
                ReadAgeMapElement(&elementReader, element);
            }
            ++entry;
            ++i;
        } while (i < entryCount);
    }

    if (path->InlineSize() != 0)
        path->RawLastRef() = path->RawLast() - 1;
    return true;
}

// Inline in the original: ReadClothMeshGroup (0x0058ECE0) destroys its bounds
// without a call.
// Same-unit bodies: ReadClothMeshGroup's register use needs them visible here
// (out of line at 0x004E4300 and 0x00A485A0).
inline __declspec(noinline) unsigned int Gff4::StructReader::ReadDword(void *field, unsigned int *value)
{
    if (field)
    {
        unsigned int buf[2];
        ImageHeader *header = reinterpret_cast<ImageHeader *>(*GetQword_0x0(buf));
        char *data = reinterpret_cast<char *>(header) + header->dataBase;
        return ReadDwordAt(data, static_cast<Field *>(field)->unk08 + static_cast<unsigned int>(dataPtr - data));
    }
    return *value;
}

inline __declspec(noinline) void *Gff4::StructReader::MakeListReader(void *out, void *valueRef)
{
    Field *field = static_cast<Field *>(valueRef);
    ListPointer *list = static_cast<ListPointer *>(out);
    if (field)
    {
        unsigned int offset = *reinterpret_cast<unsigned int *>(dataPtr + field->unk08);
        if (offset != (unsigned int)-1)
        {
            unsigned int buf[2];
            ImageHeader *header = reinterpret_cast<ImageHeader *>(*GetQword_0x0(buf));
            list->data = reinterpret_cast<char *>(header) + header->dataBase;
            list->offset = offset;
            return out;
        }
    }
    list->data = 0;
    list->offset = (unsigned int)-1;
    return out;
}

static __forceinline Gff4::Field *FindClothField_58ECE0(Gff4::StructReader &reader, unsigned int id)
{
    Gff4::TemplateView view;
    return reader.GetTemplateView(&view)->FindFieldById(id);
}

static __forceinline unsigned int ReadClothDword_58ECE0(Gff4::StructReader &reader, unsigned int id,
                                                        const unsigned int &fallback = 0)
{
    return reader.ReadDword(FindClothField_58ECE0(reader, id), const_cast<unsigned int *>(&fallback));
}

static __forceinline void ReadClothBoundsVector_58ECE0(Gff4::StructReader &bounds, unsigned int id, Math::Vector4f &dst)
{
    __declspec(align(16)) Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    __declspec(align(16)) Math::Vector4f out;
    bounds.ReadFloatVector4(&out, FindClothField_58ECE0(bounds, id), &v.x);
    v.x = out.x;
    v.y = out.y;
    v.z = out.z;
    v.w = out.w;
    v.NormalizeW();
    dst.v = v.v;
}

// FUNCTION: 0x0058ECE0
bool GraphicsStructures::ModelHierarchyReader::ReadClothMeshGroup(Gff4::StructReader *reader,
                                                                  ObjectNodeClothBlueprint *clothBlueprint)
{
    fieldIds.push_back(14);
    ECBase::ECDynArray<unsigned int> *path = &fieldIds;
    MeshChunk *mesh = new MeshChunk;
    if (!mesh)
        return false;
    clothBlueprint->sim = mesh;
    mesh->name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHName, ECBase::ECString());
    mesh->vertexSize = ReadClothDword_58ECE0(*reader, Gff4::FieldId::MeshChunkVertexSize);
    mesh->vertexCount = mesh->storedVertexCount = ReadClothDword_58ECE0(*reader, Gff4::FieldId::MeshChunkVertexCount);
    mesh->indexCount = ReadClothDword_58ECE0(*reader, Gff4::FieldId::MeshChunkIndexCount);
    mesh->primitiveType = ReadClothDword_58ECE0(*reader, Gff4::FieldId::MeshChunkPrimitiveType);
    mesh->indexFormat = ReadClothDword_58ECE0(*reader, Gff4::FieldId::MeshChunkIndexFormat);
    {
        Gff4::StructReader::ListPointer indices;
        reader->MakeListReader(&indices, FindClothField_58ECE0(*reader, Gff4::FieldId::MeshVertexData));
        Gff4::StructReader::ListPointer vertices;
        reader->MakeListReader(&vertices, FindClothField_58ECE0(*reader, Gff4::FieldId::MeshIndexData));
        unsigned int size;
        if (indices.data && indices.offset != -1)
            size = *reinterpret_cast<unsigned int *>(indices.data + indices.offset);
        else
            size = 0;
        mesh->indexData = ::operator new(size);
        memcpy(mesh->indexData, indices.data + indices.offset + 4, size);
        size = vertices.data && vertices.offset != -1
                   ? *reinterpret_cast<unsigned int *>(vertices.data + vertices.offset)
                   : 0;
        mesh->vertexData = ::operator new(size);
        memcpy(mesh->vertexData, vertices.data + vertices.offset + 4, size);
    }
    Gff4::StructReader bounds = reader->GetStructField(FindClothField_58ECE0(*reader, Gff4::FieldId::MeshChunkBounds));
    Math::AABB box;
    Math::Sphere sphere;
    ReadClothBoundsVector_58ECE0(bounds, Gff4::FieldId::MeshBoundsBoxMin, box.min);
    ReadClothBoundsVector_58ECE0(bounds, Gff4::FieldId::MeshBoundsBoxMax, box.max);
    {
        __declspec(align(16)) Math::Vector4f v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        v.w = 1.0f;
        __declspec(align(16)) Math::Vector4f out;
        bounds.ReadFloatVector4(&out, FindClothField_58ECE0(bounds, Gff4::FieldId::MeshBoundsSphere), &v.x);
        sphere.SetCenterRadius(&out);
    }
    mesh->SetBounds(&sphere, &box);
    Gff4::ListReader list;
    reader->ReadList(&list, FindClothField_58ECE0(*reader, Gff4::FieldId::MeshChunkVertexDeclarator));
    const unsigned int count = list.first ? *list.first : 0;
    mesh->vertexElements = new VertexElement[count];
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            VertexElement *element = &mesh->vertexElements[i];
            Gff4::StructReader item = list.GetStructElement(i);
            element->stream = ReadClothDword_58ECE0(item, Gff4::FieldId::MeshVertexDeclaratorStream);
            element->offset = ReadClothDword_58ECE0(item, Gff4::FieldId::MeshVertexDeclaratorOffset);
            element->type = ReadClothDword_58ECE0(item, Gff4::FieldId::MeshVertexDeclaratorDatatype);
            element->usage = ReadClothDword_58ECE0(item, Gff4::FieldId::MeshVertexDeclaratorUsage);
            element->usageIndex = ReadClothDword_58ECE0(item, Gff4::FieldId::MeshVertexDeclaratorUsageIndex);
            element->method = ReadClothDword_58ECE0(item, Gff4::FieldId::MeshVertexDeclaratorMethod);
            ++i;
        } while (i < count);
    }
    if (path->InlineSize() != 0)
        path->RawLastRef() = path->RawLast() - 1;
    return true;
}

static __forceinline unsigned int ReadAttachmentDword_58F3E0(Gff4::StructReader *reader, unsigned int id,
                                                             const unsigned int &fallback)
{
    Gff4::TemplateView view;
    void *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadDword(field, const_cast<unsigned int *>(&fallback));
}

static __forceinline unsigned char ReadAttachmentByte_58F3E0(Gff4::StructReader *reader, unsigned int id,
                                                             const unsigned char &fallback)
{
    Gff4::TemplateView view;
    void *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadByte(field, const_cast<unsigned char *>(&fallback));
}

// FUNCTION: 0x0058F3E0
bool GraphicsStructures::ModelHierarchyReader::ReadClothAttachment(Gff4::StructReader *reader,
                                                                   ObjectNodeClothBlueprint *clothBlueprint)
{
    ObjectNodeClothBlueprint *node = clothBlueprint;
    fieldIds.push_back(15);
    ClothAttachment att;
    memset(&att, 0, sizeof(att));
    att.type = ReadAttachmentDword_58F3E0(reader, Gff4::FieldId::MMHClothAttachmentType, 0);
    att.flags |= ReadAttachmentByte_58F3E0(reader, Gff4::FieldId::MMHClothAttachmentFlagTwoWayAttachment, 0) != 0;
    att.flags |= ReadAttachmentByte_58F3E0(reader, Gff4::FieldId::MMHClothAttachmentFlagTearableAttachment, 0) ? 2 : 0;
    if (att.type == 2 || att.type == 3)
    {
        att.shapeName = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
            Gff4::FieldId::MMHClothAttachmentShapeName, ECBase::ECString());
        if (att.type == 3)
        {
            att.vertexId = ReadAttachmentDword_58F3E0(reader, Gff4::FieldId::MMHClothAttachmentVertexID, 0);
            {
                Math::Vector4f def;
                def.x = 0.0f;
                def.y = 0.0f;
                def.z = 0.0f;
                Math::Vector4f v;
                Gff4::TemplateView view;
                reader->ReadFloatVector3(
                    &v, reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::MMHClothAttachmentLocalPos),
                    &def.x);
                Math::Vector4f pos;
                pos.x = v.x;
                pos.y = v.y;
                pos.z = v.z;
                pos.w = 1.0f;
                // the position is copy-constructed in place (VectorUA4f's copy constructor 0x004621A0)
                reinterpret_cast<Math::VectorUA4f *>(&att.localPos)
                    ->Math::VectorUA4f::VectorUA4f(*reinterpret_cast<Math::VectorUA4f *>(&pos));
            }
        }
    }
    ClothDescription *desc = node->clothDesc;
    desc->attachments.push_back(att);
    fieldIds.pop_back();
    return true;
}

typedef unsigned int (Gff4::StructReader::*DwordValueReader)(unsigned int, unsigned int *);

static __forceinline unsigned int ReadExportDword_58F690(Gff4::StructReader *reader, unsigned int id,
                                                         const unsigned int &zero)
{
    void *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadDword(static_cast<unsigned int *>(field), const_cast<unsigned int *>(&zero));
}

// FUNCTION: 0x0058F690
bool GraphicsStructures::ModelHierarchyReader::ReadExport(Gff4::StructReader *structReader, void *nodeBlueprint)
{
    Gff4::StructReader *reader = structReader;
    unsigned int type = ReadExportDword_58F690(reader, Gff4::FieldId::MMHExportTagVariableType, 0);
    unsigned int zero;
    if (type != 4 && type != 5)
    {
        if (type != 0x21 && type != 0x22 && type != 0x23)
        {
            ECBase::ECDynArray<ModelExport> *nb = &static_cast<ObjectNodeBlueprint *>(nodeBlueprint)->exportValues;
            unsigned int count = nb->size();
            nb->resize(count + 1);
            ModelExport *__restrict e = &nb->Back();
            e->variableType = type;
            e->name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
                Gff4::FieldId::MMHExportExportName, ECBase::ECString());
            e->controllerType = (reader->*reinterpret_cast<DwordValueReader>(&Gff4::StructReader::ReadDwordById))(
                Gff4::FieldId::MMHExportControllerType, &(zero = 0));
            e->valueIndex = (reader->*reinterpret_cast<DwordValueReader>(&Gff4::StructReader::ReadDwordById))(
                Gff4::FieldId::MMHExportControllerIndex, &(zero = 0));
        }
        else
        {
            unsigned int count = blueprint.Get()->exports.InlineSize();
            blueprint.Get()->exports.resize(count + 1);
            ModelExport *__restrict e = &blueprint.Get()->exports.Back();
            e->variableType = type;
            e->name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
                Gff4::FieldId::MMHExportExportName, ECBase::ECString());
            e->controllerType = ReadExportDword_58F690(reader, Gff4::FieldId::MMHExportControllerType, zero = 0);
            e->valueIndex = ReadExportDword_58F690(reader, Gff4::FieldId::MMHExportControllerIndex, zero = 0);
        }
    }
    return true;
}

// FUNCTION: 0x0058F8E0
bool GraphicsStructures::ModelHierarchyReader::ReadSpawnVolumeMeshData(Gff4::StructReader *reader,
                                                                       SpawnVolumeMesh *mesh)
{
    Math::Vector4f buf;
    // aligned scratch for VectorUA4f::SetFromVector3W (no constructor runs)
    Math::Vector4f homogeneous;
    Gff4::StructReader::ListPointer list;

    unsigned int count;
    unsigned char isTriangles;
    {
        unsigned int defaultCount = 0;
        Gff4::Field *field = reader->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::MMHDataCount);
        count = reader->ReadDword(field, &defaultCount);
    }
    {
        unsigned char defaultTriangles = 0;
        Gff4::Field *field = reader->GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::MMHDataIsIndexStream);
        isTriangles = reader->ReadByte(field, &defaultTriangles);
    }
    if (isTriangles)
    {
        unsigned int triangleCount = count / 3;
        mesh->tris.resize(triangleCount);
        reader->MakeListReader(&list, reader->GetTemplateView(&buf)->FindFieldById(8));
        if (triangleCount > 0)
        {
            unsigned int i = 0;
            do
            {
                TriangleIndices16 *t = mesh->tris.GetOrDefault(i);
                unsigned char *data = reinterpret_cast<unsigned char *>(list.data);
                t->unk0 = Gff4::ReadUInt16At(data, list.offset + i * 6 + 4);
                t->unk2 = Gff4::ReadUInt16At(data, list.offset + i * 6 + 6);
                t->unk4 = Gff4::ReadUInt16At(data, list.offset + i * 6 + 8);
            } while (++i < triangleCount);
        }
    }
    else
    {
        Array<Math::Vector4f> *verts = &mesh->verts;
        mesh->verts.SetSize(count);
        reader->MakeListReader(&list, reader->GetTemplateView(&buf)->FindFieldById(0x10));
        for (unsigned int i = 0; i < count; i++)
        {
            Gff4::CopyFloatVector3(&buf.x, list.data, list.offset + i * 0x10 + 4);
            reinterpret_cast<Vector3 *>(&(*verts)[i])
                ->FromVector4Homogeneous(
                    reinterpret_cast<Math::VectorUA4f *>(&homogeneous)->SetFromVector3W(&buf.x, 0.0f));
        }
    }
    return true;
}

// FUNCTION: 0x0058FAC0
ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadWeapontrailBlueprint(Gff4::StructReader *reader)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 28;
        path = &fieldIds;
        path->push_back(tag);
    }
    ObjectNodeWeapontrailBlueprint *node = new ObjectNodeWeapontrailBlueprint;
    if (!node)
        return 0;
    node->name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHName, ECBase::ECString());
    node->name2 = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHMaterialObject, ECBase::ECString());
    {
        float def = 0;
        void *f = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHWeapontrailSegmentLength);
        node->unk130 = reader->ReadFloat(f, &def);
    }
    {
        float def = 0;
        void *f = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHWeapontrailDuration);
        node->unk134 = reader->ReadFloat(f, &def);
    }
    {
        unsigned char b = 0;
        void *f = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHUseVariationTint);
        node->flag170 = reader->ReadByte(f, &b) != 0;
    }
    ObjectNodeBlueprint *child = 0;
    ChildListPtr list;
    {
        ChildListPtr output;
        reader->GetListPtrById(&output, Gff4::FieldId::MMHChildren);
        list = output;
    }
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        ChildListEntry *entry = (ChildListEntry *)(list.data + 1) + i;
        int dataOffset = entry->offset;
        _ReadBarrier();
        Gff4::StructReader sub;
        ChildRef(list.block, list.imageSize, dataOffset, entry->type).GetStructReader((unsigned int *)&sub);
        unsigned label = sub.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x72747461: // attr
            goto checkChild;
        case 0x65646f6e:
            child = ReadBoneBlueprint(&sub);
            break;
        case 0x61746f72:
            ReadNodeRotation(&sub, node);
            break;
        case 0x676d656e:
            child = ReadEmitterGroupBlueprint(&sub);
            break;
        case 0x67746d65:
            child = ReadEmitterTargetBlueprint(&sub);
            break;
        case 0x6868736d:
            child = ReadMeshBlueprint(&sub);
            break;
        case 0x6c737274:
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6c727477:
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x6e72746e:
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x70616e73:
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x70727375:
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x72706c6e:
            child = ReadLightProbeBlueprint(&sub);
            break;
        case 0x746c616e:
            child = ReadAmbientLightBlueprint(&sub);
            break;
        case 0x746c636e:
            child = ReadClothBlueprint(&sub);
            break;
        case 0x746c706e:
            child = ReadPointLightBlueprint(&sub);
            break;
        case 0x74737263:
            child = ReadCrustBlueprint(&sub);
            break;
        case 0x74727078:
            ReadExport(&sub, node);
            break;
        case 0x746d656e:
            child = ReadEmitterBlueprint(&sub);
            break;
        }
    checkChild:
        if (child)
        {
            node->children.push_back(child);
            child = 0;
        }
    }
    if (path->RawFirst() != 0)
    {
        unsigned *last = path->RawLast();
        if ((unsigned)(last - path->RawFirst()) > 0)
            path->RawLastRef() = last - 1;
    }
    return node;
}

// FUNCTION: 0x0058FF50
ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadSnaptoPointBlueprint(Gff4::StructReader *reader)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 25;
        path = &fieldIds;
        path->push_back(tag);
    }
    ObjectNodeSnaptoPointBlueprint *node = new ObjectNodeSnaptoPointBlueprint;
    if (!node)
        return 0;
    node->name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHName, ECBase::ECString());
    ObjectNodeBlueprint *child = 0;
    ChildListPtr list;
    {
        ChildListPtr output;
        reader->GetListPtrById(&output, Gff4::FieldId::MMHChildren);
        list = output;
    }
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        ChildListEntry *entry = (ChildListEntry *)(list.data + 1) + i;
        int dataOffset = entry->offset;
        _ReadBarrier();
        Gff4::StructReader sub;
        ChildRef(list.block, list.imageSize, dataOffset, entry->type).GetStructReader((unsigned int *)&sub);
        unsigned label = sub.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x72747461: // attr
            goto checkChild;
        case 0x65646f6e:
            child = ReadBoneBlueprint(&sub);
            break;
        case 0x61746f72:
            ReadNodeRotation(&sub, node);
            break;
        case 0x676d656e:
            child = ReadEmitterGroupBlueprint(&sub);
            break;
        case 0x67746d65:
            child = ReadEmitterTargetBlueprint(&sub);
            break;
        case 0x6868736d:
            child = ReadMeshBlueprint(&sub);
            break;
        case 0x6c737274:
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6c727477:
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x6e72746e:
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x70616e73:
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x70727375:
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x72706c6e:
            child = ReadLightProbeBlueprint(&sub);
            break;
        case 0x746c616e:
            child = ReadAmbientLightBlueprint(&sub);
            break;
        case 0x746c636e:
            child = ReadClothBlueprint(&sub);
            break;
        case 0x746c706e:
            child = ReadPointLightBlueprint(&sub);
            break;
        case 0x74737263:
            child = ReadCrustBlueprint(&sub);
            break;
        case 0x74727078:
            ReadExport(&sub, node);
            break;
        case 0x746d656e:
            child = ReadEmitterBlueprint(&sub);
            break;
        }
    checkChild:
        if (child)
        {
            node->children.push_back(child);
            child = 0;
        }
    }
    if (path->RawFirst() != 0)
    {
        unsigned *last = path->RawLast();
        if ((unsigned)(last - path->RawFirst()) > 0)
            path->RawLastRef() = last - 1;
    }
    return node;
}

static __forceinline void *FindField_5902D0(Gff4::StructReader *reader, unsigned id)
{
    return reader->GetTemplateView().FindFieldById(id);
}

// FUNCTION: 0x005902D0
bool GraphicsStructures::ModelHierarchyReader::ReadEmitterSplatParams(Gff4::StructReader *reader,
                                                                      ObjectNodeEmitterBlueprint *emitterBlueprint)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 30;
        path = &fieldIds;
        path->push_back(tag);
    }
    // One scratch word serves as every field's default value and as the list counter.
    union Scratch {
        float f;
        unsigned d;
        unsigned char b;
        unsigned remaining;
    };
    Scratch &scratch = *reinterpret_cast<Scratch *>(&emitterBlueprint);
    ObjectNodeEmitterBlueprint *__restrict node = emitterBlueprint;
    {
        void *field;
        scratch.f = 0.0f;
        field = FindField_5902D0(reader, Gff4::FieldId::MMHNodeEmitSplatParamsWidth);
        node->splat.width = reader->ReadFloat(field, &scratch.f);
        scratch.f = 0.0f;
        field = FindField_5902D0(reader, Gff4::FieldId::MMHNodeEmitSplatParamsHeight);
        node->splat.height = reader->ReadFloat(field, &scratch.f);
        scratch.d = 0;
        field = FindField_5902D0(reader, Gff4::FieldId::MMHNodeEmitSplatParamsNumsamplesWidth);
        node->splat.gridColumns = reader->ReadDword((unsigned *)field, &scratch.d);
        scratch.d = 0;
        field = FindField_5902D0(reader, Gff4::FieldId::MMHNodeEmitSplatParamsNumsamplesHeight);
        node->splat.gridRows = reader->ReadDword((unsigned *)field, &scratch.d);
        scratch.f = 0.0f;
        field = FindField_5902D0(reader, Gff4::FieldId::MMHNodeEmitSplatParamsOrientationRange);
        node->splat.rotationRange = reader->ReadFloat(field, &scratch.f);
        scratch.f = 0.0f;
        field = FindField_5902D0(reader, Gff4::FieldId::MMHNodeEmitSplatParamsLife);
        node->splat.lifetime = reader->ReadFloat(field, &scratch.f);
    }
    node->splat.name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHNodeEmitSplatParamsMaterialName, ECBase::ECString());
    {
        struct ColourMultiplierDefault
        {
            float x, y, z, w;
        };
        ColourMultiplierDefault one = {1.0f, 1.0f, 1.0f, 1.0f};
        Gff4::TemplateView ref;
        unsigned *v =
            (unsigned *)reader->ReadVector4ById(&ref, Gff4::FieldId::MMHNodeEmitSplatparamsAgemapColorMultiplier, &one);
        ((unsigned *)&node->splat.colourMultiplier.x)[0] = v[0];
        _ReadWriteBarrier();
        ((unsigned *)&node->splat.colourMultiplier.x)[1] = v[1];
        _ReadWriteBarrier();
        ((unsigned *)&node->splat.colourMultiplier.x)[2] = v[2];
        _ReadWriteBarrier();
        ((unsigned *)&node->splat.colourMultiplier.x)[3] = v[3];
    }
    {
        void *field;
        scratch.b = 0;
        field = FindField_5902D0(reader, Gff4::FieldId::MMHNodeEmitSplatParamsFlipbookType);
        node->splat.flip.flag0 = reader->ReadByte(field, &scratch.b);
        scratch.f = 0.0f;
        field = FindField_5902D0(reader, Gff4::FieldId::MMHNodeEmitSplatParamsFlipbookFramesPerSecond);
        node->splat.flip.unk4 = reader->ReadFloat(field, &scratch.f);
        scratch.b = 0;
        field = FindField_5902D0(reader, Gff4::FieldId::MMHNodeEmitSplatParamsFlipbookRows);
        node->splat.flip.flag1 = reader->ReadByte(field, &scratch.b);
        scratch.b = 0;
        field = FindField_5902D0(reader, Gff4::FieldId::MMHNodeEmitSplatParamsFlipbookColumns);
        node->splat.flip.flag2 = reader->ReadByte(field, &scratch.b);
        scratch.b = 0;
        field = FindField_5902D0(reader, Gff4::FieldId::MMHNodeEmitSplatParamsFlipbookRandomStartFrame);
        node->splat.flip.flag3 = reader->ReadByte(field, &scratch.b) != 0;
        scratch.b = 0;
        field = FindField_5902D0(reader, Gff4::FieldId::MMHNodeEmitSplatparamsHoldLastFrame);
        node->splat.flip.flag8 = reader->ReadByte(field, &scratch.b) != 0;
        {
            ChildListPtr list;
            reader->GetListPtrById(&list, Gff4::FieldId::MMHChildren);
            unsigned count = list.data ? *list.data : 0;
            _ReadBarrier();
            if (count > 0)
            {
                unsigned short *e = (unsigned short *)(list.data + 1);
                scratch.remaining = count;
                do
                {
                    int dataOffset = *(int *)(e + 2);
                    _ReadBarrier();
                    Gff4::StructReader sub;
                    ChildRef(list.block, list.imageSize, dataOffset, *e).GetStructReader((unsigned int *)&sub);
                    int label = sub.GetTemplateView().GetLabel();
                    switch (label)
                    {
                    case 0x70616d61:
                        ReadNodeAgeMaps(&sub, node, &node->splat.list);
                        break;
                    case 0x74727078:
                        ReadExport(&sub, node);
                        break;
                    }
                    e += 4;
                    --scratch.remaining;
                } while (scratch.remaining);
            }
        }
    }
    if (path->RawFirst() != 0)
    {
        unsigned *last = path->RawLast();
        if ((unsigned)(last - path->RawFirst()) > 0)
            path->RawLastRef() = last - 1;
    }
    return true;
}

// FUNCTION: 0x00590B90
bool GraphicsStructures::ModelHierarchyReader::ReadClothAttachmentList(Gff4::StructReader *reader,
                                                                       ObjectNodeClothBlueprint *cloth)
{
    unsigned fieldId = 15;
    ECBase::ECDynArray<unsigned> *path = &fieldIds;
    path->push_back(fieldId);

    union {
        Gff4::ListPtr list;
        Gff4::GenericRef ref;
    };
    reader->GetListPtrById(&list, Gff4::FieldId::MMHChildren);
    unsigned count = list.Count();
    _WriteBarrier();
    if (count > 0)
    {
        unsigned imageSize = list.imageSize;
        Block *block = list.block;
        const unsigned *__restrict entry = list.list + 1;
        unsigned remaining = count;
        do
        {
            unsigned type = static_cast<unsigned short>(entry[0]);
            unsigned offset = static_cast<const volatile unsigned &>(entry[1]);
            ref.block = block;
            ref.a = offset;
            ref.imageSize = imageSize;
            ref.unkC = type;
            Gff4::StructReader child;
            ref.GetStructReader(reinterpret_cast<unsigned *>(&child));
            if (child.GetTemplateView().GetLabel() == ' tta')
                ReadClothAttachment(&child, cloth);
            entry += 2;
        } while (--remaining);
    }
    path->pop_back();
    return true;
}

// FUNCTION: 0x00590C80
GraphicsStructures::ModelHierarchyReader::ModelHierarchyReader(unsigned int arg) : unk20(arg)
{
}

// FUNCTION: 0x00590CF0
ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadUsePointBlueprint(Gff4::StructReader *reader)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 25;
        path = &fieldIds;
        path->push_back(tag);
    }
    ObjectNodeUsePointBlueprint *node = new ObjectNodeUsePointBlueprint;
    if (!node)
        return 0;
    node->name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHName, ECBase::ECString());
    ObjectNodeBlueprint *child = 0;
    ChildListPtr list;
    {
        ChildListPtr output;
        reader->GetListPtrById(&output, Gff4::FieldId::MMHChildren);
        list = output;
    }
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        ChildListEntry *entry = (ChildListEntry *)(list.data + 1) + i;
        int dataOffset = entry->offset;
        _ReadBarrier();
        Gff4::StructReader sub;
        ChildRef(list.block, list.imageSize, dataOffset, entry->type).GetStructReader((unsigned int *)&sub);
        unsigned label = sub.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x72747461: // attr
            goto checkChild;
        case 0x65646f6e:
            child = ReadBoneBlueprint(&sub);
            break;
        case 0x61746f72:
            ReadNodeRotation(&sub, node);
            break;
        case 0x676d656e:
            child = ReadEmitterGroupBlueprint(&sub);
            break;
        case 0x67746d65:
            child = ReadEmitterTargetBlueprint(&sub);
            break;
        case 0x6868736d:
            child = ReadMeshBlueprint(&sub);
            break;
        case 0x6c737274:
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6c727477:
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x6e72746e:
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x70616e73:
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x70727375:
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x72706c6e:
            child = ReadLightProbeBlueprint(&sub);
            break;
        case 0x746c616e:
            child = ReadAmbientLightBlueprint(&sub);
            break;
        case 0x746c636e:
            child = ReadClothBlueprint(&sub);
            break;
        case 0x746c706e:
            child = ReadPointLightBlueprint(&sub);
            break;
        case 0x74737263:
            child = ReadCrustBlueprint(&sub);
            break;
        case 0x74727078:
            ReadExport(&sub, node);
            break;
        case 0x746d656e:
            child = ReadEmitterBlueprint(&sub);
            break;
        }
    checkChild:
        if (child)
        {
            node->children.push_back(child);
            child = 0;
        }
    }
    if (path->RawFirst() != 0)
    {
        unsigned *last = path->RawLast();
        if ((unsigned)(last - path->RawFirst()) > 0)
            path->RawLastRef() = last - 1;
    }
    return node;
}

// FUNCTION: 0x00591070
ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadEmitterGroupBlueprint(Gff4::StructReader *reader)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 29;
        path = &fieldIds;
        path->push_back(tag);
    }
    ObjectNodeEmitterGroupBlueprint *node = new ObjectNodeEmitterGroupBlueprint;
    if (!node)
        return 0;
    node->name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHName, ECBase::ECString());
    node->name2 = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHMaterialObject, ECBase::ECString());
    ObjectNodeBlueprint *child = 0;
    ChildListPtr list;
    {
        ChildListPtr output;
        reader->GetListPtrById(&output, Gff4::FieldId::MMHChildren);
        list = output;
    }
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        ChildListEntry *entry = (ChildListEntry *)(list.data + 1) + i;
        int dataOffset = entry->offset;
        _ReadBarrier();
        Gff4::StructReader sub;
        ChildRef(list.block, list.imageSize, dataOffset, entry->type).GetStructReader((unsigned int *)&sub);
        unsigned label = sub.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x65646f6e:
            child = ReadBoneBlueprint(&sub);
            break;
        case 0x61746f72:
            ReadNodeRotation(&sub, node);
            break;
        case 0x676d656e:
            child = ReadEmitterGroupBlueprint(&sub);
            break;
        case 0x67746d65:
            child = ReadEmitterTargetBlueprint(&sub);
            break;
        case 0x6868736d:
            child = ReadMeshBlueprint(&sub);
            break;
        case 0x6c737274:
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6c727477:
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x6e72746e:
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x70616e73:
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x70727375:
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x72706c6e:
            child = ReadLightProbeBlueprint(&sub);
            break;
        case 0x746c616e:
            child = ReadAmbientLightBlueprint(&sub);
            break;
        case 0x746c636e:
            child = ReadClothBlueprint(&sub);
            break;
        case 0x746c706e:
            child = ReadPointLightBlueprint(&sub);
            break;
        case 0x74737263:
            child = ReadCrustBlueprint(&sub);
            break;
        case 0x74727078:
            ReadExport(&sub, node);
            break;
        case 0x746d656e:
            child = ReadEmitterBlueprint(&sub);
            break;
        }
        if (child)
        {
            node->children.push_back(child);
            child = 0;
        }
    }
    if (path->RawFirst() != 0)
    {
        unsigned *last = path->RawLast();
        if ((unsigned)(last - path->RawFirst()) > 0)
            path->RawLastRef() = last - 1;
    }
    return node;
}

// FUNCTION: 0x00591460
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadCrustBlueprint(
    Gff4::StructReader *reader)
{
    ECBase::ECDynArray<unsigned int> *path;
    {
        unsigned int tag = 23;
        path = &fieldIds;
        path->push_back(tag);
    }
    ObjectNodeCrustBlueprint *node = new ObjectNodeCrustBlueprint;
    if (node == 0)
        return 0;
    node->name = (reader->*reinterpret_cast<StringReader_58FAC0>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHName, ECBase::ECString());
    {
        unsigned char def = 0;
        void *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodeCrustHookID);
        node->hookId = reader->ReadByte(field, &def);
    }
    ObjectNodeBlueprint *child = 0;
    ListPtr_58FAC0 list;
    reader->GetListPtrById(&list, Gff4::FieldId::MMHChildren);
    unsigned int remaining;
    unsigned int n = list.Count();
    _WriteBarrier();
    if (n > 0)
    {
        const unsigned int *p = list.data + 1;
        remaining = n;
        do
        {
            Gff4::StructReader sub;
            list.GetElement(p).GetStructReader(reinterpret_cast<unsigned int *>(&sub));
            unsigned int label = sub.GetTemplateView().GetLabel();
            switch (label)
            {
            case 0x72747461:
                goto checkChild;
            case 0x65646f6e:
                child = ReadBoneBlueprint(&sub);
                break;
            case 0x61746f72:
                ReadNodeRotation(&sub, node);
                break;
            case 0x676d656e:
                child = ReadEmitterGroupBlueprint(&sub);
                break;
            case 0x67746d65:
                child = ReadEmitterTargetBlueprint(&sub);
                break;
            case 0x6868736d:
                child = ReadMeshBlueprint(&sub);
                break;
            case 0x6e72746e:
                child = ReadTerrainBlueprint(&sub);
                break;
            case 0x6c737274:
                ReadNodeTranslation(&sub, node);
                break;
            case 0x6c727477:
                child = ReadWeapontrailBlueprint(&sub);
                break;
            case 0x70616e73:
                child = ReadSnaptoPointBlueprint(&sub);
                break;
            case 0x72706c6e:
                child = ReadLightProbeBlueprint(&sub);
                break;
            case 0x70727375:
                child = ReadUsePointBlueprint(&sub);
                break;
            case 0x746c616e:
                child = ReadAmbientLightBlueprint(&sub);
                break;
            case 0x746c636e:
                child = ReadClothBlueprint(&sub);
                break;
            case 0x746c706e:
                child = ReadPointLightBlueprint(&sub);
                break;
            case 0x74737263:
                child = ReadCrustBlueprint(&sub);
                break;
            case 0x74727078:
                ReadExport(&sub, node);
                break;
            case 0x746d656e:
                child = ReadEmitterBlueprint(&sub);
                break;
            case 0x786f6262:
                ReadNodeBoundingBox(&sub, blueprint);
                break;
            }
        checkChild:
            if (child != 0)
            {
                node->children.push_back(child);
                child = 0;
            }
            p += 2;
        } while (--remaining != 0);
    }
    unsigned int depth = 0;
    if (path->RawFirst())
        depth = path->RawLast() - path->RawFirst();
    if (depth)
        path->RawLastRef() = path->RawLast() - 1;
    return node;
}

static __forceinline void *ClothFieldById_5918A0(Gff4::StructReader *reader, unsigned id)
{
    Gff4::TemplateView view;
    return reader->GetTemplateView(&view)->FindFieldById(id);
}

static __forceinline void SetClothFlag(unsigned &flags, unsigned mask, bool value)
{
    if (value)
        flags |= mask;
    else
        flags &= ~mask;
}

// Each float default of ReadClothBlueprint takes an 8-byte slot of its own.
struct FloatDefault_5918A0
{
    float value;
    int pad4;
};

// The list element as ReadClothBlueprint builds it: the fields in order.
struct ClothChildRef_5918A0 : Gff4::GenericRef
{
    __forceinline ClothChildRef_5918A0(Block *b, unsigned int size, unsigned int offset, unsigned int type)
    {
        block = b;
        imageSize = size;
        a = offset;
        unkC = type;
    }
};

// the vector's four words at once (movaps): the description keeps the fourth as padding
static __forceinline void StoreVector_5918A0(float *dst, const Math::Vector4f &v)
{
    *reinterpret_cast<__m128 *>(dst) = v.v;
}

// FUNCTION: 0x005918A0
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadClothBlueprint(
    Gff4::StructReader *reader)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 13;
        path = &fieldIds;
        path->push_back(tag);
    }
    ObjectNodeClothBlueprint *node = new ObjectNodeClothBlueprint;
    if (!node)
        return 0;

    ClothDescription *cloth = new ClothDescription;
    if (!cloth)
    {
        delete node;
        return 0;
    }
    node->clothDesc = cloth;
    node->name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHName, ECBase::ECString());
    node->w130 = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHID, ECBase::ECString());
    node->w14C = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHMaterialObject, ECBase::ECString());
    node->w168 = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHMaterialLibrary, ECBase::ECString());
    unsigned char zeroByte;
    unsigned char &b = zeroByte;
    b = 0;

    {
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHMeshCastRuntimeShadow);
        node->b184 = reader->ReadByte(field, &b) != 0;
    }
    {
        FloatDefault_5918A0 storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothThickness);
        zero = reader->ReadFloat(field, &zero);
        cloth->thickness = zero;
    }
    {
        FloatDefault_5918A0 storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothDensity);
        zero = reader->ReadFloat(field, &zero);
        cloth->density = zero;
    }
    {
        FloatDefault_5918A0 storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothBendingStiffness);
        zero = reader->ReadFloat(field, &zero);
        cloth->bendingStiffness = zero;
    }
    {
        FloatDefault_5918A0 storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothStretchingStiffness);
        zero = reader->ReadFloat(field, &zero);
        cloth->stretchingStiffness = zero;
    }
    {
        FloatDefault_5918A0 storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothDampingCoefficient);
        zero = reader->ReadFloat(field, &zero);
        cloth->dampingCoefficient = zero;
    }
    {
        FloatDefault_5918A0 storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothFriction);
        zero = reader->ReadFloat(field, &zero);
        cloth->friction = zero;
    }
    {
        FloatDefault_5918A0 storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothPressure);
        zero = reader->ReadFloat(field, &zero);
        cloth->pressure = zero;
    }
    {
        FloatDefault_5918A0 storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothTearFactor);
        zero = reader->ReadFloat(field, &zero);
        cloth->tearFactor = zero;
    }
    {
        FloatDefault_5918A0 storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothCollisionResponseCoefficient);
        zero = reader->ReadFloat(field, &zero);
        cloth->collisionResponseCoefficient = zero;
    }
    {
        FloatDefault_5918A0 storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothAttachmentResponseCoefficient);
        zero = reader->ReadFloat(field, &zero);
        cloth->attachmentResponseCoefficient = zero;
    }
    {
        FloatDefault_5918A0 storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothAttachmentTearFactor);
        zero = reader->ReadFloat(field, &zero);
        cloth->attachmentTearFactor = zero;
    }
    {
        unsigned zero = 0;
        const_cast<int &>(cloth->solverIterations) = reader->ReadDword(
            static_cast<unsigned *>(ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothSolverIterations)), &zero);
    }
    {
        Math::Vector4f zero(0.0f, 0.0f, 0.0f);
        Math::Vector4f v;
        reader->ReadFloatVector3(&v, ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothExternalAcceleration),
                                 &zero.x);
        StoreVector_5918A0(&cloth->externalAccelerationX, v);
    }
    {
        FloatDefault_5918A0 storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothWakeUpCounter);
        zero = reader->ReadFloat(field, &zero);
        cloth->wakeUpCounter = zero;
    }
    {
        FloatDefault_5918A0 storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothSleepLinearVelocity);
        zero = reader->ReadFloat(field, &zero);
        cloth->sleepLinearVelocity = zero;
    }
    unsigned &clothFlags = reinterpret_cast<unsigned &>(const_cast<int &>(cloth->flags));
    {
        zeroByte = 0;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothFlagPressure);
        SetClothFlag(clothFlags, 0x1, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothFlagStatic);
        SetClothFlag(clothFlags, 0x2, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothFlagDisableCollision);
        SetClothFlag(clothFlags, 0x4, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothFlagSelfcollision);
        SetClothFlag(clothFlags, 0x8, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothFlagVisualization);
        SetClothFlag(clothFlags, 0x10, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothFlagGravity);
        SetClothFlag(clothFlags, 0x20, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothFlagBending);
        SetClothFlag(clothFlags, 0x40, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothFlagBendingOrtho);
        SetClothFlag(clothFlags, 0x80, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothFlagDamping);
        SetClothFlag(clothFlags, 0x100, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothFlagCollisionTwoway);
        SetClothFlag(clothFlags, 0x200, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothFlagTriangleCollision);
        SetClothFlag(clothFlags, 0x800, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothFlagTearable);
        SetClothFlag(clothFlags, 0x1000, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothFlagHardware);
        SetClothFlag(clothFlags, 0x2000, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothFlagComdamping);
        SetClothFlag(clothFlags, 0x4000, reader->ReadByte(field, &zeroByte) != 0);
    }
    unsigned flags = 0;
    zeroByte = 0;
    {
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHShapeCollisionMaskAll);
        flags = reader->ReadByte(field, &zeroByte) ? ~0u : 0;
    }
    zeroByte = 0;
    {
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHShapeCollisionMaskNone);
        reader->ReadByte(field, &zeroByte);
    }
    zeroByte = 0;
    {
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHShapeCollisionMaskItems);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x1 : 0;
    }
    zeroByte = 0;
    {
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHShapeCollisionMaskCreatures);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x2 : 0;
    }
    zeroByte = 0;
    {
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHShapeCollisionMaskPlaceables);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x4 : 0;
    }
    zeroByte = 0;
    {
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHShapeCollisionMaskTriggers);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x8 : 0;
    }
    zeroByte = 0;
    {
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHShapeCollisionMaskStaticGeometry);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x20 : 0;
    }
    zeroByte = 0;
    {
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHShapeCollisionMaskNonwalkable);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x1000000 : 0;
    }
    zeroByte = 0;
    {
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHShapeCollisionMaskWalkable);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x2000000 : 0;
    }
    zeroByte = 0;
    {
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHShapeCollisionMaskWater);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x100 : 0;
    }
    zeroByte = 0;
    {
        void *field = ClothFieldById_5918A0(reader, Gff4::FieldId::MMHShapeCollisionMaskTerrainWall);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x10000 : 0;
    }
    if (flags)
        flags |= 0x80000000;
    const_cast<int &>(cloth->groupsMaskBits) = flags;
    cloth->clothMeshStream = new Physics::MemoryStream;
    {
        // the cooked mesh blob: MakeListReader writes the list's data and its offset; the blob is
        // its byte count followed by the bytes
        int list[2];
        reader->MakeListReader(list, ClothFieldById_5918A0(reader, Gff4::FieldId::MMHClothCookedDataStream));
        Physics::MemoryStream *stream = cloth->clothMeshStream;
        stream->storeBuffer(list[0] + list[1] + 4,
                            list[0] && list[1] != -1 ? *reinterpret_cast<const int *>(list[0] + list[1]) : 0);
    }
    ObjectNodeBlueprint *child = 0;
    ChildListPtr list;
    reader->GetListPtrById(&list, Gff4::FieldId::MMHChildren);
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        ChildListEntry *entry = reinterpret_cast<ChildListEntry *>(list.data + 1) + i;
        int dataOffset = entry->offset;
        _ReadBarrier();

        Gff4::StructReader sub;
        ClothChildRef_5918A0(list.block, list.imageSize, dataOffset, entry->type).GetStructReader((unsigned int *)&sub);

        unsigned label = sub.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x6c746163:
            ReadClothAttachmentList(&sub, node);
            break;
        case 0x7267736d:
            ReadClothMeshGroup(&sub, node);
            break;
        case 0x72747461: // attr
            goto checkChild;
        case 0x65646f6e: // node
            child = ReadBoneBlueprint(&sub);
            break;
        case 0x61746f72: // rota
            ReadNodeRotation(&sub, node);
            break;
        case 0x676d656e: // nemg
            child = ReadEmitterGroupBlueprint(&sub);
            break;
        case 0x67746d65: // emtg
            child = ReadEmitterTargetBlueprint(&sub);
            break;
        case 0x6868736d: // mshh
            child = ReadMeshBlueprint(&sub);
            break;
        case 0x6e72746e: // ntrn
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x6c737274: // trsl
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6c727477: // wtrl
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x70616e73: // snap
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x72706c6e: // nlpr
            child = ReadLightProbeBlueprint(&sub);
            break;
        case 0x70727375: // usrp
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x746c616e: // nalt
            child = ReadAmbientLightBlueprint(&sub);
            break;
        case 0x746c636e: // nclt
            child = ReadClothBlueprint(&sub);
            break;
        case 0x746c706e: // nplt
            child = ReadPointLightBlueprint(&sub);
            break;
        case 0x74737263: // crst
            child = ReadCrustBlueprint(&sub);
            break;
        case 0x74727078: // xprt
            ReadExport(&sub, node);
            break;
        case 0x746d656e: // nemt
            child = ReadEmitterBlueprint(&sub);
            break;
        }
    checkChild:
        if (child)
        {
            node->children.push_back(child);
            child = 0;
        }
    }
    if (path->InlineSize() > 0)
        path->RawLastRef() = path->RawLast() - 1;
    return node;
}

// FUNCTION: 0x005927B0
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadTerrainBlueprint(
    Gff4::StructReader *reader)
{
    fieldIds.push_back(12);
    ObjectNodeTerrainBlueprint *node = new ObjectNodeTerrainBlueprint;
    if (node == 0)
        return 0;
    node->name = (reader->*reinterpret_cast<StringReader_58FAC0>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHName, ECBase::ECString());
    node->name0 = (reader->*reinterpret_cast<StringReader_58FAC0>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHID, ECBase::ECString());
    node->name1 = (reader->*reinterpret_cast<StringReader_58FAC0>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHMaterialObject, ECBase::ECString());
    node->name2 = (reader->*reinterpret_cast<StringReader_58FAC0>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHMaterialLibrary, ECBase::ECString());
    ObjectNodeBlueprint *child = 0;
    ListPtr_58FAC0 list;
    reader->GetListPtrById(&list, Gff4::FieldId::MMHChildren);
    unsigned int n = list.Count();
    _WriteBarrier();
    if (n > 0)
    {
        const unsigned int *p = list.data + 1;
        unsigned int remaining = n;
        unsigned int imageSize = list.size;
        do
        {
            Gff4::StructReader sub;
            list.GetElement(p, imageSize).GetStructReader(reinterpret_cast<unsigned int *>(&sub));
            unsigned int label = sub.GetTemplateView().GetLabel();
            switch (label)
            {
            case 0x72747461:
                goto checkChild;
            case 0x65646f6e:
                child = ReadBoneBlueprint(&sub);
                break;
            case 0x61746f72:
                ReadNodeRotation(&sub, node);
                break;
            case 0x676d656e:
                child = ReadEmitterGroupBlueprint(&sub);
                break;
            case 0x67746d65:
                child = ReadEmitterTargetBlueprint(&sub);
                break;
            case 0x6868736d:
                child = ReadMeshBlueprint(&sub);
                break;
            case 0x6e72746e:
                child = ReadTerrainBlueprint(&sub);
                break;
            case 0x6c737274:
                ReadNodeTranslation(&sub, node);
                break;
            case 0x6c727477:
                child = ReadWeapontrailBlueprint(&sub);
                break;
            case 0x70616e73:
                child = ReadSnaptoPointBlueprint(&sub);
                break;
            case 0x72706c6e:
                child = ReadLightProbeBlueprint(&sub);
                break;
            case 0x70727375:
                child = ReadUsePointBlueprint(&sub);
                break;
            case 0x746c616e:
                child = ReadAmbientLightBlueprint(&sub);
                break;
            case 0x746c636e:
                child = ReadClothBlueprint(&sub);
                break;
            case 0x746c706e:
                child = ReadPointLightBlueprint(&sub);
                break;
            case 0x74737263:
                child = ReadCrustBlueprint(&sub);
                break;
            case 0x74727078:
                ReadExport(&sub, node);
                break;
            case 0x746d656e:
                child = ReadEmitterBlueprint(&sub);
                break;
            }
        checkChild:
            if (child != 0)
            {
                node->children.push_back(child);
                child = 0;
            }
            p += 2;
        } while (--remaining != 0);
    }
    fieldIds.pop_back();
    return node;
}

// FUNCTION: 0x00592C60
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadEmitterBlueprint(
    Gff4::StructReader *structReader)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 8;
        path = &fieldIds;
        path->push_back(tag);
    }

    ObjectNodeEmitterBlueprint *bp = new ObjectNodeEmitterBlueprint();
    if (bp == 0)
    {
        return 0;
    }

    bp->name = structReader->ReadWStringById(0x1770, ECBase::ECString());
    bp->materialName = structReader->ReadWStringById(0x1771, ECBase::ECString());
    bp->wsB = structReader->ReadWStringById(0x1772, ECBase::ECString());

    bp->birthrate = ReadSpawnFloat(structReader, 0x177b, 0.0f);
    bp->birthrateRange = ReadSpawnFloat(structReader, 0x177c, 0.0f);
    bp->life = ReadSpawnFloat(structReader, 0x177d, 0.0f);
    bp->lifeRange = ReadSpawnFloat(structReader, 0x177e, 0.0f);
    bp->scaleRange = ReadSpawnFloat(structReader, 0x177f, 0.0f);
    bp->initialSpeed = ReadSpawnFloat(structReader, 0x1780, 0.0f);
    bp->initialSpeedRange = ReadSpawnFloat(structReader, 0x1781, 0.0f);
    bp->acceleration = ReadSpawnFloat(structReader, 0x1782, 0.0f);
    bp->gravityMultiplier = ReadSpawnFloat(structReader, 0x178f, 0.0f);
    bp->unk19C = ReadSpawnFloat(structReader, 0x189b, 0.0f);
    bp->unk1A0 = ReadSpawnFloat(structReader, 0x189c, 0.0f);
    bp->initialRotationSpeed = ReadSpawnFloat(structReader, 0x1783, 0.0f);
    bp->initialRotationSpeedRange = ReadSpawnFloat(structReader, 0x1784, 0.0f);
    bp->rotationalAcceleration = ReadSpawnFloat(structReader, 0x1785, 0.0f);

    bp->worldAxisAcceleration = ReadSpawnVector(structReader, 0x1896, Math::Vector4f(0.0f, 0.0f, 0.0f)).v;
    bp->invMovementSpreadUpdateDelay = ReadSpawnFloat(structReader, 0x1786, 0.0f);
    const double radiansPerDegree = 0.017453279346227646;
    bp->spawnSpreadX = (float)(ReadSpawnFloat(structReader, 0x1787, 0.0f) * radiansPerDegree);
    bp->spawnSpreadY = (float)(ReadSpawnFloat(structReader, 0x1788, 0.0f) * radiansPerDegree);
    bp->movementSpreadX = (float)(ReadSpawnFloat(structReader, 0x1789, 0.0f) * radiansPerDegree);
    bp->movementSpreadY = (float)(ReadSpawnFloat(structReader, 0x178a, 0.0f) * radiansPerDegree);

    bp->wsC = structReader->ReadWStringById(0x1828, ECBase::ECString());
    bp->targetAttraction = ReadSpawnFloat(structReader, 0x1829, 0.0f);
    bp->targetRadius = ReadSpawnFloat(structReader, 0x182a, 0.0f);

    {
        Math::Vector4f def4;
        def4.x = 1.0f;
        def4.y = 1.0f;
        def4.z = 1.0f;
        def4.w = 1.0f;
        Math::Float4 out4;
        const void *color = structReader->ReadVector4ById(&out4, 0x1887, &def4);
        memcpy(&bp->ageMapColorMultiplier, color, sizeof(out4));
    }

    bp->ageMapScaleXMultiplier = ReadSpawnFloat(structReader, 0x1888, 1.0f);
    bp->ageMapScaleYMultiplier = ReadSpawnFloat(structReader, 0x1889, 1.0f);

    bp->b130_2 = ReadSpawnByte(structReader, 0x178c, 0) != 0;
    bp->b130_3 = ReadSpawnByte(structReader, 0x178e, 0) != 0;
    bp->b130_4 = ReadSpawnByte(structReader, 0x1790, 0) != 0;
    bp->b130_5 = ReadSpawnByte(structReader, 0x1791, 0) != 0;
    bp->b131_1 = ReadSpawnByte(structReader, 0x1792, 0) != 0;
    bp->b131_2 = ReadSpawnByte(structReader, 0x1793, 0) != 0;
    bp->b131_3 = ReadSpawnByte(structReader, 0x1794, 0) != 0;
    bp->b131_7 = ReadSpawnByte(structReader, 0x182b, 0) != 0;
    bp->b132_0 = ReadSpawnByte(structReader, 0x182c, 0) != 0;
    bp->b130_0 = ReadSpawnByte(structReader, 0x185f, 0) != 0;
    bp->b130_1 = ReadSpawnByte(structReader, 0x1863, 0) != 0;
    bp->b131_5 = ReadSpawnByte(structReader, 0x189a, 0) != 0;

    bp->unk16C = ReadEmitterDword(structReader, 0x1795, 0);
    bp->unk170 = ReadEmitterDword(structReader, 0x1796, 0);
    bp->i174 = ReadSpawnByte(structReader, 0x185a, 0);

    bp->f2A4 = ReadSpawnFloat(structReader, 0x188a, 0.0f);
    bp->f2A8 = ReadSpawnFloat(structReader, 0x188b, 0.0f);
    bp->unk2B0 = ReadEmitterDword(structReader, 0x18a4, 1);
    bp->f2B4 = ReadSpawnByte(structReader, 0x18a5, 0) != 0;
    bp->i2B8 = ReadSpawnByte(structReader, 0x18b3, 0);

    bp->unk2D0 = ReadSpawnVector(structReader, 0x189e, Math::Vector4f(0.0f, 0.0f, 0.0f)).v;
    bp->unk2E0 = ReadSpawnVector(structReader, 0x189f, Math::Vector4f(0.0f, 0.0f, 0.0f)).v;

    ECBase::ECString meshName = structReader->ReadWStringById(0x188c, ECBase::ECString());
    bp->meshParticleModel = 0;
    if (meshName.size() != 0)
    {
        GraphicsStructuresManager *mgr = GraphicsStructuresManager::Get();
        bp->meshParticleModel = CreateParticleModel(mgr, meshName, L"ChunkyParticle_" + meshName);
    }

    bp->flip.flag0 = ReadSpawnByte(structReader, 0x182d, 0);
    bp->flip.unk4 = ReadSpawnFloat(structReader, 0x1824, 0.0f);
    bp->flip.flag1 = ReadSpawnByte(structReader, 0x1825, 0);
    bp->flip.flag2 = ReadSpawnByte(structReader, 0x1826, 0);
    bp->flip.flag3 = ReadSpawnByte(structReader, 0x1827, 0) != 0;

    if (bp->wsC.size() != 0)
    {
        bp->b131_6 = 1;
    }

    bp->wsD = structReader->ReadWStringById(0x18b5, ECBase::ECString());
    bp->splat.spawnOnContact = ReadSpawnByte(structReader, 0x18b1, 0) != 0;
    bp->b2BC = ReadSpawnByte(structReader, 0x18c4, 0) != 0;

    ObjectNodeBlueprint *child = 0;
    Gff4::ListPtr list;
    structReader->GetListPtrById(&list, 6999);
    unsigned int count = list.Count();
    for (unsigned int i = 0; i < count; ++i)
    {
        const unsigned *offsetWord = list.list + 2 + 2 * i;
        Gff4::StructReader childReader;
        {
            Gff4::GenericRef ref;
            unsigned type = offsetWord[-1];
            unsigned offset = *offsetWord;
            _ReadBarrier();
            ref.block = list.block;
            ref.unkC = static_cast<unsigned short>(type);
            ref.imageSize = list.imageSize;
            ref.a = offset;
            ref.GetStructReader(reinterpret_cast<unsigned *>(&childReader));
        }
        unsigned label = childReader.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x72747461: // attr
            goto checkChild;
        case 0x616c7073: // spla
            ReadEmitterSplatParams(&childReader, bp);
            break;
        case 0x61746f72: // rota
            ReadNodeRotation(&childReader, bp);
            break;
        case 0x65646f6e: // node
            child = ReadBoneBlueprint(&childReader);
            break;
        case 0x676d656e: // nemg
            child = ReadEmitterGroupBlueprint(&childReader);
            break;
        case 0x67746d65: // emtg
            child = ReadEmitterTargetBlueprint(&childReader);
            break;
        case 0x6868736d: // mshh
            child = ReadMeshBlueprint(&childReader);
            break;
        case 0x6c727477: // wtrl
            child = ReadWeapontrailBlueprint(&childReader);
            break;
        case 0x6c737274: // trsl
            ReadNodeTranslation(&childReader, bp);
            break;
        case 0x6e72746e: // ntrn
            child = ReadTerrainBlueprint(&childReader);
            break;
        case 0x70616d61: // amap
            ReadNodeAgeMaps(&childReader, bp, &bp->unk1D4);
            break;
        case 0x70616e73: // snap
            child = ReadSnaptoPointBlueprint(&childReader);
            break;
        case 0x70727375: // usrp
            child = ReadUsePointBlueprint(&childReader);
            break;
        case 0x72706c6e: // nlpr
            child = ReadLightProbeBlueprint(&childReader);
            break;
        case 0x73616d65: // emas
            ReadEmitterAttachments(&childReader, bp);
            break;
        case 0x746c616e: // nalt
            child = ReadAmbientLightBlueprint(&childReader);
            break;
        case 0x746c636e: // nclt
            child = ReadClothBlueprint(&childReader);
            break;
        case 0x746c706e: // nplt
            child = ReadPointLightBlueprint(&childReader);
            break;
        case 0x746d656e: // nemt
            child = ReadEmitterBlueprint(&childReader);
            break;
        case 0x74727078: // xprt
            ReadExport(&childReader, bp);
            break;
        case 0x74737263: // crst
            child = ReadCrustBlueprint(&childReader);
            break;
        case 0x766e7073: // spnv
            ReadSpawnVolume(&childReader, bp);
            break;
        }
    checkChild:
        if (child != 0)
        {
            bp->children.push_back(child);
            child = 0;
        }
    }

    path->pop_back();
    return bp;
}

// FUNCTION: 0x00593F20
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadLightProbeBlueprint(
    Gff4::StructReader *reader)
{
    fieldIds.push_back(5);
    ObjectNodeLightProbeBlueprint *node = new ObjectNodeLightProbeBlueprint;
    if (node == 0)
        return 0;
    node->name = (reader->*reinterpret_cast<StringReader_58FAC0>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHName, ECBase::ECString());
    ObjectNodeBlueprint *child = 0;
    ListPtr_58FAC0 list;
    reader->GetListPtrById(&list, Gff4::FieldId::MMHChildren);
    unsigned int n = list.Count();
    _WriteBarrier();
    if (n > 0)
    {
        const unsigned int *p = list.data + 1;
        unsigned int remaining = n;
        do
        {
            Gff4::StructReader sub;
            list.GetElement(p).GetStructReader(reinterpret_cast<unsigned int *>(&sub));
            unsigned int label = sub.GetTemplateView().GetLabel();
            switch (label)
            {
            case 0x6c66726e:
                ReadLightProbeEnvMapNode(&sub, node);
                break;
            case 0x7272696e:
                ReadLightProbeIrradianceNode(&sub, node);
                break;
            case 0x72747461:
                goto checkChild;
            case 0x65646f6e:
                child = ReadBoneBlueprint(&sub);
                break;
            case 0x61746f72:
                ReadNodeRotation(&sub, node);
                break;
            case 0x676d656e:
                child = ReadEmitterGroupBlueprint(&sub);
                break;
            case 0x67746d65:
                child = ReadEmitterTargetBlueprint(&sub);
                break;
            case 0x6868736d:
                child = ReadMeshBlueprint(&sub);
                break;
            case 0x6e72746e:
                child = ReadTerrainBlueprint(&sub);
                break;
            case 0x6c737274:
                ReadNodeTranslation(&sub, node);
                break;
            case 0x6c727477:
                child = ReadWeapontrailBlueprint(&sub);
                break;
            case 0x70616e73:
                child = ReadSnaptoPointBlueprint(&sub);
                break;
            case 0x72706c6e:
                child = ReadLightProbeBlueprint(&sub);
                break;
            case 0x70727375:
                child = ReadUsePointBlueprint(&sub);
                break;
            case 0x746c616e:
                child = ReadAmbientLightBlueprint(&sub);
                break;
            case 0x746c636e:
                child = ReadClothBlueprint(&sub);
                break;
            case 0x746c706e:
                child = ReadPointLightBlueprint(&sub);
                break;
            case 0x74737263:
                child = ReadCrustBlueprint(&sub);
                break;
            case 0x74727078:
                ReadExport(&sub, node);
                break;
            case 0x746d656e:
                child = ReadEmitterBlueprint(&sub);
                break;
            }
        checkChild:
            if (child != 0)
            {
                node->children.push_back(child);
                child = 0;
            }
            p += 2;
        } while (--remaining != 0);
    }
    fieldIds.pop_back();
    return node;
}

struct AmbientChildRef : Gff4::GenericRef
{
    __forceinline AmbientChildRef(const Gff4::ListPtr &list, const unsigned *entry)
    {
        unsigned offset = entry[1];
        _ReadBarrier();
        block = list.block;
        imageSize = list.imageSize;
        a = offset;
        unkC = static_cast<unsigned short>(*entry);
    }
};

// FUNCTION: 0x005942F0
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadAmbientLightBlueprint(
    Gff4::StructReader *reader)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 4;
        path = &fieldIds;
        path->push_back(tag);
    }
    ObjectNodeAmbientLightBlueprint *node = new ObjectNodeAmbientLightBlueprint;
    if (!node)
        return 0;
    node->name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHName, ECBase::ECString());
    {
        Math::Float4 def;
        def.x = 0.0f;
        def.y = 0.0f;
        def.z = 0.0f;
        def.w = 0.0f;
        Math::Float4 out;
        const void *color = reader->ReadVector4ById(&out, Gff4::FieldId::MMHNodeAmbientLightColor, &def);
        memcpy(&node->color, color, sizeof(out));
    }
    {
        unsigned char b = 0;
        Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHUseVariationTint);
        node->useVariationTint = reader->ReadByte(field, &b) != 0;
    }
    ObjectNodeBlueprint *child = 0;
    Gff4::ListPtr list;
    reader->GetListPtrById(&list, Gff4::FieldId::MMHChildren);
    unsigned count = list.Count();
    for (unsigned i = 0; i < count; ++i)
    {
        const unsigned *entry = list.list + 1 + 2 * i;
        Gff4::StructReader sub;
        AmbientChildRef(list, entry).GetStructReader(reinterpret_cast<unsigned int *>(&sub));
        unsigned label = sub.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x72747461: // attr
            goto checkChild;
        case 0x61746f72:
            ReadNodeRotation(&sub, node);
            break;
        case 0x65646f6e:
            child = ReadBoneBlueprint(&sub);
            break;
        case 0x676d656e:
            child = ReadEmitterGroupBlueprint(&sub);
            break;
        case 0x67746d65:
            child = ReadEmitterTargetBlueprint(&sub);
            break;
        case 0x6868736d:
            child = ReadMeshBlueprint(&sub);
            break;
        case 0x6c727477:
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x6c737274:
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6e72746e:
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x70616e73:
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x70727375:
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x72706c6e:
            child = ReadLightProbeBlueprint(&sub);
            break;
        case 0x746c616e:
            child = ReadAmbientLightBlueprint(&sub);
            break;
        case 0x746c636e:
            child = ReadClothBlueprint(&sub);
            break;
        case 0x746c706e:
            child = ReadPointLightBlueprint(&sub);
            break;
        case 0x746d656e:
            child = ReadEmitterBlueprint(&sub);
            break;
        case 0x74727078:
            ReadExport(&sub, node);
            break;
        case 0x74737263:
            child = ReadCrustBlueprint(&sub);
            break;
        }
    checkChild:
        if (child)
        {
            node->children.push_back(child);
            child = 0;
        }
    }
    path->pop_back();
    return node;
}

// The list element as ReadPointLightBlueprint builds it: the offset read first.
struct PointLightChildRef_5946F0 : Gff4::GenericRef
{
    __forceinline PointLightChildRef_5946F0(Block *const &b, const unsigned int &size, const ChildListEntry *entry)
    {
        a = entry->offset;
        block = b;
        imageSize = size;
        unkC = entry->type;
    }
};

// FUNCTION: 0x005946F0
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadPointLightBlueprint(
    Gff4::StructReader *reader)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 3;
        path = &fieldIds;
        path->push_back(tag);
    }
    ObjectNodePointLightBlueprint *node = new ObjectNodePointLightBlueprint;
    if (!node)
        return 0;
    node->name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHName, ECBase::ECString());
    {
        Math::Float4 def;
        def.x = 0.0f;
        def.y = 0.0f;
        def.z = 0.0f;
        def.w = 0.0f;
        Math::Float4 out;
        const unsigned *v =
            static_cast<const unsigned *>(reader->ReadVector4ById(&out, Gff4::FieldId::MMHNodePointLightColor, &def));
        unsigned *color = reinterpret_cast<unsigned *>(&node->color.x);
        color[0] = v[0];
        color[1] = v[1];
        color[2] = v[2];
        color[3] = v[3];
    }
    {
        float def = 0.0f;
        void *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodePointLightRadius);
        node->radius = reader->ReadFloat(field, &def);
    }
    {
        float def = 0.0f;
        void *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodePointLightIntensityVariation);
        node->flicker[0] = reader->ReadFloat(field, &def);
    }
    {
        float def = 0.0f;
        void *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodePointLightIntensityPeriod);
        node->flicker[1] = reader->ReadFloat(field, &def);
    }
    {
        float def = 0.0f;
        void *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodePointLightIntensityPeriodDelta);
        node->flicker[2] = reader->ReadFloat(field, &def);
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodePointLightIsStatic);
        node->isStatic = reader->ReadByte(field, &b) != 0;
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHUseVariationTint);
        node->useVariationTint = reader->ReadByte(field, &b) != 0;
    }
    {
        unsigned d = (unsigned)-2;
        void *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHID);
        node->mmhId = reader->ReadDword(static_cast<unsigned *>(field), &d);
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHLightCanBeOccluded);
        const_cast<bool &>(node->canBeOccluded) = reader->ReadByte(field, &b) != 0;
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodeLightVersion);
        // the byte as read: Instantiate and ObjectNodePointLight test it against 0 and 1
        reinterpret_cast<unsigned char &>(const_cast<bool &>(node->version)) = reader->ReadByte(field, &b);
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodeLightAffectDomain);
        switch (reader->ReadByte(field, &b))
        {
        case 0:
            node->affectDomain = 0;
            break;
        case 1:
            node->affectDomain = 1;
            break;
        case 2:
            node->affectDomain = 2;
            break;
        default:
            node->affectDomain = 0;
        }
    }
    ObjectNodeBlueprint *child = 0;
    ChildListPtr list;
    reader->GetListPtrById(&list, Gff4::FieldId::MMHChildren);
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        ChildListEntry *entry = (ChildListEntry *)(list.data + 1) + i;
        Gff4::StructReader sub;
        PointLightChildRef_5946F0(list.block, list.imageSize, entry).GetStructReader((unsigned int *)&sub);
        unsigned label = sub.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x72747461: // attr
            goto checkChild;
        case 0x61746f72:
            ReadNodeRotation(&sub, node);
            break;
        case 0x65646f6e:
            child = ReadBoneBlueprint(&sub);
            break;
        case 0x676d656e:
            child = ReadEmitterGroupBlueprint(&sub);
            break;
        case 0x67746d65:
            child = ReadEmitterTargetBlueprint(&sub);
            break;
        case 0x6868736d:
            child = ReadMeshBlueprint(&sub);
            break;
        case 0x6c727477:
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x6c737274:
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6e72746e:
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x70616e73:
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x70727375:
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x72706c6e:
            child = ReadLightProbeBlueprint(&sub);
            break;
        case 0x746c616e:
            child = ReadAmbientLightBlueprint(&sub);
            break;
        case 0x746c636e:
            child = ReadClothBlueprint(&sub);
            break;
        case 0x746c706e:
            child = ReadPointLightBlueprint(&sub);
            break;
        case 0x746d656e:
            child = ReadEmitterBlueprint(&sub);
            break;
        case 0x74727078:
            ReadExport(&sub, node);
            break;
        case 0x74737263:
            child = ReadCrustBlueprint(&sub);
            break;
        }
    checkChild:
        if (child)
        {
            node->children.push_back(child);
            child = 0;
        }
    }
    if (path->InlineSize() != 0)
        path->RawLastRef() = path->RawLast() - 1;
    return node;
}

static __forceinline Gff4::GenericRef MeshChildRef(const Gff4::ListPtr &list, const unsigned *offsetWord)
{
    unsigned type = offsetWord[-1];
    unsigned offset = *offsetWord;
    Gff4::GenericRef ref;
    ref.unkC = static_cast<unsigned short>(type);
    ref.block = list.block;
    ref.a = offset;
    ref.imageSize = list.imageSize;
    return ref;
}

static __forceinline bool ReadMeshFlag(Gff4::StructReader *reader, unsigned id)
{
    unsigned char fallback = 0;
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadByte(field, &fallback) != 0;
}

// FUNCTION: 0x00594D40
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadMeshBlueprint(
    Gff4::StructReader *reader)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 2;
        path = &fieldIds;
        path->push_back(tag);
    }
    ObjectNodeMeshBlueprint *node = new ObjectNodeMeshBlueprint;
    if (!node)
        return 0;

    node->name = reader->ReadWStringById(Gff4::FieldId::MMHName, ECBase::ECString());
    node->name2 = reader->ReadWStringById(Gff4::FieldId::MMHMeshGroupName, ECBase::ECString());
    node->meshName = reader->ReadWStringById(Gff4::FieldId::MMHID, ECBase::ECString());
    node->materialName = reader->ReadWStringById(Gff4::FieldId::MMHMaterialObject, ECBase::ECString());

    node->unk1A4 = ReadMeshFlag(reader, Gff4::FieldId::MMHMeshCastRuntimeShadow);
    node->unk1A5 = ReadMeshFlag(reader, Gff4::FieldId::MMHMeshCastBakedShadow);
    node->unk1A6 = ReadMeshFlag(reader, Gff4::FieldId::MMHMeshReceiveRuntimeShadow);
    node->unk1A7 = ReadMeshFlag(reader, Gff4::FieldId::MMHMeshReceiveBakedShadow);
    node->unk1A8 = ReadMeshFlag(reader, Gff4::FieldId::MMHMeshCutAway);
    node->unk1A9 = ReadMeshFlag(reader, Gff4::FieldId::MMHMeshPunchThrough);
    node->isVFXMesh = ReadMeshFlag(reader, Gff4::FieldId::MMHMeshIsVFXMesh);
    node->useVariationTint = ReadMeshFlag(reader, Gff4::FieldId::MMHUseVariationTint);
    node->unk1AB = ReadMeshFlag(reader, Gff4::FieldId::MMHMeshDefaultHidden);
    if (node->isVFXMesh)
    {
        Math::Float4 fallback;
        fallback.x = 1.0f;
        fallback.y = 1.0f;
        fallback.z = 1.0f;
        fallback.w = 1.0f;
        Math::Float4 value;
        const void *color = reader->ReadVector4ById(&value, Gff4::FieldId::MMHMeshMaterialColor, &fallback);
        memcpy(&node->vfxColor, color, sizeof(value));
    }

    {
        Gff4::StructReader::ListPointer indices;
        reader->MakeListReader(&indices, reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHMeshBonesUsed));
        if (indices.data && indices.offset != ~0u)
        {
            unsigned *words = reinterpret_cast<unsigned *>(indices.data + indices.offset);
            if (*words > 0)
                AssignUIntVectorFromArray(&node->unk1C0, indices.data, words + 1, *words);
        }
    }

    ECBase::ECString material = reader->ReadWStringById(Gff4::FieldId::MMHNodeMeshName, g_emptyString);
    if (material.length() > 0)
    {
        unsigned i = 0;
        unsigned count = names.size();
        bool found = false;
        do
        {
            if (i >= count)
                break;
            if (material.EqualsNoCase(names[i]) == true)
            {
                node->meshIndex = i;
                found = true;
            }
            ++i;
        } while (!found);
    }

    ObjectNodeBlueprint *child = 0;
    Gff4::ListPtr list;
    reader->GetListPtrById(&list, Gff4::FieldId::MMHChildren);
    unsigned count = list.Count();
    for (unsigned i = 0; i < count; ++i)
    {
        const unsigned *offsetWord = list.list + 2 + 2 * i;
        Gff4::StructReader sub;
        MeshChildRef(list, offsetWord).GetStructReader(reinterpret_cast<unsigned *>(&sub));
        unsigned label = sub.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x72747461: // attr
            goto checkChild;
        case 0x786f6262: // bbox
            ReadNodeBoundingBox(&sub, blueprint);
            break;
        case 0x6c616373: // scal
            ReadNodeScale(&sub, node);
            break;
        case 0x65646f6e: // node
            child = ReadBoneBlueprint(&sub);
            break;
        case 0x61746f72: // rota
            ReadNodeRotation(&sub, node);
            break;
        case 0x676d656e: // nemg
            child = ReadEmitterGroupBlueprint(&sub);
            break;
        case 0x67746d65: // emtg
            child = ReadEmitterTargetBlueprint(&sub);
            break;
        case 0x6868736d: // mshh
            child = ReadMeshBlueprint(&sub);
            break;
        case 0x6e72746e: // ntrn
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x6c737274: // trsl
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6c727477: // wtrl
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x70616e73: // snap
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x72706c6e: // nlpr
            child = ReadLightProbeBlueprint(&sub);
            break;
        case 0x70727375: // usrp
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x746c616e: // nalt
            child = ReadAmbientLightBlueprint(&sub);
            break;
        case 0x746c636e: // nclt
            child = ReadClothBlueprint(&sub);
            break;
        case 0x746c706e: // nplt
            child = ReadPointLightBlueprint(&sub);
            break;
        case 0x74737263: // crst
            child = ReadCrustBlueprint(&sub);
            break;
        case 0x74727078: // xprt
            ReadExport(&sub, node);
            break;
        case 0x746d656e: // nemt
            child = ReadEmitterBlueprint(&sub);
            break;
        }
    checkChild:
        if (child)
        {
            node->children.push_back(child);
            child = 0;
        }
    }
    path->pop_back();
    return node;
}

// FUNCTION: 0x00595610
ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadBoneBlueprint(Gff4::StructReader *reader)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 1;
        path = &fieldIds;
        path->push_back(tag);
    }
    ObjectNodeBoneBlueprint *node = new ObjectNodeBoneBlueprint;
    if (!node)
        return 0;
    node->name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHName, ECBase::ECString());
    if (reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodeSoundMaterial))
    {
        unsigned char zero = 0;
        void *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHNodeSoundMaterial);
        node->soundMaterial = reader->ReadByte(field, &zero);
    }
    {
        unsigned def = 0;
        void *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHBoneIndex);
        node->boneIndex = reader->ReadDword(static_cast<unsigned *>(field), &def);
    }
    ObjectNodeBlueprint *child = 0;
    ChildListPtr list;
    {
        ChildListPtr output;
        reader->GetListPtrById(&output, Gff4::FieldId::MMHChildren);
        list = output;
    }
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        ChildListEntry *entry = (ChildListEntry *)(list.data + 1) + i;
        int dataOffset = entry->offset;
        _ReadBarrier();
        Gff4::StructReader sub;
        ChildRef(list.block, list.imageSize, dataOffset, entry->type).GetStructReader((unsigned int *)&sub);
        unsigned label = sub.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x65646f6e:
            child = ReadBoneBlueprint(&sub);
            break;
        case 0x61746f72:
            ReadNodeRotation(&sub, node);
            break;
        case 0x676d656e:
            child = ReadEmitterGroupBlueprint(&sub);
            break;
        case 0x67746d65:
            child = ReadEmitterTargetBlueprint(&sub);
            break;
        case 0x6868736d:
            child = ReadMeshBlueprint(&sub);
            break;
        case 0x6c737274:
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6c727477:
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x6e72746e:
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x70616e73:
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x70727375:
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x72706c6e:
            child = ReadLightProbeBlueprint(&sub);
            break;
        case 0x746c616e:
            child = ReadAmbientLightBlueprint(&sub);
            break;
        case 0x746c636e:
            child = ReadClothBlueprint(&sub);
            break;
        case 0x746c706e:
            child = ReadPointLightBlueprint(&sub);
            break;
        case 0x74737263:
            child = ReadCrustBlueprint(&sub);
            break;
        case 0x74727078:
            ReadExport(&sub, node);
            break;
        case 0x746d656e:
            child = ReadEmitterBlueprint(&sub);
            break;
        case 0x786f6262:
            ReadNodeBoundingBox(&sub, blueprint);
            break;
        }
        if (child)
        {
            node->children.push_back(child);
            child = 0;
        }
    }
    if (path->RawFirst() != 0)
    {
        unsigned *last = path->RawLast();
        if ((unsigned)(last - path->RawFirst()) > 0)
            path->RawLastRef() = last - 1;
    }
    return node;
}

// FUNCTION: 0x00595A90
ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadEmitterTargetBlueprint(Gff4::StructReader *reader)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 26;
        path = &fieldIds;
        path->push_back(tag);
    }
    ObjectNodeEmitterTargetBlueprint *node = new ObjectNodeEmitterTargetBlueprint;
    if (!node)
        return 0;
    node->name = (reader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(
        Gff4::FieldId::MMHName, ECBase::ECString());
    ObjectNodeBlueprint *child = 0;
    ChildListPtr list;
    {
        ChildListPtr output;
        reader->GetListPtrById(&output, Gff4::FieldId::MMHChildren);
        list = output;
    }
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        ChildListEntry *entry = (ChildListEntry *)(list.data + 1) + i;
        int dataOffset = entry->offset;
        _ReadBarrier();
        Gff4::StructReader sub;
        ChildRef(list.block, list.imageSize, dataOffset, entry->type).GetStructReader((unsigned int *)&sub);
        unsigned label = sub.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x72747461: // attr
            goto checkChild;
        case 0x65646f6e:
            child = ReadBoneBlueprint(&sub);
            break;
        case 0x61746f72:
            ReadNodeRotation(&sub, node);
            break;
        case 0x676d656e:
            child = ReadEmitterGroupBlueprint(&sub);
            break;
        case 0x67746d65:
            child = ReadEmitterTargetBlueprint(&sub);
            break;
        case 0x6868736d:
            child = ReadMeshBlueprint(&sub);
            break;
        case 0x6c737274:
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6c727477:
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x6e72746e:
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x70616e73:
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x70727375:
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x72706c6e:
            child = ReadLightProbeBlueprint(&sub);
            break;
        case 0x746c616e:
            child = ReadAmbientLightBlueprint(&sub);
            break;
        case 0x746c636e:
            child = ReadClothBlueprint(&sub);
            break;
        case 0x746c706e:
            child = ReadPointLightBlueprint(&sub);
            break;
        case 0x74737263:
            child = ReadCrustBlueprint(&sub);
            break;
        case 0x74727078:
            ReadExport(&sub, node);
            break;
        case 0x746d656e:
            child = ReadEmitterBlueprint(&sub);
            break;
        case 0x786f6262:
            ReadNodeBoundingBox(&sub, blueprint);
            break;
        }
    checkChild:
        if (child)
        {
            node->children.push_back(child);
            child = 0;
        }
    }
    if (path->RawFirst() != 0)
    {
        unsigned *last = path->RawLast();
        if ((unsigned)(last - path->RawFirst()) > 0)
            path->RawLastRef() = last - 1;
    }
    return node;
}

using ECBase::ECString;

extern ECString g_emptyString;

extern ECString g_mmhExtension;

template __declspec(noinline) void ECBase::PoolString::resize(unsigned);

typedef ECString (Gff4::ListReader::*ListElementReader)(unsigned);

typedef ECString (Gff4::StructReader::*FieldWStringReader)(Gff4::Field *, const ECString &);

static __forceinline Gff4::Field *FieldById_595E90(Gff4::StructReader *reader, unsigned id)
{
    return reader->GetTemplateView().FindFieldById(id);
}

static __forceinline unsigned ReadUnsigned_595E90(Gff4::StructReader *reader, unsigned id, unsigned fallback)
{
    return reader->ReadDword(FieldById_595E90(reader, id), &fallback);
}

static __forceinline float ReadFloat_595E90(Gff4::StructReader *reader, unsigned id, float fallback)
{
    return reader->ReadFloat(FieldById_595E90(reader, id), &fallback);
}

// The child list's (type, offset) table and the image holding it: the body of
// StructReader::GetListPtrById (0x0058B770), inline here.
static __forceinline void ReadChildList_595E90(Gff4::StructReader *reader, Gff4::TemplateView &view, void *result)
{
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::MMHChildren);
    if (field)
    {
        unsigned base = field->unk08;
        int offset = *reinterpret_cast<const int *>(base + reader->dataPtr);
        if (offset != -1)
        {
            Gff4::ImageHeader *image = reader->image;
            unsigned size = reader->imageSize;
            const char *list = reinterpret_cast<const char *>(image) + image->dataBase;
            list += offset;
            Gff4::ListPtr *out = static_cast<Gff4::ListPtr *>(result);
            out->list = reinterpret_cast<const unsigned *>(list);
            out->block = reinterpret_cast<Block *>(image);
            out->imageSize = size;
            return;
        }
    }
    Gff4::ListPtr *out = static_cast<Gff4::ListPtr *>(result);
    out->list = 0;
    out->block = 0;
    out->imageSize = 0;
}

static __forceinline unsigned StringCount_595E90(const Gff4::StructReader::ListPointer &list)
{
    const char *data = list.data;
    _ReadBarrier();
    if (data && list.offset != ~0u)
        return *reinterpret_cast<const unsigned *>(list.offset + data);
    return 0;
}

static __forceinline Gff4::GenericRef ObjectChildRef_595E90(const Gff4::ListPtr &list, const unsigned *offsetWord)
{
    unsigned type = offsetWord[-1];
    unsigned offset = *offsetWord;
    Gff4::GenericRef ref;
    ref.unkC = static_cast<unsigned short>(type);
    ref.block = list.block;
    ref.a = offset;
    ref.imageSize = list.imageSize;
    return ref;
}

// FUNCTION: 0x00595E90
GraphicsStructures::ObjectBlueprint *GraphicsStructures::ModelHierarchyReader::ReadObjectBlueprint(
    Gff4::StructReader *reader)
{
    fieldIds.push_back(0);
    ObjectBlueprint *object = new ObjectBlueprint;
    if (!object)
        return 0;
    blueprint = object;
    ECString name = reader->ReadWStringById(Gff4::FieldId::MMHName, g_emptyString);
    unsigned extensionLength = g_mmhExtension.size();
    bool hasExtension = name.EndsWithNoCase(g_mmhExtension, extensionLength);
    if (hasExtension)
        name.resize(name.size() - extensionLength);
    object->name = name;
    ECString mesh = reader->ReadWStringById(Gff4::FieldId::MMHModelHierarchyModelDataName, g_emptyString);
    if (mesh.size() > 0)
    {
        object->meshNames.push_back(mesh);
        names.push_back(mesh);
    }
    {
        Gff4::StructReader::ListPointer list;
        reader->MakeListReader(&list, FieldById_595E90(reader, Gff4::FieldId::MMHModelMeshNameList));
        for (unsigned i = 0; i < StringCount_595E90(list); ++i)
        {
            object->meshNames.push_back(
                (reinterpret_cast<Gff4::ListReader *>(&list)->*reinterpret_cast<ListElementReader>(
                                                                   &Gff4::ListReader::GetElement))(i));
            names.push_back((reinterpret_cast<Gff4::ListReader *>(&list)->*reinterpret_cast<ListElementReader>(
                                                                               &Gff4::ListReader::GetElement))(i));
        }
    }
    object->intArraySize = ReadUnsigned_595E90(reader, Gff4::FieldId::MMHTotalBones, 0);
    object->sortExportValues = false;
    object->exportValueCount = ReadUnsigned_595E90(reader, Gff4::FieldId::MMHTotalExports, 0);
    bool hasMaterial = false;
    Gff4::Field *field = FieldById_595E90(reader, Gff4::FieldId::MMHRemoteMaterialTint);
    if (field)
    {
        Math::Vector4f white(1.0f, 1.0f, 1.0f, 1.0f), tint;
        object->remoteMaterialTint = *static_cast<Math::Vector4f *>(reader->ReadFloatVector4(&tint, field, &white));
        object->remoteMaterialDecal = reader->ReadWStringById(Gff4::FieldId::MMHRemoteMaterialDecalName, g_emptyString);
        object->remoteMaterialFresnelFalloff =
            ReadFloat_595E90(reader, Gff4::FieldId::MMHRemoteMaterialFresnelFalloff, 1.0f);
        object->remoteMaterialAlpha = ReadFloat_595E90(reader, Gff4::FieldId::MMHRemoteMaterialAlpha, 0.0f);
        unsigned char fallback = 0;
        object->remoteMaterialInvertFresnel =
            reader->ReadByte(FieldById_595E90(reader, Gff4::FieldId::MMHRemoteMaterialInvertFresnel), &fallback) != 0;
        hasMaterial = true;
    }
    object->hasRemoteMaterial = hasMaterial;
    field = FieldById_595E90(reader, Gff4::FieldId::MMHEmitterPresimulateTime);
    if (field)
    {
        float fallback = 0.0f;
        object->presimulateTime = reader->ReadFloat(field, &fallback);
    }
    field = FieldById_595E90(reader, Gff4::FieldId::MMHFacialAnimationBlueprintName);
    if (field)
        object->faceFxActorName =
            (reader->*reinterpret_cast<FieldWStringReader>(&Gff4::StructReader::ReadWString))(field, g_emptyString);

    ObjectNodeBlueprint *node = 0;
    Gff4::ListPtr children;
    Gff4::TemplateView view;
    ReadChildList_595E90(reader, view, &children);
    unsigned count = children.Count();
    for (unsigned i = 0; i < count; ++i)
    {
        const unsigned *offsetWord = children.list + 2 + 2 * i;
        Gff4::StructReader child;
        ObjectChildRef_595E90(children, offsetWord).GetStructReader(reinterpret_cast<unsigned *>(&child));
        unsigned label = child.GetTemplateView().GetLabel();
        // GFF stores the four-character labels in little-endian order.
        switch (label)
        {
        case 'edon':
            node = ReadBoneBlueprint(&child);
            break;
        case 'hhsm':
            node = ReadMeshBlueprint(&child);
            break;
        case 'gmen':
            node = ReadEmitterGroupBlueprint(&child);
            break;
        case 'gtme':
            node = ReadEmitterTargetBlueprint(&child);
            break;
        case 'lrtw':
            node = ReadWeapontrailBlueprint(&child);
            break;
        case 'nrtn':
            node = ReadTerrainBlueprint(&child);
            break;
        case 'rpln':
            node = ReadLightProbeBlueprint(&child);
            break;
        case 'tmen':
            node = ReadEmitterBlueprint(&child);
            break;
        case 'tlan':
            node = ReadAmbientLightBlueprint(&child);
            break;
        case 'tlpn':
            node = ReadPointLightBlueprint(&child);
            break;
        case 'tsrc':
            node = ReadCrustBlueprint(&child);
            break;
        case 'trpx':
            ReadExport(&child, node);
            break;
        }
        if (node)
        {
            object->rootNodeBlueprint = node;
            node = 0;
        }
    }
    fieldIds.pop_back();
    return object;
}

// FUNCTION: 0x00596540
bool GraphicsStructures::ModelHierarchyReader::FinishBlueprint(
    Multithreading::SynchSafePointer<ObjectBlueprint> *handle)
{
    handle->Get()->readerWord = unk20;
    for (unsigned int i = 0; i < handle->Get()->meshNames.InlineSize(); ++i)
    {
        GraphicsStructuresManager *manager = GraphicsStructuresManager::Get();
        const ECBase::ECString &name = handle->Get()->meshNames[i];
        Multithreading::SynchSafePointer<Mesh> mesh =
            manager->FindOrLoadMesh(const_cast<ECBase::ECString *>(&name), unk20);
        if (mesh.target)
        {
            ECBase::ECDynArray<Multithreading::SynchSafePointer<Mesh> > *meshes = &handle->Get()->meshes;
            meshes->push_back(mesh);
        }
    }
    if (handle->Get()->faceFxActorName.length())
    {
        FacialAnimation::FacialAnimationManager *facial = FacialAnimation::FacialAnimationManager::Get();
        bool create = true;
        handle->Get()->faceFxActor = facial->GetBlueprint(&handle->Get()->faceFxActorName, create);
    }
    ObjectNodeBlueprint *n = handle->Get()->rootNodeBlueprint;
    if (n->IsMesh())
        VisitMeshNode(n->GetMeshBlueprint());
    else if (n->IsBone())
        VisitNodeChildren(n);
    else if (n->IsPointLight())
        VisitChildNode(n->GetPointLightBlueprint());
    else if (n->IsAmbientLight())
        VisitChildNode(n->GetAmbientLightBlueprint());
    else if (n->IsLightProbe())
        VisitLightProbeNode(static_cast<ObjectNodeLightProbeBlueprint *>(n->GetLightProbeBlueprint()));
    else if (n->IsEmitter())
        VisitChildNodeAndFinish(n->GetEmitterBlueprint());
    else if (n->IsEmitterGroup())
        VisitChildNode(n->GetEmitterGroupBlueprint());
    else if (n->IsTerrain())
        VisitChildNode(n->GetTerrainBlueprint());
    else if (n->IsCloth())
        VisitChildNode(n->GetClothBlueprint());
    else if (n->IsWeapontrail())
        VisitNodeChildren(n);
    handle->Get()->rootNodeBlueprint->ComputeBindMatrices(Math::VectorUA4f(true), Vector3::Zero());
    return true;
}

// FUNCTION: 0x00596820
bool GraphicsStructures::ModelHierarchyReader::FinishOwnBlueprint()
{
    return FinishBlueprint(&blueprint);
}

// FUNCTION: 0x00596830
bool GraphicsStructures::ModelHierarchyReader::ReadGff4(const void *image, unsigned int size)
{
    Gff4::ImageView view(const_cast<void *>(image), size);
    if (!view.IsValid())
    {
        return false;
    }

    Gff4::StructReader reader = view.GetRootStructReader();
    blueprint = ReadObjectBlueprint(&reader);
    if (!blueprint.IsValid())
    {
        return false;
    }
    return FinishOwnBlueprint();
}

// FUNCTION: 0x005968B0
bool GraphicsStructures::ModelHierarchyReader::LoadModelHierarchy(void *id)
{
    bool result = false;
    Resources resource = Resources::Find(id, DAT_00AF046C);
    if (resource.resource != 0)
        result = ReadGff4(resource.Data(), resource.Size());
    return result;
}
