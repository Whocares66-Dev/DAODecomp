#include "GraphicsStructures/ObjectNodeTerrain.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Renderer/VertexStreamList.h"

template<> void std::vector<Renderer::VertexStreamEntry>::_Tidy() throw();
template<> __forceinline ECBase::ECDynArray<Renderer::VertexStreamEntry>::~ECDynArray() {}

namespace GraphicsStructures {
unsigned int GetVertexStride(void* declaration);
}

static __forceinline Graphics::Batch* CreateTerrainBatch(Graphics::GraphicsDriver* driver,
    Multithreading::SynchSafePointer<GraphicsStructures::Mesh>& mesh,
    ECBase::ECDynArray<Renderer::VertexStreamEntry>& streams, unsigned count,
    void* volatile& declaration, volatile unsigned& vertexCount, Graphics::Batch* previous)
{
    if (previous)
        driver->DestroyBatch(previous);
    return driver->CreateIndexedBatch(mesh.Get()->deviceBuffer1, &streams, count, 0, 0, 0, 0,
        declaration, vertexCount, 0, true);
}

// FUNCTION: 0x005B2860
bool GraphicsStructures::ObjectNodeTerrain::CreateMesh(void* vertices, unsigned vertexCount,
    void* indices, unsigned indexCount, void* declaration, int indexSize, int)
{
    Graphics::GraphicsDriver* __restrict driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    if (!vertices || !indices || !declaration || !driver)
        return false;

    // The terrain owns a Mesh here, as shown by its construction and both stream accesses.
    Multithreading::SynchSafePointer<Mesh>& terrainMesh =
        reinterpret_cast<Multithreading::SynchSafePointer<Mesh>&>(this->mesh);
    if (terrainMesh.IsValid())
        terrainMesh.MakeWeak();
    unsigned stride = GetVertexStride(declaration);
    bool wide = vertexCount >= 0x10000;
    if (!wide && indexSize == 4)
        wide = true;
    unsigned indexStride = wide ? 4 : 2;
    unsigned triangles = vertexCount / 3;
    terrainMesh = new Mesh(reinterpret_cast<int>(driver));
    unsigned format = wide ? 1 : 0;
    volatile unsigned chunkFormat = format;
    terrainMesh.Get()->unk34 = format;
    terrainMesh.Get()->unk24 = 1;
    terrainMesh.Get()->ownsDeviceBuffers = reinterpret_cast<int>(driver);
    terrainMesh.Get()->name.Assign(L"TerrainTile");

    Graphics::VertexRenderStream* vb = driver->CreateVertexStream(vertices, stride * vertexCount, 3, 1, false, false);
    terrainMesh.Get()->deviceBuffer0 = vb;
    Graphics::IndexRenderStream* ib = driver->CreateIndexStream(indices, indexStride * indexCount, 2, terrainMesh.Get()->unk34);
    terrainMesh.Get()->deviceBuffer1 = ib;

    vertices = new MeshChunk;
    MeshChunk* chunk = static_cast<MeshChunk*>(vertices);
    chunk->name = terrainMesh.Get()->name;
    unsigned bytesPerVertex = static_cast<volatile unsigned&>(stride);
    unsigned triangleCount = static_cast<volatile unsigned&>(triangles);
    unsigned indexFormat = chunkFormat;
    volatile MeshChunk* fields = chunk;
    fields->vertexSize = bytesPerVertex;
    fields->unk28 = triangleCount;
    fields->indexCount = indexCount;
    fields->unk30 = 0;
    fields->indexFormat = indexFormat;
    fields->unk40 = 0;
    fields->unk44 = 0;
    fields->unk50 = 0;
    fields->vertexCount = vertexCount;
    ECBase::ECDynArray<MeshChunk*>& chunks = terrainMesh.Get()->chunks;
    chunks.push_back(reinterpret_cast<MeshChunk* const&>(vertices));

    Renderer::VertexStreamEntry stream = { terrainMesh.Get()->deviceBuffer0, 0, 0, stride };
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    streams.push_back(stream);
    this->drawBatch = CreateTerrainBatch(driver, terrainMesh, streams, indexCount, declaration, vertexCount, this->drawBatch);
    return true;
}
