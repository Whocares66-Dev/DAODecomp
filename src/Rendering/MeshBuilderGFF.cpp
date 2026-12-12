// The original translation unit of the object 0x0057E6A0..0x0057F410 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/MeshBuilderGFF.h"
#include "Resources.h"
#include "GraphicsStructures/Mesh.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "GraphicsStructures/MeshChunk.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Gff4/ListReader.h"
#include "Gff4/GenericRef.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "GraphicsStructures/PHYToBlueprintBuilder.h"
#include <string.h>

namespace
{
using namespace Gff4;

inline ListReader ReadMeshList(const StructReader &reader, const Field *field, unsigned int invalidType)
{
    if (field)
    {
        unsigned offset;
        // Packed list offsets can be unaligned.
        memcpy(&offset, reader.dataPtr + field->offset, sizeof(offset));
        if (offset != ~0u)
        {
            unsigned int type = field->typeWord & 0xffff;
            char *address = reader.image->Data() + offset;
            return ListReader(address, reader.image, reader.imageSize, type);
        }
    }
    return ListReader(0, 0, 0, invalidType);
}

inline unsigned ReadUInt(StructReader &r, FieldId::Enum id)
{
    unsigned defaultValue = 0;
    Field *f = r.GetTemplateView().FindFieldById(id);
    return r.ReadDword(f, &defaultValue);
}

inline const wchar_t *ReadName(StructReader &r, FieldId::Enum id)
{
    const wchar_t *defaultValue = 0;
    Field *f = r.GetTemplateView().FindFieldById(id);
    return r.ReadStringPtr(f, &defaultValue);
}

// Convert a copy of the homogeneous vector to a point.
inline Math::Vector4f AsPoint(const Math::Vector4f &v)
{
    Math::Vector4f p(v);
    p.NormalizeW();
    return p;
}

inline Math::Vector4f ReadVector(StructReader &r, FieldId::Enum id)
{
    Math::Vector4f defaultValue(0.0f, 0.0f, 0.0f, 1.0f);
    Math::Vector4f out;
    r.ReadFloatVector4(&out, r.GetTemplateView().FindFieldById(id), &defaultValue.x);
    return out;
}

} // namespace

// FUNCTION: 0x0057E6A0
Gff4::StructReader Gff4::StructReader::ReadStructById(unsigned int id)
{
    return GetStructField(FindField(*this, id));
}

// VC8 uses these bodies when assigning registers and stack slots in ReadMeshChunk.
// FUNCTION: 0x0057E6E0
Math::Vector4f *Gff4::StructReader::ReadFloatVector4(Math::Vector4f *out, Field *field, const float *defaultValue)
{
    if (field != 0)
    {
        ImageView buf;
        FileHeader *image = GetQword_0x0(&buf)->data;
        char *data = image->Data();
        int offset = field->offset + (dataPtr - data);
        CopyFloatVector4At(out, data, offset);
        return out;
    }
    out->x = defaultValue[0];
    out->y = defaultValue[1];
    out->z = defaultValue[2];
    out->w = defaultValue[3];
    return out;
}

// FUNCTION: 0x0057E750
Gff4::StructReader::ListPointer *Gff4::StructReader::GetListReaderById(ListPointer *out, unsigned int id)
{
    Field *f = FindField(*this, id);
    MakeListReader(out, f);
    return out;
}

// FUNCTION: 0x0057E790
Math::Vector4f *Gff4::StructReader::ReadFloatVector4ById(Math::Vector4f *out, unsigned int id,
                                                         const float *defaultValue)
{
    ReadFloatVector4(out, FindField(*this, id), defaultValue);
    return out;
}

