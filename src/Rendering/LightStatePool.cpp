// The original translation unit of the object 0x00578340..0x0057B820 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/LightStatePool.h"
#include "GraphicsStructures/ObjectParams.h"
#include <stddef.h>

template __declspec(noinline) __declspec(nothrow) void std::vector<Renderer::LightState *>::_Tidy();

template __declspec(noinline) void std::vector<Renderer::LightState *>::resize(size_type);

template __declspec(noinline) std::vector<void *>::size_type std::vector<void *>::size() const;

namespace
{
typedef Renderer::LightStatePool StdLayoutClass0;

typedef char StdOffset0_items[offsetof(StdLayoutClass0, items) == 0x0 ? 1 : -1];

typedef char StdOffset0_freeList[offsetof(StdLayoutClass0, freeList) == 0x10 ? 1 : -1];

typedef char StdOffset0_unk20[offsetof(StdLayoutClass0, unk20) == 0x20 ? 1 : -1];

typedef char StdOffset0_mutex[offsetof(StdLayoutClass0, mutex) == 0x24 ? 1 : -1];

} // namespace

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

// From src/Rendering/0x00574DD0_Renderer_LightStatePool_Release.cpp
// FUNCTION: 0x00574DD0
void Renderer::LightStatePool::Release(void *item)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = freeList.IndexOf(*(LightState **)item);
    if (idx == 0xffffffff)
        return;
    if (idx >= count)
        return;
    (*(LightState **)item)->~LightState();
    --count;
    LightState **src = &freeList[count];
    LightState **dst = &freeList[idx];
    *dst = *src;
    src = &freeList[count];
    *src = *(LightState **)item;
    *(LightState **)item = 0;
}

// From src/Rendering/0x00574EF0_Renderer_LightStatePool_ReleaseAll.cpp

namespace Renderer
{
// FUNCTION: 0x00574EF0
void LightStatePool::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            LightState **ref;
            if (i < freeList.InlineSize())
            {
                ref = freeList.RawFirst() + i;
            }
            else
            {
                ref = &ECBase::ECDynArray<LightState *>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < count);
    }
    count = 0;
}

} // namespace Renderer

// From src/Rendering/0x00575560_Renderer_LightStatePool_LightStatePool.cpp
// FUNCTION: 0x00575560
Renderer::LightStatePool::~LightStatePool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (items.size() > 0)
    {
        do
        {
            ::operator delete(items[i]);
            ++i;
        } while (i < items.size());
    }
}

// The lightmap atlas array's vector destructor: out of line, called from
// ObjectParams' destructor (which only declares this specialization).
// FUNCTION: 0x00575740 std::vector<MeshLightmapRecord>::~vector
template __declspec(noinline) std::vector<MeshLightmapRecord>::~vector();

// From src/Rendering/0x00577FC0_Renderer_LightStatePool_Grow.cpp
// FUNCTION: 0x00577FC0
bool Renderer::LightStatePool::Grow(unsigned int n)
{
    if (n <= 1)
        n = 1;
    LightStateOwner *p = (LightStateOwner *)::operator new(n * sizeof(LightStateOwner));
    if (!p)
        return false;
    items.push_back(p);
    unsigned int used = freeList.InlineSize();
    freeList.resize(used + n);
    for (unsigned int i = 0; i < n; ++i, ++p)
        freeList[used + i] = p;
    return true;
}

// From src/Rendering/0x00578080_Renderer_LightStatePool_Acquire.cpp
// FUNCTION: 0x00578080
void *Renderer::LightStatePool::Acquire()
{
    LightState *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = freeList.InlineSize();
        unsigned int idx = unk20;
        if (idx < count)
        {
            unk20 = idx + 1;
            result = freeList[idx];
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (Grow(count))
            {
                idx = unk20;
                unk20 = idx + 1;
                result = *(LightState **)freeList.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}

// From src/Rendering/0x005793F0_Renderer_LightStatePool_LightStatePool.cpp
// FUNCTION: 0x005793F0
Renderer::LightStatePool::LightStatePool(unsigned int count) : unk20(0), mutex(false, 0)
{
    if (count > 0)
    {
        Grow(count);
    }
}

// From src/Rendering/0x00579480_Renderer_LightStatePool_AcquireConstructed.cpp
// FUNCTION: 0x00579480
Renderer::LightState *Renderer::LightStatePool::AcquireConstructed()
{
    LightState *p = (LightState *)Acquire();
    if (p)
        new (p) LightState;
    return p;
}

// FUNCTION: 0x0057A510
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> GraphicsStructures::ModelHierarchyReader::
    GetBlueprint()
{
    return blueprint;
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
        unkC = type;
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
        unkC = static_cast<unsigned short>(*entry);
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
        unkC = entry->type;
    }
};

extern ECBase::ECString g_emptyString;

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
