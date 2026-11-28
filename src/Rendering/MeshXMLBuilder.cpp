#include "GraphicsStructures/MeshXMLBuilder.h"
#include "GraphicsStructures/MeshChunkXMLBuilder.h"
#include "Gff4/FlatFile.h"
#include "Gff4/TemplateView.h"
#include <stdlib.h>
#include <wchar.h>
#include "GraphicsStructures/Mesh.h"

static __forceinline void SetOffsetById(Gff4::FlatRef &r, Gff4::TemplateView &tv, unsigned int id, unsigned int val)
{
    r.SetOffsetField(r.GetTemplateView(&tv)->FindFieldById(id), val);
}

static __forceinline void SetByteById(Gff4::FlatRef &r, Gff4::TemplateView &tv, unsigned int id, unsigned char val)
{
    r.SetByteField(r.GetTemplateView(&tv)->FindFieldById(id), &val);
}

// FUNCTION: 0x0057F610
void GraphicsStructures::MeshXMLBuilder::SetName(const wchar_t *n)
{
    name.Assign(n);
}

// FUNCTION: 0x0057F620
void GraphicsStructures::MeshXMLBuilder::SetVersion(int value)
{
    version = value;
}

// FUNCTION: 0x0057F780
void GraphicsStructures::MeshXMLBuilder::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do
    {
        if (_wcsicmp(attributes[i], L"Name") == 0)
            SetName(attributes[i + 1]);
        else if (_wcsicmp(attributes[i], L"Version") == 0)
            SetVersion(_wtoi(attributes[i + 1]));
        i += 2;
    } while (attributes[i] != 0);
}

// FUNCTION: 0x0057FF30
GraphicsStructures::MeshXMLBuilder::~MeshXMLBuilder()
{
    for (std::vector<MeshChunkXMLBuilder *>::const_iterator it = chunks.begin(); it != chunks.end(); ++it)
        delete *it;
}

// FUNCTION: 0x00580240
void GraphicsStructures::MeshXMLBuilder::AddChunk(MeshChunkXMLBuilder *chunkBuilder)
{
    chunks.push_back(chunkBuilder);
}

// FUNCTION: 0x00580B30
void GraphicsStructures::MeshXMLBuilder::WriteVertexAndIndexData(int a1, int a2, int a3, int a4, bool flag)
{
    Gff4::TemplateView tv;
    Gff4::FlatRef *r = &flatRef40;
    Gff4::FlatFile *file = r->file;
    SetOffsetById(*r, tv, 0x1f56, file->AppendByteArray((unsigned int)a3, (const void *)a1));
    SetByteById(*r, tv, 0x1f61, (unsigned char)flag);
    const void *indices = (const void *)a2;
    if ((unsigned int)a4 > 0)
    {
        Gff4::FlatFile *file2 = r->file;
        SetOffsetById(*r, tv, 0x1f57, file2->AppendByteArray((unsigned int)a4, indices));
    }
}

// FUNCTION: 0x005810F0
GraphicsStructures::MeshXMLBuilder::MeshXMLBuilder(
    const Multithreading::SynchSafePointer<GraphicsStructures::Mesh> &modelPointer, Gff4::FlatRef flatRef)
    : XMLBuilder((unk4 = 1, *this)), model(modelPointer), flatRef40(flatRef)
{
}

// FUNCTION: 0x00581180
Multithreading::SynchSafePointer<GraphicsStructures::Mesh> GraphicsStructures::MeshXMLBuilder::TakeModel()
{
    Multithreading::SynchSafePointer<GraphicsStructures::Mesh> result(model);
    model = static_cast<GraphicsStructures::Mesh *>(0);
    return result;
}

// FUNCTION: 0x005815E0
void GraphicsStructures::MeshXMLBuilder::WriteIndexFormat()
{
    unsigned int buffer[5];
    flatRef40.SetStringField(2, &name);
    buffer[0] = model.Get()->unk34;
    flatRef40.SetDwordField(flatRef40.GetTemplateView(&buffer[1])->FindFieldById(0x1f60), &buffer[0]);
}

