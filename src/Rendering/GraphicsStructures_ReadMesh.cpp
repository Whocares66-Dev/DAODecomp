#include "GraphicsStructures/MeshBuilderGFF.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "Gff4/GenericRef.h"
#include "Gff4/ImageView.h"
#include "Gff4/Field.h"

class Resources;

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
    if (field && (offset = *reinterpret_cast<int *>(reader.dataPtr + field->unk08)) != -1)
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
            static_cast<Graphics::GraphicsDriver *>(builder->unk0C)
                ->CreateIndexStream(indexList.data + indexList.offset + sizeof(unsigned int),
                                    (unsigned int)mesh->indexByteSize, 2, (unsigned int)mesh->indexFormat);
    }

    mesh = builder->mesh.Get();
    if (mesh->vertexByteSize > 0)
    {
        builder->mesh.Get()->deviceBuffer0 =
            static_cast<Graphics::GraphicsDriver *>(builder->unk0C)
                ->CreateVertexStream(vertexList.data + vertexList.offset + sizeof(unsigned int),
                                     (unsigned int)mesh->vertexByteSize, 2, 1, vertexStreamFlag, false);
    }

    return result;
}
} // namespace GraphicsStructures
