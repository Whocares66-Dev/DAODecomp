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

namespace GraphicsStructures
{
bool __fastcall ReadMesh(MeshBuilderGFF *, int, Gff4::StructReader, Resources *);
}

inline Resources::~Resources()
{
    Release();
}

extern const unsigned int DAT_00AF046C;

void *operator new(unsigned int);

// From
// src/Rendering/0x0057EEB0_GraphicsStructures_MeshBuilderGFF_MeshBuilderGFF.cpp
// FUNCTION: 0x0057EEB0
GraphicsStructures::MeshBuilderGFF::~MeshBuilderGFF()
{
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
        unsigned int imageRange[2];
        unsigned int size = res.Size();
        imageRange[0] = (unsigned int)res.Data();
        imageRange[1] = size;
        if (imageRange[0] && imageRange[1] > 0x1c && ((int *)imageRange[0])[0] == 0x20464647 &&
            ((int *)imageRange[0])[1] == 0x302e3456)
        {
            mesh = Multithreading::SynchSafePointer<Mesh>(new Mesh(reinterpret_cast<int>(graphicsDriver)));
            Gff4::StructReader reader;
            reinterpret_cast<Gff4::ImageView *>(imageRange)->GetRootStructReader(&reader);
            result = ReadMesh(this, (int)reader.dataPtr, reader, &res);
        }
    }
    return result;
}

namespace GraphicsStructures
{
// The matched chunk reader consumes its two stack arguments. Its caller also supplies the builder in ECX.
bool __stdcall ReadMeshChunk(Gff4::StructReader, MeshChunk *);
typedef bool(__thiscall *ReadChunkWithBuilder)(MeshBuilderGFF *, Gff4::StructReader, MeshChunk *);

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

// FUNCTION: 0x0057EEE0
bool __fastcall ReadMesh(MeshBuilderGFF *builder, int, Gff4::StructReader structReader, Resources *)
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
        if (!reinterpret_cast<ReadChunkWithBuilder>(&ReadMeshChunk)(builder, chunkReader, chunk))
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

// folded in the exe with GraphicsStructures::PHYToBlueprintBuilder::GetBlueprint (0x0057F3F0)
Multithreading::SynchSafePointer<Mesh> MeshBuilderGFF::GetMesh()
{
    return mesh;
}
} // namespace GraphicsStructures