#include "GraphicsStructures/MeshChunk.h"
#include "Graphics/GraphicsDriver.h"

// FUNCTION: 0x00581640
void GraphicsStructures::MeshXMLBuilder::Finish()
{
    model.Get()->name = name;
    model.Get()->unk24 = version;
    unsigned int indexBytes, vertexBytes, indexOffset;
    indexBytes = 0;
    vertexBytes = 0;
    indexOffset = 0;
    if (!chunks.empty())
    {
        bool submitFlag;
        submitFlag = false;
        MeshChunkXMLBuilder *firstChunk = chunks.front();
        model.Get()->unk34 = firstChunk->streams.unk0;
        unsigned __int64 chunkBytes;
        std::vector<MeshChunkXMLBuilder *>::iterator it = chunks.begin();
        while (it != chunks.end())
        {
            ((MeshChunk *)(*it)->meshChunk)->unk40 = 0;
            ((MeshChunk *)(*it)->meshChunk)->unk44 = vertexBytes;
            ((MeshChunk *)(*it)->meshChunk)->unk50 = indexOffset;

            chunkBytes = ((*it)->streams.unk0 == 0 ? 2u : 4u) * (*it)->unk4C;
            indexBytes += 16 + static_cast<unsigned>(chunkBytes) - (static_cast<unsigned>(chunkBytes) & 15);
            chunkBytes = ((MeshChunk *)(*it)->meshChunk)->vertexSize * (*it)->unk50;
            vertexBytes += 16 + static_cast<unsigned>(chunkBytes) - (static_cast<unsigned>(chunkBytes) & 15);
            indexOffset += (*it)->unk4C;
            submitFlag = (*it)->unk84;
            ++it;
        }
        void *vertices = ::operator new(vertexBytes);
        memset(vertices, 0, vertexBytes);
        void *indices = 0;
        if (indexBytes > 0)
        {
            indices = ::operator new(indexBytes);
            memset(indices, 0, indexBytes);
        }
        std::vector<MeshChunkXMLBuilder *>::iterator it2 = chunks.begin();
        while (it2 != chunks.end())
        {
            MeshChunkXMLBuilder *chunk = *it2;
            const unsigned vertexCount = chunk->unk50;
            MeshChunk *descriptor = ((MeshChunk *)chunk->meshChunk);
            const unsigned bytes = vertexCount * descriptor->vertexSize;
            memcpy((char *)vertices + descriptor->unk44, chunk->buf58, bytes);
            if ((int)((MeshChunk *)chunk->meshChunk)->indexCount > 0)
            {
                int size = 2 + 2 * (chunk->streams.unk0 != 0);
                memcpy((char *)indices + ((MeshChunk *)chunk->meshChunk)->unk50 * size, chunk->buf5c,
                       chunk->unk4C * size);
            }
            MeshChunk *chunkValue = static_cast<MeshChunk *>(chunk->TakeMeshChunk());
            model.Get()->chunks.push_back(chunkValue);
            ++it2;
        }
        WriteVertexAndIndexData((int)vertices, (int)indices, vertexBytes,
                                static_cast<const volatile unsigned &>(indexBytes), submitFlag);
        if (model.Get()->driver)
        {
            void *vb = model.Get()->driver->CreateVertexStream(vertices, vertexBytes, 2, 1, submitFlag, 0);
            model.Get()->deviceBuffer0 = static_cast<Graphics::RenderStream *>(vb);
            if (indexBytes > 0)
            {
                Graphics::GraphicsDriver *__restrict driver = model.Get()->driver;
                model.Get()->deviceBuffer1 = reinterpret_cast<Graphics::RenderStream *>(
                    driver->CreateIndexStream(indices, indexBytes, 2, model.Get()->unk34));
            }
            else
            {
                model.Get()->deviceBuffer1 = 0;
            }
        }
        ::operator delete(vertices);
        ::operator delete(indices);
    }
    WriteIndexFormat();
}
