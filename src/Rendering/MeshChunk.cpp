// The original translation unit of the object 0x0057E3E0..0x0057E7D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/MeshChunk.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include <math.h>
#include "LocString.h"
#include "Gff4/ValueRef.h"
#include <string>
#include <intrin.h>
#include <xmmintrin.h>

typedef std::wstring WideString;

// From
// src/Rendering/0x0057E3E0_GraphicsStructures_MeshChunk_GetVertexDataSize.cpp
// FUNCTION: 0x0057E3E0
unsigned int GraphicsStructures::MeshChunk::GetVertexDataSize()
{
    return vertexCount * vertexSize;
}

// From
// src/Rendering/0x0057E3F0_GraphicsStructures_MeshChunk_GetIndexDataSize.cpp
// FUNCTION: 0x0057E3F0
unsigned int GraphicsStructures::MeshChunk::GetIndexDataSize()
{
    unsigned int count = indexCount;
    unsigned int format = indexFormat;
    if (format != 0)
    {
        if (format == 1)
            count = count * 2;
        else
            return 0;
    }
    return count * 2;
}

// From src/Rendering/0x0057E410_GraphicsStructures_MeshChunk_MeshChunk.cpp
// FUNCTION: 0x0057E410
GraphicsStructures::MeshChunk::MeshChunk()
    : vertexElements(0), vertexSize(0), storedVertexCount(0), indexCount(0), indexData(0), vertexData(0), baseVertex(0),
      vertexByteOffset(0), minVertexIndex(0), vertexCount(0), startIndex(0), instanceCount(1)
{
    ((Math::AABB *)bounds)->Math::AABB::AABB();
    hasBounds = false;
}

// From src/Rendering/0x0057E4E0_GraphicsStructures_MeshChunk_MeshChunk.cpp
// FUNCTION: 0x0057E4E0
GraphicsStructures::MeshChunk::~MeshChunk()
{
    if (indexFormat == 0)
        reinterpret_cast<MeshData16 *>(&vertexElements)->~MeshData16();
    else
        reinterpret_cast<MeshData32 *>(&vertexElements)->~MeshData32();
}

// From src/Rendering/0x0057E590_GraphicsStructures_MeshChunk_SetBounds.cpp
// FUNCTION: 0x0057E590
void GraphicsStructures::MeshChunk::SetBounds(const void *sphere, const void *aabb)
{
    hasBounds = true;
    boundingSphere = *(const Math::Sphere *)sphere;
    Math::AABB *box = reinterpret_cast<Math::AABB *>(bounds);
    const Math::AABB *source = static_cast<const Math::AABB *>(aabb);
    box->Math::CollisionObject::operator=(*source);
    box->min.v = source->min.v;
    box->max.v = source->max.v;
    box->center.v = source->center.v;
}

// From
// src/Rendering/0x0057E600_GraphicsStructures_MeshChunk_GetMemoryFootprint.cpp
// FUNCTION: 0x0057E600
void GraphicsStructures::MeshChunk::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0;
    *extra = 0;
    *size += 0x1e0;
    *size += name.size() * 2;
    *size += CountVertexElements(vertexElements) * 0x18;
}

// From src/Rendering/0x0057E640_GraphicsStructures_MeshChunk_GetBounds.cpp
// FUNCTION: 0x0057E640
void GraphicsStructures::MeshChunk::GetBounds(void *outSphere, void *outBox)
{
    ((Math::Sphere *)outSphere)->operator=(boundingSphere);
    Math::AABB *box = reinterpret_cast<Math::AABB *>(bounds);
    Math::AABB *destination = static_cast<Math::AABB *>(outBox);
    destination->Math::CollisionObject::operator=(*box);
    destination->min.v = box->min.v;
    destination->max.v = box->max.v;
    destination->center.v = box->center.v;
}

// From src/Resources/0x0057E6A0_Gff4_StructReader_ReadStructById.cpp
// FUNCTION: 0x0057E6A0
Gff4::StructReader Gff4::StructReader::ReadStructById(unsigned int id)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    return GetStructField(GetTemplateView(&buf)->FindFieldById(id));
}

// VC8 uses these bodies when assigning registers and stack slots in ReadMeshChunk.
// FUNCTION: 0x0057E6E0
void *Gff4::StructReader::ReadFloatVector4(void *out, void *field, float *defaultValue)
{
    if (field != 0)
    {
        unsigned int buf[2];
        unsigned int *p = GetQword_0x0(buf);
        ImageHeader *image = reinterpret_cast<ImageHeader *>(*p);
        char *data = reinterpret_cast<char *>(image) + image->dataBase;
        int offset = static_cast<Field *>(field)->offset + static_cast<int>(dataPtr - data);
        CopyFloatVector4At(out, data, offset);
        return out;
    }
    float *o = static_cast<float *>(out);
    const float *d = defaultValue;
    o[0] = d[0];
    o[1] = d[1];
    o[2] = d[2];
    o[3] = d[3];
    return out;
}

extern __declspec(selectany) unsigned (Gff4::StructReader::*const g_emit_StructReader_ReadDword)(void *, unsigned *) =
    &Gff4::StructReader::ReadDword;

namespace GraphicsStructures
{
bool __stdcall ReadMeshChunk(Gff4::StructReader reader, MeshChunk *chunk);

}

