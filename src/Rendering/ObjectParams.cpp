// The original translation unit of the object 0x00576060..0x00576B60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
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
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeTerrain.h"
#include "GraphicsStructures/ConstructObjectTask.h"
#include "Multithreading/Event.h"
#include "ECMemory/Pools.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "GraphicsStructures/ObjectParams.h"
#include "GraphicsStructures/ConstructMergeObjectTask.h"
#pragma intrinsic(_ReadWriteBarrier)

namespace GraphicsStructures
{
// What Gff4::StructReader::GetListPtrById writes: the list's data and the image it lives in.

// One element of the list's data: a type word and the offset of the struct.

} // namespace GraphicsStructures

using namespace GraphicsStructures;

#pragma intrinsic(_WriteBarrier, _ReadBarrier)

// The list header GetListPtrById fills in: the count-prefixed (type, offset) table and its image.

typedef ECBase::ECString (Gff4::StructReader::*StringReader_58FAC0)(unsigned int, const ECBase::ECString &);

// ReadWStringById exposes the hidden ECString result pointer in the shared
// header.
typedef ECBase::ECString (Gff4::StructReader::*StringValueReader)(unsigned int, const ECBase::ECString &);

template __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int &val);

extern const unsigned int DAT_00AF046C;

template <> std::vector<MeshLightmapRecord>::~vector();

template <> __forceinline ECBase::ECDynArray<MeshLightmapRecord>::~ECDynArray()
{
}

void __cdecl PushPoolId(unsigned int id);

void __cdecl PopPoolId(unsigned int id) throw();

// FUNCTION: 0x00576060
GraphicsStructures::ModelHierarchyReader::~ModelHierarchyReader()
{
}

// FUNCTION: 0x00576A60
GraphicsStructures::ObjectParams::~ObjectParams()
{
}

// From
// src/Rendering/0x00576AE0_GraphicsStructures_ConstructObjectTask_ConstructObjectTask.cpp
// FUNCTION: 0x00576AE0
GraphicsStructures::ConstructObjectTask::~ConstructObjectTask()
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

} // namespace GraphicsStructures

// out of line in the exe (0x0058E340)
template __declspec(noinline) void std::vector<GraphicsStructures::AgeMapKey>::resize(unsigned int count);

// out of line in the exe (0x0058E290)
template __declspec(noinline) void std::vector<GraphicsStructures::TriangleIndices16>::resize(unsigned int count);

#pragma intrinsic(_ReadBarrier)

template __declspec(noinline) void std::vector<GraphicsStructures::ModelExport>::resize(unsigned int count);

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
        return ReadDwordAt(data, static_cast<Field *>(field)->offset + static_cast<unsigned int>(dataPtr - data));
    }
    return *value;
}

inline __declspec(noinline) void *Gff4::StructReader::MakeListReader(void *out, void *valueRef)
{
    Field *field = static_cast<Field *>(valueRef);
    ListPointer *list = static_cast<ListPointer *>(out);
    if (field)
    {
        unsigned int offset = *reinterpret_cast<unsigned int *>(dataPtr + field->offset);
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

typedef unsigned int (Gff4::StructReader::*DwordValueReader)(unsigned int, unsigned int *);

namespace Gff4
{
unsigned short ReadUInt16At(unsigned char *base, int offset); // 0x0058C600

}

// Each float default of ReadClothBlueprint takes an 8-byte slot of its own.

// The list element as ReadClothBlueprint builds it: the fields in order.

// the vector's four words at once (movaps): the description keeps the fourth as padding

// The list element as ReadPointLightBlueprint builds it: the offset read first.

extern ECBase::ECString g_emptyString;

using ECBase::ECString;

extern ECString g_emptyString;

extern ECString g_mmhExtension;

template __declspec(noinline) void ECBase::PoolString::resize(unsigned);

typedef ECString (Gff4::ListReader::*ListElementReader)(unsigned);

typedef ECString (Gff4::StructReader::*FieldWStringReader)(Gff4::Field *, const ECString &);

// The child list's (type, offset) table and the image holding it: the body of
// StructReader::GetListPtrById (0x0058B770), inline here.

// From
// src/Rendering/0x00576B60_GraphicsStructures_ConstructMergeObjectTask_ConstructMergeObjectTask.cpp
// FUNCTION: 0x00576B60
GraphicsStructures::ConstructMergeObjectTask::~ConstructMergeObjectTask()
{
    if (mergePartNames != 0)
    {
        delete static_cast<std::vector<ECBase::ECString> *>(mergePartNames);
        mergePartNames = 0;
    }
}

// FUNCTION: 0x00576E90
GraphicsStructures::ObjectParams::ObjectParams(const ObjectParams &source)
    : name(source.name), name2(source.name2), objectId(source.objectId), detailParam(source.detailParam),
      groupsMask(source.groupsMask), word(source.word), pool(source.pool), meshes(source.meshes)
{
}

// FUNCTION: 0x00576F40
GraphicsStructures::ObjectParams &GraphicsStructures::ObjectParams::operator=(const ObjectParams &source)
{
    name = source.name;
    name2 = source.name2;
    objectId = source.objectId;
    detailParam = source.detailParam;
    groupsMask = source.groupsMask;
    word = source.word;
    pool = source.pool;
    meshes = source.meshes;
    return *this;
}
