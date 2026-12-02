#include "D3DDriver/D3DBatchIndex.h"
#include "D3DDriver/D3DStateCache.h"

// The folded ResetFrequency implementation preserves the stream argument in
// ECX.
namespace D3DDriver
{
typedef void(__thiscall *ResetFrequencyCall)(D3DVertexStreamDriver *, D3DStateCache *, int);
}

// FUNCTION: 0x00870880
int D3DDriver::D3DBatchIndex::GetVertexCount()
{
    return vertexCount;
}

// FUNCTION: 0x00870C90
void D3DDriver::D3DBatchIndex::UnbindStreams(D3DStateCache *volatile cache, StreamBinding *binding, int unused)
{
    if (binding != 0)
    {
        const VertexStreamBinding *streamBinding = reinterpret_cast<const VertexStreamBinding *>(binding);
        reinterpret_cast<ResetFrequencyCall>(&D3DVertexStreamDriver::ResetFrequency)(streamBinding->stream, cache,
                                                                                     streamBinding->number);
    }
    else
    {
        unsigned count = vertexStreams.size();
        for (unsigned i = 0; i < count; ++i)
        {
            reinterpret_cast<ResetFrequencyCall>(&D3DVertexStreamDriver::ResetFrequency)(
                *vertexStreams.GetOrDefault(i), cache, *streamNumbers.GetOrDefault(i));
        }
    }
    cache->SetIndices(0, false);
}

// From src/Rendering/0x00870DE0_D3DDriver_D3DBatchIndex_Draw.cpp
// FUNCTION: 0x00870DE0
void D3DDriver::D3DBatchIndex::Draw(D3DStateCache *cache, unsigned a2, unsigned a3, unsigned a4, unsigned a5)
{
    bool force = false;
    Graphics::IndexRenderStream *stream = (Graphics::IndexRenderStream *)a5;
    D3DBatch::BindVertexStreams(cache, a2, a3, a4, a5);
    if (stream)
        cache->SetIndices(stream->GetD3DIndexBuffer(), false);
    else
        cache->SetIndices(indexStream->GetD3DIndexBuffer(), false);
    vertexDeclaration->Bind(cache);
    cache->DrawIndexedPrimitive(static_cast<D3DPRIMITIVETYPE>(vf40()), firstVertex, minVertexIndex, vertexCount,
                                startIndex, primitiveCount);
    UnbindStreams(cache, (StreamBinding *)a4, (int)stream);
}

// From src/Rendering/0x00870E70_D3DDriver_D3DBatchIndex_DrawRange.cpp
// FUNCTION: 0x00870E70
void D3DDriver::D3DBatchIndex::DrawRange(D3DStateCache *cache, int baseVertexIndex, int minVertexIndex, int numVertices,
                                         int startIndex, int primCount, int instances, int offset, int single,
                                         Graphics::IndexRenderStream *indexStreamOverride)
{
    BindVertexStreams(cache, instances, offset, single, (unsigned)indexStreamOverride);
    if (indexStreamOverride)
        cache->SetIndices(indexStreamOverride->GetD3DIndexBuffer(), false);
    else
        cache->SetIndices(indexStream->GetD3DIndexBuffer(), false);
    vertexDeclaration->Bind(cache);
    cache->DrawIndexedPrimitive((D3DPRIMITIVETYPE)vf40(), baseVertexIndex, minVertexIndex, numVertices, startIndex,
                                primCount);
    UnbindStreams(cache, (StreamBinding *)single, (int)indexStreamOverride);
}

// From src/Rendering/0x00870F00_D3DDriver_D3DBatchIndex_GetMemoryFootprint.cpp
// FUNCTION: 0x00870F00
void D3DDriver::D3DBatchIndex::GetMemoryFootprint(int *bytes, int *other)
{
    D3DDriver::D3DBatch::GetMemoryFootprint(bytes, other);
    *bytes += 0x10;
}

// From
// src/Rendering/0x00870F20_D3DDriver_D3DBatchIndex_CollectResourceFootprint.cpp
// FUNCTION: 0x00870F20
void D3DDriver::D3DBatchIndex::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    D3DDriver::D3DBatch::CollectResourceFootprint(tally);
    indexStream->CollectResourceFootprint(tally);
}

// From src/Rendering/0x00870FE0_D3DDriver_D3DBatchIndex_D3DBatchIndex.cpp
// FUNCTION: 0x00870FE0
D3DDriver::D3DBatchIndex::~D3DBatchIndex()
{
}

// From src/Rendering/0x00871170_D3DDriver_D3DBatchIndex_D3DBatchIndex.cpp
// FUNCTION: 0x00871170
D3DDriver::D3DBatchIndex::D3DBatchIndex(int typeTag, unsigned primitiveCount, unsigned primitiveType,
                                        unsigned firstVertex, unsigned vertexCount, unsigned startIndex,
                                        unsigned minVertexIndex, D3DVertexDeclaration *declaration)
    : D3DBatch(typeTag, primitiveCount, primitiveType, firstVertex, declaration, true)
{
    this->minVertexIndex = minVertexIndex;
    this->startIndex = startIndex;
    this->vertexCount = vertexCount;
}