namespace
{
using namespace Gff4;

__forceinline unsigned ReadUInt(StructReader &r, unsigned id, const unsigned &def = 0)
{
    Field *f = r.GetTemplateView().FindFieldById(id);
    return r.ReadDword(f, const_cast<unsigned *>(&def));
}

__forceinline const wchar_t *ReadName(StructReader &r, unsigned id, const wchar_t *const &def = 0)
{
    Field *f = r.GetTemplateView().FindFieldById(id);
    return static_cast<const wchar_t *>(r.ReadStringPtr(f, const_cast<const wchar_t **>(&def)));
}

// Convert a copy of the homogeneous vector to a point.
__forceinline Math::Vector4f AsPoint(const Math::Vector4f &v)
{
    Math::Vector4f p(v);
    p.NormalizeW();
    return p;
}

__forceinline Math::Vector4f ReadVector(StructReader &r, unsigned id, const Math::Vector4f &def)
{
    Math::Vector4f out;
    r.ReadFloatVector4(&out, r.GetTemplateView().FindFieldById(id), const_cast<float *>(&def.x));
    return out;
}

} // namespace

// From src/Resources/0x0057E750_Gff4_StructReader_GetListReaderById.cpp
// FUNCTION: 0x0057E750
inline __declspec(noinline) void *Gff4::StructReader::GetListReaderById(void *out, unsigned int id)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(id);
    MakeListReader(out, f);
    return out;
}

extern __declspec(selectany) void *(Gff4::StructReader::*const g_emit_StructReader_GetListReaderById)(
    void *, unsigned int) = &Gff4::StructReader::GetListReaderById;

// From src/Resources/0x0057E790_Gff4_StructReader_ReadFloatVector4ById.cpp
// FUNCTION: 0x0057E790
void *Gff4::StructReader::ReadFloatVector4ById(void *out, unsigned int id, float *defaultValue)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    ReadFloatVector4(out, GetTemplateView(&buf)->FindFieldById(id), defaultValue);
    return out;
}

// Unannotated COMDAT body (owned by src/Resources/StructReaderDword.cpp at 0x004E4300)
// so VC8 keeps ReadMeshChunk's exact frame size (1753 B) and 0 ref problems.
inline __declspec(noinline) unsigned Gff4::StructReader::ReadDword(void *field, unsigned *value)
{
    if (field)
    {
        unsigned buf[2];
        StructReader *s = this;
        unsigned *q = s->GetQword_0x0(buf);
        ImageHeader *image = reinterpret_cast<ImageHeader *>(*q);
        char *data = reinterpret_cast<char *>(image) + image->dataBase;
        return ReadDwordAt(data, static_cast<Field *>(field)->offset + static_cast<unsigned int>(dataPtr - data));
    }
    return *value;
}

// NONMATCHING: 119 bytes differ; three 16-byte stack slots ([esp+0x14]/[esp+0x24]/[esp+0x44]) permute after moving Math::Vector4f::NormalizeW to its real TU (src/Core/VectorMath.cpp)
// FUNCTION: 0x0057E7D0
bool __stdcall GraphicsStructures::ReadMeshChunk(Gff4::StructReader reader, MeshChunk *chunk)
{
    using namespace Gff4;

    chunk->name.Assign(ReadName(reader, 2));
    chunk->vertexSize = ReadUInt(reader, 8000);
    chunk->storedVertexCount = ReadUInt(reader, 8001);
    chunk->indexCount = ReadUInt(reader, 8002);
    chunk->primitiveType = ReadUInt(reader, 8003);
    chunk->indexFormat = ReadUInt(reader, 8004);
    chunk->baseVertex = ReadUInt(reader, 8005);
    chunk->vertexByteOffset = ReadUInt(reader, 8006);
    chunk->minVertexIndex = ReadUInt(reader, 8007);
    chunk->vertexCount = ReadUInt(reader, 8008);
    chunk->startIndex = ReadUInt(reader, 8009);
    Field *field = reader.GetTemplateView().FindFieldById(8025);
    ListReader list;
    int listOffset;
    if (!field || (listOffset = *reinterpret_cast<int *>(reader.dataPtr + field->offset)) == -1)
    {
        list.listAddress = 0;
        list.imageAddress = 0;
        list.imageSize = 0;
        list.elementType = (unsigned)-1;
    }
    else
    {
        unsigned elementType = static_cast<unsigned short>(field->typeWord);
        list.first =
            reinterpret_cast<unsigned *>(reader.image->dataBase + reinterpret_cast<char *>(reader.image) + listOffset);
        list.imageAddress = reinterpret_cast<unsigned>(reader.image);
        list.imageSize = reader.imageSize;
        list.elementType = elementType;
    }
    unsigned count = list.first ? *list.first : 0;
    chunk->vertexElements = new VertexElement[count + 1];
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            StructReader element = list.GetStructElement(i);
            chunk->vertexElements[i].stream = ReadUInt(element, 8026);
            chunk->vertexElements[i].offset = ReadUInt(element, 8027);
            chunk->vertexElements[i].type = ReadUInt(element, 8028);
            chunk->vertexElements[i].usage = ReadUInt(element, 8029);
            chunk->vertexElements[i].usageIndex = ReadUInt(element, 8030);
            chunk->vertexElements[i].method = ReadUInt(element, 8031);
        } while (++i < count);
    }
    chunk->vertexElements[count].stream = -1;
    StructReader bounds = reader.GetStructField(reader.GetTemplateView().FindFieldById(8020));
    Math::AABB box;
    Math::Sphere sphere;
    box.min.v = AsPoint(ReadVector(bounds, 8017, Math::Vector4f(0, 0, 0, 1))).v;
    box.max.v = AsPoint(ReadVector(bounds, 8018, Math::Vector4f(0, 0, 0, 1))).v;
    sphere.SetCenterRadius(&ReadVector(bounds, 8019, Math::Vector4f(0, 0, 0, 1)));
    chunk->SetBounds(&sphere, &box);
    unsigned value = ReadUInt(reader, 8034);
    if (static_cast<int>(value) > 0)
        chunk->instanceCount = value;
    return true;
}
