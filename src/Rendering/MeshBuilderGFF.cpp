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
#include "GraphicsStructures/PHYToBlueprintBuilder.h"

namespace GraphicsStructures
{
bool __fastcall ReadMesh(MeshBuilderGFF *, int, Gff4::StructReader, Resources *);

}

inline Resources::~Resources()
{
    Release();
}

extern const unsigned int DAT_00AF046C;

namespace
{
struct TemplateViewBuf
{
    int a, b, c, d;
};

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

// From src/Resources/0x0057E6A0_Gff4_StructReader_ReadStructById.cpp
// FUNCTION: 0x0057E6A0
Gff4::StructReader Gff4::StructReader::ReadStructById(unsigned int id)
{
    Gff4::TemplateView buf;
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

// From src/Resources/0x0057E750_Gff4_StructReader_GetListReaderById.cpp
// FUNCTION: 0x0057E750
inline __declspec(noinline) void *Gff4::StructReader::GetListReaderById(void *out, unsigned int id)
{
    Gff4::TemplateView buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(id);
    MakeListReader(out, f);
    return out;
}

// Kept: the exe's shape is a plain definition, but src/AI/AreaGridMap.cpp and src/World/CRoom.cpp still define
// inline COMDAT copies of the same signature, so a strong definition would be a duplicate symbol.
extern __declspec(selectany) void *(Gff4::StructReader::*const g_emit_StructReader_GetListReaderById)(
    void *, unsigned int) = &Gff4::StructReader::GetListReaderById;

// From src/Resources/0x0057E790_Gff4_StructReader_ReadFloatVector4ById.cpp
// FUNCTION: 0x0057E790
void *Gff4::StructReader::ReadFloatVector4ById(void *out, unsigned int id, float *defaultValue)
{
    Gff4::TemplateView buf;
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

// FUNCTION: 0x0057E7D0
bool GraphicsStructures::MeshBuilderGFF::ReadMeshChunk(Gff4::StructReader reader, MeshChunk *chunk)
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
    {
        Math::Vector4f v = ReadVector(bounds, 8017, Math::Vector4f(0, 0, 0, 1));
        box.min.v = AsPoint(v).v;
    }
    {
        Math::Vector4f v = ReadVector(bounds, 8018, Math::Vector4f(0, 0, 0, 1));
        box.max.v = AsPoint(v).v;
    }
    sphere.SetCenterRadius(&ReadVector(bounds, 8019, Math::Vector4f(0, 0, 0, 1)));
    chunk->SetBounds(&sphere, &box);
    unsigned value = ReadUInt(reader, 8034);
    if (static_cast<int>(value) > 0)
        chunk->instanceCount = value;
    return true;
}

namespace GraphicsStructures
{
static __forceinline unsigned int ListCount(const Gff4::StructReader::ListPointer &list)
{
    if (list.data && list.offset != ~0u)
        return *reinterpret_cast<const unsigned int *>(list.data + list.offset);
    return 0;
}

static __forceinline Gff4::ListReader ReadChunks(Gff4::StructReader &reader, Gff4::Field *field)
{
    int offset;
    if (field && (offset = *reinterpret_cast<int *>(reader.dataPtr + field->offset)) != -1)
    {
        unsigned int type = static_cast<unsigned short>(field->typeWord);
        unsigned int image = reinterpret_cast<unsigned int>(reader.image);
        return Gff4::ListReader(image + reader.image->dataBase + offset, image, reader.imageSize, type);
    }
    return Gff4::ListReader(0, 0, 0, 0);
}
} // namespace GraphicsStructures

// FUNCTION: 0x0057EEB0
GraphicsStructures::MeshBuilderGFF::~MeshBuilderGFF()
{
}

// FUNCTION: 0x0057EEE0
bool __fastcall GraphicsStructures::ReadMesh(MeshBuilderGFF *builder, int, Gff4::StructReader structReader, Resources *)
{
    bool result = true;
    Gff4::Field *field;
    {
        const wchar_t *defaultName = 0;
        field = structReader.GetTemplateView().FindFieldById(2);
        const wchar_t *name = static_cast<const wchar_t *>(structReader.ReadStringPtr(field, &defaultName));
        builder->mesh.Get()->name.Assign(name);
    }
    {
        unsigned int defaultDword = 0;
        field = structReader.GetTemplateView().FindFieldById(0x1f60);
        builder->mesh.Get()->indexFormat = structReader.ReadDword(field, &defaultDword);
    }

    Gff4::StructReader::ListPointer indexList, vertexList;
    {
        Gff4::StructReader::ListPointer tmp;
        field = structReader.GetTemplateView().FindFieldById(0x1f57);
        structReader.MakeListReader(&tmp, field);
        indexList = tmp;
    }
    builder->mesh.Get()->indexByteSize = ListCount(indexList);

    {
        Gff4::StructReader::ListPointer tmp;
        field = structReader.GetTemplateView().FindFieldById(0x1f56);
        structReader.MakeListReader(&tmp, field);
        vertexList = tmp;
    }

    unsigned char defaultByte = 0;
    field = structReader.GetTemplateView().FindFieldById(0x1f61);
    bool vertexStreamFlag = structReader.ReadByte(field, &defaultByte) != 0;
    builder->mesh.Get()->vertexByteSize = ListCount(vertexList);

    field = structReader.GetTemplateView().FindFieldById(0x1f55);
    Gff4::ListReader chunkList = ReadChunks(structReader, field);
    unsigned int i = 0;
    while (i < (chunkList.first ? *chunkList.first : 0))
    {
        // At 0x004D5120 the four returned words describe a GenericRef.
        typedef Gff4::GenericRef (Gff4::ListReader::*ReadElement)(unsigned int);
        ReadElement readElement = reinterpret_cast<ReadElement>(&Gff4::ListReader::GetStructReader);
        Gff4::StructReader chunkReader;
        (chunkList.*readElement)(i).GetStructReader(reinterpret_cast<unsigned int *>(&chunkReader));
        MeshChunk *chunk = new MeshChunk;
        builder->mesh.Get()->chunks.push_back(chunk);
        if (!builder->ReadMeshChunk(chunkReader, chunk))
            result = false;
        ++i;
    }

    Mesh *mesh = builder->mesh.Get();
    if (mesh->indexByteSize > 0)
    {
        builder->mesh.Get()->deviceBuffer1 =
            static_cast<Graphics::GraphicsDriver *>(builder->graphicsDriver)
                ->CreateIndexStream(indexList.data + indexList.offset + sizeof(unsigned int),
                                    (unsigned int)mesh->indexByteSize, 2, (unsigned int)mesh->indexFormat);
    }

    mesh = builder->mesh.Get();
    if (mesh->vertexByteSize > 0)
    {
        builder->mesh.Get()->deviceBuffer0 =
            static_cast<Graphics::GraphicsDriver *>(builder->graphicsDriver)
                ->CreateVertexStream(vertexList.data + vertexList.offset + sizeof(unsigned int),
                                     (unsigned int)mesh->vertexByteSize, 2, 1, vertexStreamFlag, false);
    }

    return result;
}

// From
// src/Rendering/0x0057F280_GraphicsStructures_MeshBuilderGFF_MeshBuilderGFF.cpp
// FUNCTION: 0x0057F280
GraphicsStructures::MeshBuilderGFF::MeshBuilderGFF(void *owner)
{
    this->graphicsDriver = owner;
}

// From src/Rendering/0x0057F2A0_GraphicsStructures_MeshBuilderGFF_Load.cpp
// FUNCTION: 0x0057F2A0
bool GraphicsStructures::MeshBuilderGFF::Load(const void *resourceName)
{
    Resources res = Resources::Find(*(const ECBase::ECString *)resourceName, DAT_00AF046C);
    bool result = false;
    if (res.resource)
    {
        unsigned int size = res.Size();
        Gff4::ImageView imageRange(res.Data(), size);
        if (imageRange.IsValid())
        {
            mesh = Multithreading::SynchSafePointer<Mesh>(new Mesh(reinterpret_cast<int>(graphicsDriver)));
            Gff4::StructReader reader;
            imageRange.GetRootStructReader(&reader);
            result = ReadMesh(this, (int)reader.dataPtr, reader, &res);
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

// From
// src/Physics/0x0057F3F0_GraphicsStructures_PHYToBlueprintBuilder_GetBlueprint.cpp
// FUNCTION: 0x0057F3F0
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> GraphicsStructures::PHYToBlueprintBuilder::
    GetBlueprint()
{
    return Multithreading::SynchSafePointer<ObjectBlueprint>(data);
}