// FUNCTION: 0x0057E7D0
bool GraphicsStructures::MeshBuilderGFF::ReadMeshChunk(Gff4::StructReader reader, MeshChunk *chunk)
{
    using namespace Gff4;

    chunk->name.Assign(ReadName(reader, Gff4::FieldId::Name));
    chunk->vertexSize = ReadUInt(reader, Gff4::FieldId::MeshChunkVertexSize);
    chunk->storedVertexCount = ReadUInt(reader, Gff4::FieldId::MeshChunkVertexCount);
    chunk->indexCount = ReadUInt(reader, Gff4::FieldId::MeshChunkIndexCount);
    chunk->primitiveType = ReadUInt(reader, Gff4::FieldId::MeshChunkPrimitiveType);
    chunk->indexFormat = ReadUInt(reader, Gff4::FieldId::MeshChunkIndexFormat);
    chunk->baseVertex = ReadUInt(reader, Gff4::FieldId::MeshChunkBaseVertexIndex);
    chunk->vertexByteOffset = ReadUInt(reader, Gff4::FieldId::MeshChunkVertexOffset);
    chunk->minVertexIndex = ReadUInt(reader, Gff4::FieldId::MeshChunkMinIndex);
    chunk->vertexCount = ReadUInt(reader, Gff4::FieldId::MeshChunkVerticesReferenced);
    chunk->startIndex = ReadUInt(reader, Gff4::FieldId::MeshChunkStartIndex);
    Field *field = reader.GetTemplateView().FindFieldById(Gff4::FieldId::MeshChunkVertexDeclarator);
    ListReader list = ReadMeshList(reader, field, ~0u);
    unsigned count = Gff4::ListCount(list);
    chunk->vertexElements = new VertexElement[count + 1];
    for (unsigned i = 0; i < count; ++i)
    {
        StructReader element = list.GetStructElement(i);
        chunk->vertexElements[i].stream = ReadUInt(element, Gff4::FieldId::MeshVertexDeclaratorStream);
        chunk->vertexElements[i].offset = ReadUInt(element, Gff4::FieldId::MeshVertexDeclaratorOffset);
        chunk->vertexElements[i].type = ReadUInt(element, Gff4::FieldId::MeshVertexDeclaratorDatatype);
        chunk->vertexElements[i].usage = ReadUInt(element, Gff4::FieldId::MeshVertexDeclaratorUsage);
        chunk->vertexElements[i].usageIndex = ReadUInt(element, Gff4::FieldId::MeshVertexDeclaratorUsageIndex);
        chunk->vertexElements[i].method = ReadUInt(element, Gff4::FieldId::MeshVertexDeclaratorMethod);
    }
    chunk->vertexElements[count].stream = -1;
    StructReader bounds = reader.GetStructField(reader.GetTemplateView().FindFieldById(Gff4::FieldId::MeshChunkBounds));
    Math::AABB box;
    Math::Sphere sphere;
    {
        Math::Vector4f v = ReadVector(bounds, Gff4::FieldId::MeshBoundsBoxMin);
        box.min.v = AsPoint(v).v;
    }
    {
        Math::Vector4f v = ReadVector(bounds, Gff4::FieldId::MeshBoundsBoxMax);
        box.max.v = AsPoint(v).v;
    }
    {
        Math::Vector4f v = ReadVector(bounds, Gff4::FieldId::MeshBoundsSphere);
        sphere.SetCenterRadius(&v);
    }
    chunk->SetBounds(&sphere, &box);
    int instances = ReadUInt(reader, Gff4::FieldId::MeshChunkInstancesCount);
    if (instances > 0)
        chunk->instanceCount = instances;
    return true;
}

// FUNCTION: 0x0057EEB0
GraphicsStructures::MeshBuilderGFF::~MeshBuilderGFF()
{
}

