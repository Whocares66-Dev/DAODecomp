#include "D3DDriver/D3DBatchIndex.h"
#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x00870DE0
void D3DDriver::D3DBatchIndex::Draw(D3DStateCache* cache, unsigned a2, unsigned a3, unsigned a4, unsigned a5)
{
    bool force = false;
    Graphics::IndexRenderStream* stream = (Graphics::IndexRenderStream*)a5;
    D3DBatch::BindVertexStreams(cache, a2, a3, a4, a5);
    if (stream) cache->SetIndices(stream->vf20(), false);
    else cache->SetIndices(indexStream->vf20(), false);
    vertexDeclaration->Bind(cache);
    cache->DrawIndexedPrimitive(static_cast<D3DPRIMITIVETYPE>(vf40()), firstVertex, minVertexIndex, vertexCount, startIndex, primitiveCount);
    UnbindStreams(cache, (StreamBinding*)a4, (int)stream);
}
