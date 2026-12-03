// The original translation unit of the object 0x00576060..0x00576B60 (tools/tu_map.py), functions in exe order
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
        typeIndex = type;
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
        r.typeIndex = (unsigned short)p[0];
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
        r.typeIndex = (unsigned short)p[0];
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
#include "GraphicsStructures/ConstructObjectTask.h"
#include "Multithreading/Event.h"
#include "ECMemory/Pools.h"
#include "Multithreading/Mutex.h"                // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafeDeleteQueue.h" // verified class header (tools/adopt.py)

namespace GraphicsStructures
{
class PoolScope
{
  public:
    unsigned int id;
    PoolScope(unsigned int i)
    {
        id = i;
        ECMemory::PushPoolId(i);
    }
    ~PoolScope()
    {
        ECMemory::PopPoolId(id);
    }
};

} // namespace GraphicsStructures

#include "GraphicsStructures/ObjectParams.h"

template <> std::vector<MeshLightmapRecord>::~vector();

template <> __forceinline ECBase::ECDynArray<MeshLightmapRecord>::~ECDynArray()
{
}

#include "GraphicsStructures/ConstructMergeObjectTask.h"

void __cdecl PushPoolId(unsigned int id);

void __cdecl PopPoolId(unsigned int id) throw();

struct PoolIdScope
{
    unsigned int id;
    PoolIdScope(unsigned int i) : id(i)
    {
        PushPoolId(i);
    }
    ~PoolIdScope()
    {
        PopPoolId(id);
    }
};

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

typedef unsigned int (Gff4::StructReader::*DwordValueReader)(unsigned int, unsigned int *);

static __forceinline unsigned int ReadExportDword_58F690(Gff4::StructReader *reader, unsigned int id,
                                                         const unsigned int &zero)
{
    void *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadDword(static_cast<unsigned int *>(field), const_cast<unsigned int *>(&zero));
}

namespace Gff4
{
unsigned short ReadUInt16At(unsigned char *base, int offset); // 0x0058C600

}

static __forceinline void *FindField_5902D0(Gff4::StructReader *reader, unsigned id)
{
    return reader->GetTemplateView().FindFieldById(id);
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
        typeIndex = type;
    }
};

// the vector's four words at once (movaps): the description keeps the fourth as padding
static __forceinline void StoreVector_5918A0(float *dst, const Math::Vector4f &v)
{
    *reinterpret_cast<__m128 *>(dst) = v.v;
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
        typeIndex = static_cast<unsigned short>(*entry);
    }
};

// The list element as ReadPointLightBlueprint builds it: the offset read first.
struct PointLightChildRef_5946F0 : Gff4::GenericRef
{
    __forceinline PointLightChildRef_5946F0(Block *const &b, const unsigned int &size, const ChildListEntry *entry)
    {
        a = entry->offset;
        block = b;
        imageSize = size;
        typeIndex = entry->type;
    }
};

extern ECBase::ECString g_emptyString;

static __forceinline Gff4::GenericRef MeshChildRef(const Gff4::ListPtr &list, const unsigned *offsetWord)
{
    unsigned type = offsetWord[-1];
    unsigned offset = *offsetWord;
    Gff4::GenericRef ref;
    ref.typeIndex = static_cast<unsigned short>(type);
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
        unsigned base = field->offset;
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
    ref.typeIndex = static_cast<unsigned short>(type);
    ref.block = list.block;
    ref.a = offset;
    ref.imageSize = list.imageSize;
    return ref;
}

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
