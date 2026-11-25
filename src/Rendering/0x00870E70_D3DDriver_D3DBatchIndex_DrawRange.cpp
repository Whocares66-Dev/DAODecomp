#include "D3DDriver/D3DBatchIndex.h"
#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x00870E70
void D3DDriver::D3DBatchIndex::DrawRange(D3DStateCache* cache, int baseVertexIndex, int minVertexIndex, int numVertices, int startIndex, int primCount, int instances, int offset, int single, Graphics::IndexRenderStream* indexStreamOverride)
{
    BindVertexStreams(cache, instances, offset, single, (unsigned)indexStreamOverride);
    if (indexStreamOverride) cache->SetIndices(indexStreamOverride->vf20(), false);
    else cache->SetIndices(indexStream->vf20(), false);
    vertexDeclaration->Bind(cache);
    cache->DrawIndexedPrimitive((D3DPRIMITIVETYPE)vf40(), baseVertexIndex, minVertexIndex, numVertices, startIndex, primCount);
    UnbindStreams(cache, (StreamBinding*)single, (int)indexStreamOverride);
}