namespace GraphicsStructures
{
// FUNCTION: 0x0057EEE0
bool MeshBuilderGFF::ReadMesh(Gff4::StructReader structReader, Resources *)
{
    bool result = true;
    Gff4::Field *field;
    const wchar_t *name = ReadName(structReader, Gff4::FieldId::Name);
    mesh.Get()->name.Assign(name);
    {
        unsigned int defaultDword = 0;
        field = structReader.GetTemplateView().FindFieldById(Gff4::FieldId::MeshIndexFormat);
        mesh.Get()->indexFormat = structReader.ReadDword(field, &defaultDword);
    }

    Gff4::StructReader::ListPointer indexList, vertexList;
    {
        Gff4::StructReader::ListPointer tmp;
        field = structReader.GetTemplateView().FindFieldById(Gff4::FieldId::MeshIndexData);
        structReader.MakeListReader(&tmp, field);
        indexList = tmp;
    }
    mesh.Get()->indexByteSize = indexList.Count();

    {
        Gff4::StructReader::ListPointer tmp;
        field = structReader.GetTemplateView().FindFieldById(Gff4::FieldId::MeshVertexData);
        structReader.MakeListReader(&tmp, field);
        vertexList = tmp;
    }

    unsigned char defaultByte = 0;
    field = structReader.GetTemplateView().FindFieldById(Gff4::FieldId::MeshInstancedStream);
    bool vertexStreamFlag = structReader.ReadByte(field, &defaultByte) != 0;
    mesh.Get()->vertexByteSize = vertexList.Count();

    field = structReader.GetTemplateView().FindFieldById(Gff4::FieldId::MeshChunks);
    Gff4::ListReader chunkList = ReadMeshList(structReader, field, 0);
    for (unsigned int i = 0; i < Gff4::ListCount(chunkList); ++i)
    {
        Gff4::StructReader chunkReader;
        chunkList.GetGenericRef(i).GetStructReader(&chunkReader);
        MeshChunk *chunk = new MeshChunk;
        mesh.Get()->chunks.push_back(chunk);
        if (!ReadMeshChunk(chunkReader, chunk))
            result = false;
    }

    Mesh *current = mesh.Get();
    if (current->indexByteSize > 0)
    {
        mesh.Get()->deviceBuffer1 = graphicsDriver->CreateIndexStream(
            Gff4::StructReader::ListPointer::EntriesAt<unsigned char>(indexList.data, indexList.offset),
            current->indexByteSize, 2, current->indexFormat);
    }

    current = mesh.Get();
    if (current->vertexByteSize > 0)
    {
        mesh.Get()->deviceBuffer0 = graphicsDriver->CreateVertexStream(
            Gff4::StructReader::ListPointer::EntriesAt<unsigned char>(vertexList.data, vertexList.offset),
            current->vertexByteSize, 2, 1, vertexStreamFlag, false);
    }

    return result;
}

} // namespace GraphicsStructures

// FUNCTION: 0x0057F280
GraphicsStructures::MeshBuilderGFF::MeshBuilderGFF(Graphics::GraphicsDriver *owner)
{
    this->graphicsDriver = owner;
}

// FUNCTION: 0x0057F2A0
bool GraphicsStructures::MeshBuilderGFF::Load(const ECBase::ECString *resourceName)
{
    Resources res = Resources::Find(*resourceName, DAT_00AF046C);
    bool result = false;
    if (res.resource)
    {
        unsigned int size = res.Size();
        Gff4::ImageView imageRange(res.Data(), size);
        if (imageRange.IsValid())
        {
            mesh = Multithreading::SynchSafePointer<Mesh>(new Mesh(graphicsDriver));
            Gff4::StructReader reader;
            imageRange.GetRootStructReader(&reader);
            result = ReadMesh(reader, &res);
        }
    }
    return result;
}

namespace GraphicsStructures
{
// folded in the exe with GraphicsStructures::PHYToBlueprintBuilder::GetBlueprint (0x0057F3F0)
Multithreading::SynchSafePointer<Mesh> MeshBuilderGFF::GetMesh()
{
    return mesh;
}

} // namespace GraphicsStructures

// FUNCTION: 0x0057F3F0
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> GraphicsStructures::PHYToBlueprintBuilder::
    GetBlueprint()
{
    return Multithreading::SynchSafePointer<ObjectBlueprint>(data);
}
